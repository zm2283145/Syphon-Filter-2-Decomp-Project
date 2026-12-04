#include "sf/recovered.h"

/* GARAGE.OVL +0xE2C: finish object initialization for three event kinds. */
void iGarageFinishInit(SF2MissionActor *actor, int32_t kind)
{
    extern int32_t garageSourceIndex;
    extern int32_t garageSecondaryIndex;
    extern int16_t garageDamageAmount;
    extern uint8_t garageDelayCount;
    extern void SF2Mission_GarageFirstAction(uint8_t *actor);
    extern void SF2Mission_GarageEvent18Action(uint8_t *actor);

    if (kind == 1) {
        int32_t index = actor->id;
        if (((SF2MissionEntry76 *)gameObjectsInfo)[index].group == 17) {
            garageSourceIndex = index;
            npcSetupHooks(index, (SfAddress)SF2Mission_GarageFirstAction, 0,
                          (SfAddress)SF2Mission_GarageEvent18Action);
            garageDamageAmount = actor->health->maximum / 4;
            garageDelayCount = 0;
            actor->health->current = 32767;
            npcCrouchRelease((const uint8_t *)actor);
            return;
        }
    }
    if (kind == 25) {
        int32_t index = actor->id;
        if (((SF2MissionEntry76 *)gameObjectsInfo)[index].group == 0) {
            garageSecondaryIndex = index;
            return;
        }
    }
    if (kind == 45)
        ((uint8_t *)actor->node)[8] |= 8;
}
