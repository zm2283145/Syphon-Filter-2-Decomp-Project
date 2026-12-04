#include "sf/recovered.h"

#include "sf3/recovered.h"

/* iMovementGobjUpdateCollisionAndTranslation: SF2 SYPHON.MAP name by position and size (SF2 0x80065E80, 480 bytes in both).
 * Updates a gobj's parent first (when the parent's movement flag 0x1000 is set) and the parent-child translation, then,
 * once per frame (movement flag 0x400), either resets a frozen gobj to its frame position or runs the collision update
 * for its collision mode (+258: 1 full, 5 LOS, 3/4 path - humans of type 1/2 use the human path test - else floor);
 * mode 0 or an attached display with a nonzero +32 value moves it by velocity/position instead. */
void iMovementGobjUpdateCollisionAndTranslation(uint8_t *gobj, uint8_t *mi)
{
    extern void iMovementGobjUpdateParentChildTranslation(uint8_t *gobj);
    extern uint8_t imovementGobjIsFrozen_m(uint8_t *gobj, uint8_t *mi) __asm__("imovementGobjIsFrozen");
    extern void MovementBasicInfoReset_m(uint8_t *mi, int32_t a) __asm__("MovementBasicInfoReset");
    extern void EGSFrameSetPosition_m(void *frame, void *rel, void *pos) __asm__("EGSFrameSetPosition");
    extern void MovementGobjUpdateVelocity_m(uint8_t *gobj, int32_t a, int32_t b) __asm__("MovementGobjUpdateVelocity");
    extern void MovementGobjUpdatePosition_m(uint8_t *gobj, int32_t a, int32_t b) __asm__("MovementGobjUpdatePosition");
    extern void CollisionGobjUpdate_m(uint8_t *gobj) __asm__("CollisionGobjUpdate");
    extern void CollisionGobjBasicUpdate_LOS_m(uint8_t *gobj) __asm__("CollisionGobjBasicUpdate_LOS");
    extern void CollisionGobjBasicUpdate_PathHuman_m(uint8_t *gobj) __asm__("CollisionGobjBasicUpdate_PathHuman");
    extern void CollisionGobjBasicUpdate_Path_m(uint8_t *gobj) __asm__("CollisionGobjBasicUpdate_Path");
    extern void CollisionGobjBasicUpdate_Floor_m(uint8_t *gobj) __asm__("CollisionGobjBasicUpdate_Floor");
    uint8_t *parent = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 388);
    uint8_t mode;

    if (parent != 0) {
        if (*(uint32_t *)(*(uint8_t **)(parent + 12) + 260) & 0x1000)
            iMovementGobjUpdateCollisionAndTranslation(parent, *(uint8_t **)(parent + 12));
        iMovementGobjUpdateParentChildTranslation(gobj);
    }
    if (*(uint32_t *)(mi + 260) & 0x400)
        return;
    mode = mi[258];
    if (!imovementGobjIsFrozen_m(gobj, mi)) {
        if (mode != 0) {
            if (*(uint8_t **)(*(uint8_t **)(gobj + 12) + 388) == 0) {
                uint8_t *f = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12) + 32);
                int32_t x = 0;
                if (f != 0)
                    x = *(int32_t *)(f + 32);
                if (x != 0)
                    goto move;
            }
            if (mode != 1) {
                if (mode == 5)
                    CollisionGobjBasicUpdate_LOS_m(gobj);
                else if (mode == 3 || mode == 4) {
                    if (gobj[38] == 1 || gobj[38] == 2)
                        CollisionGobjBasicUpdate_PathHuman_m(gobj);
                    else
                        CollisionGobjBasicUpdate_Path_m(gobj);
                } else
                    CollisionGobjBasicUpdate_Floor_m(gobj);
            } else
                CollisionGobjUpdate_m(gobj);
        } else {
        move:
            MovementGobjUpdateVelocity_m(gobj, 1, 0);
            MovementGobjUpdatePosition_m(gobj, 1, 0);
        }        *(uint32_t *)(mi + 260) |= 0x400;
    } else {
        MovementBasicInfoReset_m(mi, 0);
        EGSFrameSetPosition_m(*(void **)(*(uint8_t **)(gobj + 8) + 12), 0, *(void **)(gobj + 12));
        *(int32_t *)(mi + 340) = 0;
        *(uint32_t *)(mi + 260) &= ~0x400;
    }
}
