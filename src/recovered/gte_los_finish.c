#include "sf/recovered.h"

/* GTELOSFinish (port of SF3 main-b; the SF2 prototype SYPHON.MAP has one 672-byte GTELOSFinish here that retail splits\n * into the face setup at 0x80098D4C (iLOSSetupAnimFace, SF3 name) and this routine). Intersects the LOS line with every\n * candidate window face, records hits in losHitArray (max 20) and finishes with LOSVerifyHits (SYPHON.MAP; SF3 calls it LOSProcessHits). losSectorHitCount,\n * losSectorHitArray, losHitCount, losHitArray are SF2 MAP names; losAnimFace, losGobjFace, losLine follow SF3. */

void GTELOSFinish(uint8_t *los)
{
    extern uint32_t losSectorHitCount;
    extern uint32_t losHitCount;
    extern SfLosWindow losSectorHitArray[];
    extern SfLosHitRec losHitArray[];
    extern SfLosFaceBuf losAnimFace;
    extern SfLosFaceBuf losGobjFace;
    extern uint8_t losLine[];
    extern void iLOSSetupAnimFace(SfLosWindow *window, SfLosFaceBuf *face);
    extern void TransformGobjFaceToWorld(SfLosFaceBuf *src, void *matrix, SfLosFaceBuf *dst);
    extern int32_t LOSGeometry_GetIntersectLine2AnimFacePlane(uint8_t *line, SfLosFaceBuf *face, int32_t *point, int32_t *normal);
    extern void LOSVerifyHits(uint8_t *los);
    SfLosWindow *window;
    SfLosFaceBuf *face;
    SfLosHitRec *hit;
    uint8_t *poly;
    uint32_t i;
    int32_t count;

    for (i = 0; i < losSectorHitCount; i++) {
        face = &losAnimFace;
        window = &losSectorHitArray[i];
        hit = &losHitArray[losHitCount];
        if (window->gobj_08)
            face = &losGobjFace;
        poly = window->poly_00;
        count = 3;
        if (*(int32_t *)poly < 0)
            count = 4;
        iLOSSetupAnimFace(window, &losAnimFace);
        if (window->gobj_08) {
            face->count_14 = count;
            TransformGobjFaceToWorld(&losAnimFace, *(void **)(window->gobj_08 + 0xC), face);
        }
        if (!LOSGeometry_GetIntersectLine2AnimFacePlane(losLine, face, hit->point_20, hit->normal_10)) {
            hit->gobj_48 = window->gobj_08;
            hit->poly_4c = poly;
            hit->data_08 = window->data_0c;
            hit->type_0c = 0;
            if (losHitCount < 19)
                losHitCount++;
        }
    }
    LOSVerifyHits(los);
}
