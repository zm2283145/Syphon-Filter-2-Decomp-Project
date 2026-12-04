#include "sf/recovered.h"

/* GARAGE.OVL +0xCFC: dispatch the internal action when a point is near. */
void SF2Mission_GarageNearAction(const int32_t *other)
{
    extern int32_t garageSourceIndex;
    extern void SF2Mission_GarageReferenceAction(uint8_t *actor,
                                                 const int32_t *position,
                                                 int32_t mode);
    uint8_t *actor = (uint8_t *)(uintptr_t)gGobjArray[garageSourceIndex];
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(actor + 8) + 12);
    SfOffset4 position;
    int32_t distance;

    position.word[0] = *(int32_t *)(frame + 20);
    position.word[1] = *(int32_t *)(frame + 24);
    position.word[2] = *(int32_t *)(frame + 28);
    position.word[1] = -(int32_t)position.word[1];
    EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)position.word,
                                            other, &distance);
    if (distance < 640)
        SF2Mission_GarageReferenceAction(actor, other, 0);
}
