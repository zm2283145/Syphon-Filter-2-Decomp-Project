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

void SF2Mission_Moscow3RestoreLightTarget(uint8_t *actor)
{
    extern int16_t numRemainingLights;
    extern uint8_t moscow3MovedTarget;
    extern int32_t moscow3SavedX, moscow3SavedZ;
    extern uint8_t *moscow3Player;
    extern void func_80083DA8(uint8_t *, int32_t);
    extern void NPCSetAwarenessLevel(uint8_t *, int32_t, int32_t);
    extern void NPCChangingTarget(int16_t, int16_t, int16_t);
    extern void CASRequestAction(int16_t, int32_t);
    extern void iMoscow3DamageDestroyedCallback(int32_t);
    uint8_t *initialState = *(uint8_t **)(actor + 28);
    auto inline uint32_t has_skill(uint32_t *bits, int32_t bit)
    {
        int32_t word;
        uint32_t mask;
        if ((uintptr_t)bits & 3) {
            bit += ((uintptr_t)bits & 3) * 8;
            bits = (uint32_t *)((uintptr_t)bits & ~3u);
        }
        word = bit >> 5;
        mask = 1u << (bit & 31);
        return bits[word] & mask;
    }

    if (numRemainingLights > 0) {
        int32_t timer = *(int16_t *)(initialState + 14);
        if (timer < 384) {
            if (*(int16_t *)(*(uint8_t **)(moscow3Player + 24) + 8) > 0) {
                if (has_skill(*(uint32_t **)(actor + 16), 8)) {
                    if (**(uint32_t **)(actor + 20) & 0x20000) {
                        uint8_t *target;
                        *(uint32_t *)(initialState + 4) |= 0x20000000u;
                        target = *(uint8_t **)(*(uint8_t **)(actor + 28) + 8);
                        *(uint32_t *)(target + 36) = (*(uint32_t *)(target + 36) & ~0x1f0000u) | 0x50000u;
                        (*(uint8_t **)(*(uint8_t **)(actor + 28) + 8))[56] = 0;
                        *(uint16_t *)(*(uint8_t **)(actor + 20) + 62) = 200;
                        func_80083DA8(actor, 320);
                    }
                }
            }
        } else if (timer < 480) {
            uint8_t *target;
            if ((*(uint32_t *)(initialState + 12) & 0x30) != 0x20)
                NPCSetAwarenessLevel(actor, 2, 4);
            if (**(uint32_t **)(actor + 28) & 0x80) {
                NPCChangingTarget(*(int16_t *)(actor + 2), *(int16_t *)(moscow3Player + 2),
                                  **(int16_t **)(actor + 20));
                (*(uint8_t **)(*(uint8_t **)(actor + 28) + 8))[56] = 0;
            }
            *(uint16_t *)(*(uint8_t **)(actor + 28) + 16) = *(uint16_t *)(moscow3Player + 2);
            CASRequestAction(*(int16_t *)(actor + 2), 43);
            target = *(uint8_t **)(*(uint8_t **)(actor + 28) + 8);
            *(uint32_t *)(target + 36) = (*(uint32_t *)(target + 36) & ~0x1f0000u) | 0x50000u;
        }
    }

    {
        uint8_t *state = *(uint8_t **)(actor + 28);
        if ((*(uint32_t *)(state + 12) & 0x30) == 0x10) {
            *(uint16_t *)(*(uint8_t **)(state + 8) + 42) = 20;
            (*(uint8_t **)(*(uint8_t **)(actor + 28) + 8))[59] = 0;
        }
    }
    DamageSetDestroyedCallback((SfAddress)(uintptr_t)iMoscow3DamageDestroyedCallback);
    if (moscow3MovedTarget) {
        int32_t *target = *(int32_t **)(*(uint8_t **)(actor + 28) + 8);
        int32_t x = moscow3SavedX;
        int32_t z = moscow3SavedZ;
        moscow3MovedTarget = 0;
        target[0] = x;
        target[2] = z;
    }
}

void SF2Mission_Moscow3ChooseLight(uint8_t *actor)
{
    typedef struct {
        int32_t x, y, z;
    } LightPosition;
    extern int16_t numRemainingLights;
    extern uint8_t mMoscow3Lights[], moscow3MovedTarget;
    extern int32_t moscow3SavedX, moscow3SavedZ;
    extern uint8_t *moscow3Player;

    auto inline void light_position(uint8_t *source, LightPosition *pos)
    {
        uint8_t *work = *(uint8_t **)(source + 8);
        uint8_t *node = *(uint8_t **)(work + 12);
        pos->x = *(int32_t *)(node + 20);
        pos->y = *(int32_t *)(node + 24);
        pos->z = *(int32_t *)(node + 28);
        pos->y = -pos->y;
    }

    if (numRemainingLights < 4) {
        if (numRemainingLights > 0) {
            int32_t found = 0, nearestPlayer = 0, nearestActive = 0;
            int32_t playerBest = 0x7fffffff, activeBest = 0x7fffffff, inactiveBest = 0x7fffffff;
            LightPosition player, current;
            int32_t i, offset;
            uint32_t *state;

            light_position(moscow3Player, &player);
            light_position(actor, &current);
            for (i = 0, offset = 0; i < 4; ++i, offset += 8) {
                int32_t x = *(int16_t *)(mMoscow3Lights + offset + 4);
                int32_t z = *(int16_t *)(mMoscow3Lights + offset + 6);
                int32_t dx = player.x - x;
                int32_t dz = player.z - z;
                int32_t distance = dx * dx + dz * dz;

                if (distance < playerBest) {
                    playerBest = distance;
                    nearestPlayer = i;
                }
                dx = current.x - x;
                dz = current.z - z;
                distance = dx * dx + dz * dz;
                if (*(int16_t *)(mMoscow3Lights + offset + 2)) {
                    if (distance < activeBest) {
                        activeBest = distance;
                        nearestActive = i;
                    }
                } else if (distance < inactiveBest) {
                    inactiveBest = distance;
                }
            }
            if (!*(int16_t *)(mMoscow3Lights + nearestPlayer * 8 + 2)) {
                found = 1;
                if (inactiveBest < activeBest && !moscow3MovedTarget) {
                    int32_t lightOffset = nearestActive * 8;
                    int32_t *target = *(int32_t **)(*(uint8_t **)(actor + 28) + 8);
                    int32_t oldX = target[0];
                    int32_t oldZ = target[2];
                    int32_t x = *(int16_t *)(mMoscow3Lights + lightOffset + 4);
                    int32_t z;
                    target[0] = x;
                    z = *(int16_t *)(mMoscow3Lights + lightOffset + 6);
                    moscow3MovedTarget = 1;
                    moscow3SavedX = oldX;
                    moscow3SavedZ = oldZ;
                    target[2] = z;
                }
            }
            state = *(uint32_t **)(actor + 28);
            *state &= ~0x80000000u;
            state = *(uint32_t **)(actor + 28);
            *state = (*state & ~0x40000000u) | ((uint32_t)found << 30);
        } else {
            uint32_t *state = *(uint32_t **)(actor + 28);
            *state &= ~0x80000000u;
            state = *(uint32_t **)(actor + 28);
            *state |= 0x40000000u;
        }
    }
}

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

/* Small mission-overlay routines.  Function and global names come from the
 * prototype SYPHON.MAP where a counterpart exists;names marked AUTHORED
 * have no map counterpart. */

/* MOSCOW3.OVL +0x6EC (map Moscow3Init).  +0x600 is iMoscow3FinishInit. */
void Moscow3Init(void)
{
    extern void (*gLevelSpecificFinishGobjInitCallback)(uint8_t *, int32_t);
    extern void iMoscow3FinishInit(uint8_t *object, int32_t event);
    extern uint8_t fogScrim[];
    extern int16_t numRemainingLights;
    gLevelSpecificFinishGobjInitCallback = iMoscow3FinishInit;
    numRemainingLights = 0;
    EGSDisplayRegisterFogScrim((uint32_t)(uintptr_t)fogScrim);
}
