#include "sf/recovered.h"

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
