#include "sf/recovered.h"

void iFriendlyGobjHandleEdges0Jump(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x128);
}

void iFriendlyGobjHandleEdges4(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x250);
}

void iFriendlyGobjHandleEdges8(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x378);
}

void iFriendlyGobjHandleEdges8Up(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x4A0);
}

void iFriendlyGobjHandleEdges12(uint8_t *gobj, uint8_t *friendly)
{
    extern void iFriendlyGobjHandleEdges(uint8_t *gobj, uint8_t *friendly, uint8_t *edges);
    iFriendlyGobjHandleEdges(gobj, friendly, friendly + 0x5C8);
}

int32_t iFriendlySolveForYOn2dLine(int32_t x0, int32_t y0, int32_t dx, int32_t dy, int32_t x)
{
    if (dx != 0) {
        return y0 + dy * (x - x0) / dx;
    }
    return 0;
}
