#include "sf/recovered.h"

/* iShadowAdd: SYPHON.MAP name (SF2 iShadowAdd's front half: null gobj / info / light checks, the gobj model flag 0x08 test and iShadowIsInFrontOfCamera). SF3 split SF2's iShadowAdd: this part records the gobj and its GobjGetViewZ depth in the 60-byte shadow slot; the vertex/colour/poly stage moved to 0x800B1A64, which iShadowAddIfSlotAvailable calls separately. */

uint8_t iShadowAdd(uint8_t *camera, uint8_t *gobj, void *slot)
{
    typedef struct SfShadow60 {
        uint8_t *gobj_00;
        uint8_t opaque_04[52];
        int32_t depth_38;
    } SfShadow60;

    extern uint8_t iShadowIsInFrontOfCamera(uint8_t *camera, uint8_t *gobj);

    extern int32_t GobjGetViewZ(uint8_t *camera, uint8_t *gobj, SfShadow60 *shadow);
    SfShadow60 *shadow = slot;

    if (gobj != 0 && *(uint8_t **)(gobj + 12) != 0 && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) != 0
        && !(*(*(uint8_t **)(gobj + 8) + 8) & 8) && iShadowIsInFrontOfCamera(camera, gobj)) {
        shadow->gobj_00 = gobj;
        shadow->depth_38 = GobjGetViewZ(camera, gobj, shadow);
        return 1;
    }
    return 0;
}