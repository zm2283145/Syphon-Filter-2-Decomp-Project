#include "sf/recovered.h"

/* main: SYPHON.MAP name (gcc emits the SDK __main call itself). Clears the cheat-available flag, resets gMpGameInfo (two 68-byte player
 * records: default 5-byte name, three option bits set, value 100), sets up the callbacks and NTSC video, marks no disc
 * as current and enters MainLoop. AUTHORED names (no MAP symbol): sf_main_cheat_available_8011f654 (called
 * gCheatAvailableFlag by the overlay work), sf_main_default_player_name_8011ee74; record field names are guesses. */
int main(void)
{
    typedef struct { char s[5]; } SfMpName;
    typedef struct {
        SfMpName name;
        uint8_t pad05[3];
        uint32_t flags0 : 8;
        uint32_t flags8 : 1;
        uint32_t options : 3;
        uint32_t flags12 : 4;
        uint32_t value : 8;
        uint32_t flags24 : 8;
        uint8_t rest[56];
    } SfMpPlayer;
    typedef struct {
        SfMpPlayer player[2];
        uint8_t a;
        uint8_t b;
        uint8_t pad[2];
        uint8_t flags;
        uint8_t pad2[3];
    } SfMpGameInfo;
    extern SfMpGameInfo gMpGameInfo;
    extern char sf_main_default_player_name_8011ee74[5] __attribute__((aligned(4)));
    extern uint8_t sf_main_cheat_available_8011f654[];
    extern int8_t gCurrentDisc_a[] __asm__("gCurrentDisc");
    extern int ResetCallback(void);
    extern void EGSDeviceSetVideoType(int32_t type);
    extern void MainLoop(void);
    SfMpPlayer *p;
    int32_t *def;
    int i;

    sf_main_cheat_available_8011f654[0] = 0;
    EGSMiscMemset((uint32_t *)&gMpGameInfo, 0, sizeof(gMpGameInfo));
    gMpGameInfo.a = 12;
    gMpGameInfo.b = 10;
    gMpGameInfo.flags |= 1;
    gMpGameInfo.flags &= ~2;
    for (i = 0, def = (int32_t *)sf_main_default_player_name_8011ee74; i < 2; i++) {
        p = &gMpGameInfo.player[i];
        __builtin_memcpy(p, def, 5);
        p->flags0 = 0;
        p->options = 7;
        p->value = 100;
    }
    ResetCallback();
    EGSDeviceSetVideoType(0);
    gCurrentDisc_a[0] = -1;
    MainLoop();
    return 0;
}