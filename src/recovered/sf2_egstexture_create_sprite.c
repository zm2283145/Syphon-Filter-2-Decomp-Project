#include "sf/recovered.h"

int EGSTextureCreateSprite(uint8_t *tex, uint8_t *spr, int x, int y, int16_t w, uint16_t h)
{
    typedef struct { uint16_t offx; uint16_t offy; } Position;
    extern Position POSITION;
    extern uint16_t GetTPage_l(int tp, int abr, int x, int y) __asm__("GetTPage");
    int fmt;
    int shift;
    unsigned int tpage;

    if (tex == 0) {
        return 19;
    }
    fmt = *(uint32_t *)(tex + 12) & 3;
    shift = 2 - fmt;
    tpage = GetTPage_l(fmt, 0, *(int16_t *)(tex + 16), *(int16_t *)(tex + 18));
    *(uint32_t *)spr = fmt << 24;
    *(int16_t *)(spr + 4) = x - POSITION.offx;
    *(int16_t *)(spr + 6) = y - POSITION.offy;
    tpage &= 0x1f;
    if (w == 0) {
        *(uint16_t *)(spr + 8) = *(uint16_t *)(tex + 20) << shift;
    } else {
        *(uint16_t *)(spr + 8) = w;
    }
    if (h == 0) {
        *(uint16_t *)(spr + 10) = *(uint16_t *)(tex + 22);
    } else {
        *(uint16_t *)(spr + 10) = h;
    }
    *(uint16_t *)(spr + 12) = tpage;
    *(int16_t *)(spr + 24) = *(uint16_t *)(spr + 8) >> 1;
    *(int16_t *)(spr + 26) = *(uint16_t *)(spr + 10) >> 1;
    if (tpage < 16) {
        spr[14] = (*(int16_t *)(tex + 16) - tpage * 64) << shift;
    } else {
        spr[14] = (*(int16_t *)(tex + 16) - (tpage - 16) * 64) << shift;
    }
    spr[15] = *(uint16_t *)(tex + 18);
    *(uint16_t *)(spr + 16) = *(uint16_t *)(tex + 28);
    *(uint16_t *)(spr + 18) = *(uint16_t *)(tex + 30);
    spr[20] = 128;
    spr[21] = 128;
    spr[22] = 128;
    *(int32_t *)(spr + 32) = 0;
    *(int16_t *)(spr + 28) = 4096;
    *(int16_t *)(spr + 30) = 4096;
    *(int32_t *)(spr + 36) = 0;
    return 0;
}
