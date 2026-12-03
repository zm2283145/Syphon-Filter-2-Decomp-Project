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
