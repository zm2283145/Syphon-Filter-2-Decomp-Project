#include "sf/recovered.h"

/* ObjectBeamCheckAndDestroy: SYPHON.MAP name (port of SF3's match). If the object's linked object is a beam (kind 9),
 * kills it (health -1, hidden flag), removes its display anim and, when it is lit, hides its light and lens flare. */
void ObjectBeamCheckAndDestroy(uint8_t *gobj)
{
    typedef struct { uint8_t pad42[42]; uint8_t kind; uint8_t pad43[29]; int16_t link; int16_t pad74; } BeamObjectInfo;
    extern void ObjectBeamLightHide(uint8_t *gobj);
    extern void ObjectBeamRemoveLensFlare(uint8_t *gobj);
    extern void EGSDisplayDeleteAnim(void *camera, void *anim);
    extern uint8_t gCameraArray[];
    extern BeamObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    int link = gameObjectsInfo_l[*(int16_t *)(gobj + 2)].link;
    uint8_t *beam;

    if (link == -1)
        return;
    if (gameObjectsInfo_l[link].kind != 9)
        return;
    beam = gGobjArray_l[link];
    *(int16_t *)(*(uint8_t **)(beam + 24) + 8) = -1;
    beam[39] |= 2;
    EGSDisplayDeleteAnim(gCameraArray, *(void **)(beam + 8));
    if (beam[0] & 0x40) {
        if (beam[0] & 2)
            ObjectBeamLightHide(beam);
        ObjectBeamRemoveLensFlare(beam);
    }
}
