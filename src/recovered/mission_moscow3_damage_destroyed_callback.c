#include "sf/recovered.h"

/* MOSCOW3.OVL +0x28: light destroyed callback registered by Moscow3Init. */
void iMoscow3DamageDestroyedCallback(int32_t input)
{
    extern uint8_t mMoscow3Lights[];
    extern uint16_t numRemainingLights;
    extern int16_t mMoscow3ActorIndex;
    extern int32_t npcCluelessVisibilityOverride;
    extern void NPCSetAwarenessLevel(uint8_t *actor, int32_t level, int32_t reason);
    int32_t index = (int16_t)input;
    int32_t offset;
    offset = 0;
    do {
        if (*(int16_t *)(mMoscow3Lights + offset) == index) {
            if ((int16_t)--numRemainingLights <= 0) {
                uint8_t *actor = (uint8_t *)(uintptr_t)gGobjArray[mMoscow3ActorIndex];
                uint8_t *info = (uint8_t *)(uintptr_t)*(SfAddress *)(actor + 28);
                npcCluelessVisibilityOverride = 480;
                *(uint32_t *)(info + 12) &= ~15u;
            }
            NPCSetAwarenessLevel((uint8_t *)(uintptr_t)gGobjArray[mMoscow3ActorIndex], 2, 4);
            *(int16_t *)(mMoscow3Lights + offset + 2) = 0;
            break;
        }
        offset += 8;
    } while (offset < 32);
}
