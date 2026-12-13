#include "sf/recovered.h"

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
