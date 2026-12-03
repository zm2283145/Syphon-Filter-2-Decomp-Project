#include "sf/recovered.h"

void MovementGobjGetSetPositionCAS(int16_t id, int32_t action)
{
    extern struct { uint8_t *gobj; uint8_t unknown_04[0x558]; } gPlayerInfo[];
    extern void CollisionGobjAllowSlidingFlag(uint8_t *gobj, int32_t allow);
    extern void MovementGobjReset();
    extern void movementExecuteResetFunction_ByRotation(void (*reset)(), uint8_t *gobj, int32_t *position, int32_t mode);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int32_t *position = 0;
    uint8_t player = gobj == gPlayerInfo[0].gobj ? 1 : gobj == gPlayerInfo[1].gobj;

    if (player)
        position = (int32_t *)(*(int32_t *)(gobj + 32) + 1328);
    if (action == 135 || action == 136) {
        if (player) {
            *(SfOffset4 *)position = **(SfOffset4 **)(gobj + 12);
            CollisionGobjAllowSlidingFlag(gobj, 0);
        }
    } else if (action == 137) {
        if (player) {
            CollisionGobjAllowSlidingFlag(gobj, 1);
            if (position[0] != -1 && position[1] != -1 && position[2] != -1) {
                movementExecuteResetFunction_ByRotation(MovementGobjReset, gobj, position, 0);
                position[2] = -1;
                position[1] = -1;
                position[0] = -1;
            }
        }
    }
}

