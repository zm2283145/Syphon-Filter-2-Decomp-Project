#include "sf/recovered.h"

/* OBJ_BEAM.BNR: position-independent DLF.RFF object-behaviour module (beam /
 * flashlight objects).  Built with maspsx_adapter --pic-local-jumps and, for the
 * entry routine, --pic-local-calls (in-module JAL becomes BAL as in retail). */

/* AUTHORED name: OBJ_BEAM.BNR internal helper (no SYPHON.MAP symbol). */
void OBJ_BEAM_AddLensFlare(uint8_t *gobj)
{
    extern uint8_t *ObjectBeamGetLensFlareSourceObject(uint8_t *gobj);
    extern void MultiPlayerLensFlare(SfAddress model, int32_t a, int32_t size, int32_t b, int32_t c);
    uint8_t *source = ObjectBeamGetLensFlareSourceObject(gobj);
    if (source) {
        int32_t kind = gameObjectsInfo[*(int16_t *)(source + 2) * 76 + 42];
        SfAddress model = *(SfAddress *)(uintptr_t)(*(SfAddress *)(source + 8) + 12);
        int32_t size = 4096;
        if (kind == 65)
            size = 0xF000;
        MultiPlayerLensFlare(model, 1, size, 1, kind == 59);
    }
}

/* AUTHORED name: OBJ_BEAM.BNR entry routine (no SYPHON.MAP symbol). */
void OBJ_BEAM_Dispatch(uint8_t *message)
{
    extern void ObjectBeamLightShow(uint8_t *gobj);
    extern void ObjectBeamLightHide(uint8_t *gobj);
    extern void ObjectBeamRemoveLensFlare(uint8_t *gobj);
    extern void OBJ_BEAM_AddLensFlare(uint8_t *gobj);
    extern void BEAMObjInit(uint8_t *gobj);
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 8)];
    int32_t type = *(uint16_t *)message;
    if (type == 5) {
        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(gobj + 24) + 8) > 0 && !(gobj[0] & 0x40)) {
            gobj[0] |= 0x40;
            if (gobj[0] & 2)
                ObjectBeamLightShow(gobj);
            OBJ_BEAM_AddLensFlare(gobj);
        }
    } else if (type == 4) {
        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(gobj + 24) + 8) > 0 && (gobj[0] & 0x40)) {
            uint8_t flags = gobj[0];
            gobj[0] = flags & ~0x40;
            if (flags & 2)
                ObjectBeamLightHide(gobj);
            ObjectBeamRemoveLensFlare(gobj);
        }
    } else if (type == 40) {
        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(gobj + 24) + 8) <= 0)
            gobj[39] |= 2;
    } else if (type == 2) {
        BEAMObjInit(gobj);
    }
}
