#include "sf/recovered.h"

/* GARAGE.OVL +0xB8C: react to a destroyed object near the garage source. */
void iGarageDamageDestroyedCallback(int16_t index, int16_t target)
{
    extern int32_t garageSourceIndex;
    extern int32_t garageSecondaryIndex;
    extern uint8_t garageByte_8014C920;
    extern uint8_t *gPlayerInfo;
    extern void SF2Mission_GarageReferenceAction(uint8_t *actor,
                                                 int32_t *position,
                                                 int32_t mode);
    uint8_t *source = (uint8_t *)(uintptr_t)gGobjArray[garageSourceIndex];
    SfOffset4 first;
    SfOffset4 second;
    int32_t *first_ptr;
    int32_t distance;
    uint8_t *actor;
    uint8_t *frame;

    if (index == *(int16_t *)(gPlayerInfo + 2) &&
        target == garageSecondaryIndex) {
        garageByte_8014C920 = 1;
        return;
    }
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind != 95)
        return;
    first_ptr = (int32_t *)first.word;
    actor = (uint8_t *)(uintptr_t)gGobjArray[index];
    frame = *(uint8_t **)(*(uint8_t **)(actor + 8) + 12);
    first.word[0] = *(int32_t *)(frame + 20);
    first.word[1] = *(int32_t *)(frame + 24);
    first.word[2] = *(int32_t *)(frame + 28);
    first.word[1] = -(int32_t)first.word[1];
    frame = *(uint8_t **)(*(uint8_t **)(source + 8) + 12);
    second.word[0] = *(int32_t *)(frame + 20);
    second.word[1] = *(int32_t *)(frame + 24);
    second.word[2] = *(int32_t *)(frame + 28);
    second.word[1] = -(int32_t)second.word[1];
    EGSGeometry_GetFuzzyDistancePoint2Point((int32_t *)second.word,
                                            first_ptr, &distance);
    if (distance < 1280)
        SF2Mission_GarageReferenceAction(source, first_ptr, 0);
}
