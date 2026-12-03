#include "sf/recovered.h"

/* SortDamage: SYPHON.MAP name (port of SF3's match). Sorts every active damage decal of gDamagePolys (60 records of
 * 56 bytes: four SVECTOR corners, active word at +32, four uv words at +40) into the ordering table of display buffer
 * 'buffer', using the current camera's 0x10 flag (+6 of a 480-byte camera) to pick the decal colour. */
void SortDamage(int buffer)
{
    typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT;
    typedef struct { int16_t v[4][4]; int32_t active; int32_t pad; uint32_t uv[4]; } DamagePoly;
    typedef struct { uint8_t pad0[6]; uint16_t flags; uint8_t pad8[472]; } EGSCamera;
    extern DamagePoly gDamagePolys[60];
    extern GsOT gOtbl_v[] __asm__("gOtbl");
    extern EGSCamera gCameraArray_v[] __asm__("gCameraArray");
    extern uint16_t gCurrentCamera;
    extern void EGSDisplaySortDamage(void *poly, int flag, uint32_t *ot, uint32_t *uv);
    DamagePoly *d;
    int i;

    for (i = 0; i < 60; i++) {
        d = &gDamagePolys[i];
        if (d->active)
            EGSDisplaySortDamage(d, gCameraArray_v[gCurrentCamera].flags & 0x10, gOtbl_v[buffer].org, d->uv);
    }
}