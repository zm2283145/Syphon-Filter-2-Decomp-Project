#include "sf/recovered.h"

/* Adapted under MIT from SF3 src/recovered/title2_i_mp_sprite_loader.c at
 * 67cf9aa64707d57b3bf95d2cad9131e72439d966, with independent SF2 retail bindings. */
void iMpSpriteLoader(uint32_t index)
{
    typedef struct { uint32_t *loaded; char *format; char **names; uint32_t base; int32_t count; } SfMpLoad;
    typedef struct { uint8_t id; uint8_t unknown1[0x43]; } SfMpSelect;
    typedef struct { uint8_t r, g, b, cd; } SfTallyColor;
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    inline void BitArraySet(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        bitarray[word] |= mask;
    }
    extern SfMpLoad tallyLoadTable[2];
    extern SfTallyColor tallyTint;
    extern uint8_t *mData;
    extern int16_t POSITION[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t tallyArena;
    extern SfMpSelect tallyPlayer[2];
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureLoad(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureSetSpriteTransparency(uint8_t *sprite, int32_t on);
    char name[32];
    uint8_t *texture[12];
    SfTallyColor color;
    SfMpLoad *load;
    int32_t which;
    int32_t id;
    int32_t count;
    int32_t n;
    int32_t ok;
    int32_t x;
    int32_t y;
    uint8_t *sprite;

    for (which = 0; which != 2; which++) {
        uint32_t base, end;

        load = &tallyLoadTable[which];
        base = load->base;
        end = base + load->count;
        if (index >= base && index < end)
            break;
    }
    if (which != 2) {
        color = tallyTint;
        id = index - load->base;
        BitArraySet(load->loaded, id);
        switch (which) {
        case 0:
            sprite = mData + 0x1e4c4 + id * 44;
            count = 1;
            x = POSITION[0] - 0x35;
            y = POSITION[1] - 0x56;
            break;
        case 1:
            sprite = mData + 0x1e834 + id * 44;
            count = 2;
            x = POSITION[0] - 0x9b;
            y = POSITION[1] - 0x37;
            break;
        }
        texture[0] = mData + 0x1acc4;
        DrawSync(0);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        for (n = 0; n < count; n++) {
            EGSTextureCreateSprite(texture, sprite, x, y, 0, 0);
            sprite[0x14] = color.r;
            sprite[0x15] = color.g;
            sprite[0x16] = color.b;
            EGSTextureSetSpriteTransparency(sprite, 1);
            sprite += 0x4d0;
            x = POSITION[0] + 0x5c;
        }
    } else {
        which = 0;
        id = 0;
        load = &tallyLoadTable[0];
    }
    n = gSystemTick[0] & 1;
    if (!BitArrayTest(mMpArenasLoaded, tallyArena)) {
        which = 0;
        id = tallyArena;
    } else if (!BitArrayTest(mMpPlayersLoaded, tallyPlayer[n].id)) {
        which = 1;
        id = tallyPlayer[n].id;
    } else if (!BitArrayTest(mMpPlayersLoaded, tallyPlayer[1 - n].id)) {
        which = 1;
        id = tallyPlayer[1 - n].id;
    } else if (++id >= load->count) {
        id = 0;
        if (++which == 2)
            which = 0;
    }
    load = &tallyLoadTable[which];
    for (;;) {
        while (id + load->base != index) {
            if (!BitArrayTest(load->loaded, id))
                break;
            if (++id >= load->count) {
                id = 0;
                if (++which == 2)
                    which = 0;
                load = &tallyLoadTable[which];
            }
        }
        if (BitArrayTest(load->loaded, id))
            ok = 0;
        else {
            sprintf(name, load->format, load->names[id]);
            ok = StreamHogBlock(name, (SfAddress)(mData + 0x1acc4), 0x3800, id + load->base, (SfAddress)iMpSpriteLoader);
        }
        if (ok == 0)
            return;
        BitArraySet(load->loaded, id);
    }
}
