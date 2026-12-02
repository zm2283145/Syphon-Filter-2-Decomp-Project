#include "sf/recovered.h"

void InitFunction_077E8(uint8_t *gobj)
{
    extern void InitCallee_8015FFD0(uint8_t *gobj, uint32_t kind);
    gobj[0x25] = 0xFF;
    InitCallee_8015FFD0(gobj, 0x2E);
    InitCallee_8015FFD0(gobj, 0x19);
}

void ShadowLoadTexture(void)
{
    extern uint8_t shadowTexture_80169798;
    extern void InitCallee_800F1598(const int16_t *rect, const void *texture);
    int16_t rect[4];
    rect[0] = 0x3E0;
    rect[1] = 0x120;
    rect[2] = 0x10;
    rect[3] = 0x20;
    InitCallee_800F1598(rect, &shadowTexture_80169798);
}
