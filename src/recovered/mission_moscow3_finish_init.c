#include "sf/recovered.h"

/* MOSCOW3.OVL +0x600, installed by Moscow3Init. */
void iMoscow3FinishInit(uint8_t *object, int32_t event)
{
    typedef struct {
        int16_t object, active, x, z;
    } Moscow3LightEntry;
    extern int16_t mMoscow3ActorIndex, numRemainingLights;
    extern Moscow3LightEntry mMoscow3Lights[];
    extern void SF2Mission_Moscow3RestoreLightTarget(uint8_t *);
    extern void SF2Mission_Moscow3ChooseLight(uint8_t *);
    register const SF2MissionActor *actor __asm__("$4") = (const SF2MissionActor *)object;

    if (event == 1) {
        register uint16_t id __asm__("$4") = (uint16_t)actor->id;
        mMoscow3ActorIndex = id;
        npcSetupHooks((int16_t)id,
                      (SfAddress)SF2Mission_Moscow3RestoreLightTarget,
                      (SfAddress)SF2Mission_Moscow3ChooseLight, 0);
        return;
    }
    if (event == 63) {
        SfMatrixTranslation32View *frame = actor->node->frame;
        int32_t position[6];
        register uint16_t light __asm__("$4");
        int32_t index = numRemainingLights;

        position[0] = frame->translation.word[0];
        position[1] = frame->translation.word[1];
        position[2] = frame->translation.word[2];
        /* Keep the actor live through the Z store without emitting code. */
        __asm__ ("" : "=r"(actor) : "0"(actor), "m"(position[2]));
        position[1] = -position[1];
        light = (uint16_t)actor->id;
        mMoscow3Lights[index].active = 1;
        mMoscow3Lights[index].object = light;
        mMoscow3Lights[index].x = position[0];
        mMoscow3Lights[index].z = position[2];
        numRemainingLights = index + 1;
    }
}
