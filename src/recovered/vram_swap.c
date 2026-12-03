#include "sf/recovered.h"

/* VramSwap: SYPHON.MAP name (gTexturePageMap, gTextureCache); mVramSwapRect (gp 0x8011F1EC) is an authored name. Ported from SF3 main-b. gcc-2.7.2-psx. */

void VramSwap(uint8_t *texture)
{
    extern SfRectangleView mVramSwapRect;
    extern uint8_t gTexturePageMap[2][32];
    extern int32_t LoadImage(SfRectangleView *rect, SfAddress data);
    extern SfAddress sf_texture_cache __asm__("gTextureCache");
    SfRectangleView rect = mVramSwapRect;
    int32_t page = *(int32_t *)(texture + 0x18);
    int32_t x = page & 0x1F;
    int32_t y = page >> 5;
    int32_t other;

    if ((x & 0xF) < 6)
        other = x + 6;
    else
        other = x - 6;
    if ((x & 0xF) < 12) {
        gTexturePageMap[y][x] = 1;
        gTexturePageMap[y == 0][x] = 0;
        gTexturePageMap[0][other] = 0;
        gTexturePageMap[1][other] = 0;
    }
    if ((x & 0xF) < 6)
        x += 6;
    if (x >= 28)
        rect.height -= 32;
    rect.x = (x & 0xF) << 6;
    if (x >= 16)
        rect.y = 256;
    else
        rect.y = 0;
    LoadImage(&rect, sf_texture_cache);
}
