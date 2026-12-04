#include "sf/recovered.h"

/* GARAGE.OVL +0xDA0: act on an actor carrying event 18 in player mode 9. */
void SF2Mission_GarageEvent18Action(uint8_t *actor)
{
    extern int32_t garagePlayerMode;
    extern uint8_t *gPlayerInfo;
    extern void SF2Mission_GarageReferenceAction(uint8_t *actor,
                                                 SfOffset4 *position,
                                                 int32_t mode);
    SfOffset4 position;

    if (*(int16_t *)(*(uint8_t **)(actor + 24) + 14) == 18 &&
        garagePlayerMode == 9) {
        position = *(SfOffset4 *)(*(uint8_t **)(gPlayerInfo + 12));
        SF2Mission_GarageReferenceAction(actor, &position, 1);
    }
}
