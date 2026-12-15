/* Local Linux test frontend. Only the digital pad and tray affect the guest. */
#include <libretro.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct retro_disk_control_callback tray;
static unsigned buttons, frames;

static void require(bool ok, const char *stage)
{
    if (!ok) {
        fprintf(stderr, "US boot check failed at %s\n", stage);
        exit(1);
    }
}

static bool environment(unsigned cmd, void *data)
{
    switch (cmd) {
    case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:
    case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY:
        *(const char **)data = ".";
        return true;
    case RETRO_ENVIRONMENT_GET_CAN_DUPE:
        *(bool *)data = true;
        return true;
    case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:
        return true;
    case RETRO_ENVIRONMENT_SET_DISK_CONTROL_INTERFACE:
        tray = *(struct retro_disk_control_callback *)data;
        return true;
    case RETRO_ENVIRONMENT_GET_VARIABLE: {
        struct retro_variable *v = data;
        if (strcmp(v->key, "pcsx_rearmed_bios"))
            return false;
        v->value = "HLE";
        return true;
    }
    default:
        return false;
    }
}

static void video(const void *pixels, unsigned w, unsigned h, size_t pitch)
{
    if (pixels && w && h && pitch)
        frames++;
}

static void poll(void) {}
static void audio(int16_t left, int16_t right) {}
static size_t batch(const int16_t *samples, size_t count) { return count; }

static int16_t pad(unsigned port, unsigned device, unsigned index, unsigned id)
{
    return !port && device == RETRO_DEVICE_JOYPAD && !index && id < 16 && (buttons & (1u << id));
}

/* Six emulated frames per press. B on the digital RetroPad maps to cross. */
static void drive(unsigned frame, bool swap)
{
    static const unsigned start[] = {500, 850, 1100, 1400};
    static const unsigned cross[] = {1600, 1850, 2100};
    static const unsigned direct[] = {2700, 3060, 3400, 3950, 4560, 5250, 6000, 6700};
    static const unsigned change[] = {3480, 3820, 4200, 4600};
    const unsigned *later = swap ? change : direct;
    unsigned count = (swap ? sizeof(change) : sizeof(direct)) / sizeof(unsigned);

    buttons = 0;
    for (unsigned i = 0; i < sizeof(start) / sizeof(*start); i++)
        if (frame - start[i] < 6)
            buttons = 1u << RETRO_DEVICE_ID_JOYPAD_START;
    for (unsigned i = 0; i < sizeof(cross) / sizeof(*cross); i++)
        if (frame - cross[i] < 6)
            buttons = 1u << RETRO_DEVICE_ID_JOYPAD_B;
    for (unsigned i = 0; i < count; i++)
        if (frame - later[i] < 6)
            buttons = 1u << (i % 2 ? RETRO_DEVICE_ID_JOYPAD_B : RETRO_DEVICE_ID_JOYPAD_START);
    if (swap) {
        if (frame == 2600)
            require(tray.set_eject_state && tray.set_eject_state(true), "eject");
        if (frame == 2740)
            require(tray.get_num_images && tray.get_num_images() == 2 &&
                    tray.set_image_index && tray.set_image_index(1), "select disc 1");
        if (frame == 2800)
            require(tray.set_eject_state(false), "close tray");
    }
}

static void prefix(const char *folder, const char *name, uint8_t out[256])
{
    char path[4096];
    int n = snprintf(path, sizeof(path), "%s/%s.OVL", folder, name);
    require(n > 0 && (size_t)n < sizeof(path), "overlay path");
    FILE *fp = fopen(path, "rb");
    require(fp && fread(out, 1, 256, fp) == 256, name);
    fclose(fp);
}

static uint32_t word(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

int main(int argc, char **argv)
{
    require(argc == 3, "arguments");
    bool swap = strstr(argv[1], "/swap.m3u") != NULL;
    struct retro_game_info game = {.path = argv[1]};
    uint8_t title[256], colo[256], init[256];
    prefix(argv[2], "TITLE", title);
    prefix(argv[2], "COLO", colo);
    prefix(argv[2], "INIT", init);
    retro_set_environment(environment);
    retro_set_video_refresh(video);
    retro_set_audio_sample(audio);
    retro_set_audio_sample_batch(batch);
    retro_set_input_poll(poll);
    retro_set_input_state(pad);
    retro_init();
    require(retro_load_game(&game), "load");
    retro_set_controller_port_device(0, RETRO_DEVICE_JOYPAD);
    const uint8_t *ram = retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
    require(ram && retro_get_memory_size(RETRO_MEMORY_SYSTEM_RAM) == 2097152, "system RAM");

    bool startup = false, menu = false, new_game = false, check = false, opened = false;
    bool running = false, paused = false;
    unsigned ticks = 0, pictures = 0, elapsed = 0;
    for (unsigned f = 0; f < (swap ? 6700 : 8400); f++) {
        drive(f, swap);
        retro_run();
        unsigned state = word(ram + 0x11ee90), mode = word(ram + 0x156bdc);
        int cd = (int8_t)ram[0x11f608];
        const uint8_t *bank = ram + 0x14b950;
        if (f < 100 && !memcmp(ram + 0x158878, init, sizeof(init)))
            startup = true;
        if (startup && state == 4 && !memcmp(bank, title, sizeof(title))) {
            menu |= mode == 0 && cd == (int)swap;
            new_game |= menu && mode == 10;
            check |= new_game && mode == 11 && cd == (int)swap;
            opened |= check && mode == 11 && cd == -1 && f >= 2600 && f < 2800;
        }
        if (!check || (swap && (!opened || f < 2800)) || cd || memcmp(bank, colo, sizeof(colo)))
            continue;
        uint32_t obj = word(ram + 0x12a574); /* gPlayerInfo[0].gobj */
        if (ram[0x11f684] || ram[0x12b02c] || ram[0x12b02d] ||
                obj < 0x80010000 || obj >= 0x80200000 || (obj & 3))
            continue;
        if (!swap && running && state == 7 && f > 4560)
            paused = true;
        if (state != 0 || (!swap && paused && f < 6000))
            continue;
        running = true;
        if (!swap && !paused)
            continue;
        unsigned timer = word(ram + 0x11f2f0); /* gSaveTimer advances during play */
        if (!ticks) {
            ticks = timer;
            pictures = frames;
        }
        if (timer >= ticks && frames >= pictures + 300)
            elapsed = timer - ticks;
    }
    require(startup && menu && new_game && check, "INIT / TITLE / new game / CD check");
    if (swap)
        require(opened, "tray polling");
    require(running, "non-demo Colorado with the expected overlay");
    if (!swap)
        require(paused, "pause menu");
    require(elapsed >= 300, "Colorado game timer and video");
    printf("%s passed, Colorado advanced %u game ticks\n",
           swap ? "Disc 2 to disc 1" : "Disc 1 pause and resume", elapsed);
    retro_unload_game();
    retro_deinit();
    return 0;
}
