#include "sf/recovered.h"

void MovementGobjReset(uint8_t *gobj, uint8_t *reset)
{
    extern void EGSFrameSetMatrix_l(uint8_t *frame, int mode, void *m) __asm__("EGSFrameSetMatrix");
    extern void EGSFrameSetPosition_l(uint8_t *frame, int mode, void *pos) __asm__("EGSFrameSetPosition");
    extern void EGSFrameSetRotationMatrix_l(uint8_t *frame, int mode, void *m) __asm__("EGSFrameSetRotationMatrix");
    extern void EGSFrameSetRotationYXZ_l(uint8_t *frame, int mode, void *rot) __asm__("EGSFrameSetRotationYXZ");
    extern void EGSFrameSetOrientation_l(uint8_t *frame, int mode, void *dir, int roll) __asm__("EGSFrameSetOrientation");
    extern void EGSFrameUpdateNode_l(uint8_t *frame) __asm__("EGSFrameUpdateNode");
    extern void EGSFrameLookAtPoint_l(uint8_t *frame, int mode, void *point, int roll) __asm__("EGSFrameLookAtPoint");
    extern void EGSFrameUpdateHierarchy_l(uint8_t *frame) __asm__("EGSFrameUpdateHierarchy");
    extern void MovementGobjDetachFromParent_l(uint8_t *gobj) __asm__("MovementGobjDetachFromParent");
    extern void MovementGobjDetachChildren_l(uint8_t *gobj) __asm__("MovementGobjDetachChildren");
    extern void EGSFrameGetPosition_l(uint8_t *frame, uint8_t *ref, int32_t *pos) __asm__("EGSFrameGetPosition");
    extern void MovementBasicInfoReset_l(uint8_t *info, int32_t *value) __asm__("MovementBasicInfoReset");
    extern void EGSFrameGetRotationMatrix_l(uint8_t *frame, uint8_t *ref, int16_t *m) __asm__("EGSFrameGetRotationMatrix");
    extern void EGSGeometry_RotationMatrixToAngleYXZ_l(int16_t *m, int32_t *ang) __asm__("EGSGeometry_RotationMatrixToAngleYXZ");
    extern void iMovementGobjUpdateExtendedBodyInfo_l(uint8_t *gobj) __asm__("iMovementGobjUpdateExtendedBodyInfo");
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    uint8_t *move = *(uint8_t **)(gobj + 12);
    int32_t pos[4];
    int32_t ang[4];
    int16_t mat[16];
    int32_t v[4];

    switch (*(uint32_t *)(reset + 4)) {
    case 0:
        if (*(uint32_t *)(reset + 40) & 1) {
            EGSFrameSetMatrix_l(frame, 0, reset + 8);
        }
        break;
    case 1:
        if (*(uint32_t *)(reset + 56) & 1) {
            EGSFrameSetPosition_l(frame, 0, reset + 8);
        }
        if (*(uint32_t *)(reset + 56) & 2) {
            EGSFrameSetRotationMatrix_l(frame, 0, reset + 24);
        }
        break;
    case 2:
        if (*(uint32_t *)(reset + 40) & 1) {
            EGSFrameSetPosition_l(frame, 0, reset + 8);
        }
        if (*(uint32_t *)(reset + 40) & 2) {
            EGSFrameSetRotationYXZ_l(frame, 0, reset + 24);
        }
        break;
    case 3:
        if (*(uint32_t *)(reset + 44) & 1) {
            EGSFrameSetPosition_l(frame, 0, reset + 8);
        }
        if (*(uint32_t *)(reset + 44) & 2) {
            EGSFrameSetOrientation_l(frame, 0, reset + 24, *(int32_t *)(reset + 40));
        }
        break;
    case 4:
        if (*(uint32_t *)(reset + 44) & 0x100) {
            EGSFrameSetPosition_l(frame, 0, reset + 8);
        }
        if (*(uint32_t *)(reset + 44) & 0x200) {
            uint8_t *point = reset + 24;
            EGSFrameUpdateNode_l(frame);
            v[0] = *(int32_t *)(frame + 20);
            v[1] = *(int32_t *)(frame + 24);
            v[2] = *(int32_t *)(frame + 28);
            v[1] = -v[1];
            if (reset[44]) {
                *(int32_t *)(reset + 28) = v[1];
            }
            EGSFrameLookAtPoint_l(frame, 0, point, *(int32_t *)(reset + 40));
        }
        break;
    }
    if (*(uint8_t **)(frame + 32) != 0) {
        EGSFrameUpdateHierarchy_l(frame);
    }
    if (move != 0) {
        uint8_t *ref;
        MovementGobjDetachFromParent_l(gobj);
        MovementGobjDetachChildren_l(gobj);
        ref = 0;
        if (*(uint8_t **)(frame + 32) != 0) {
            ref = *(uint8_t **)(*(uint8_t **)(frame + 32) + 32);
        }
        EGSFrameGetPosition_l(frame, ref, pos);
        MovementBasicInfoReset_l(move, pos);
        EGSFrameGetRotationMatrix_l(frame, ref, mat);
        EGSGeometry_RotationMatrixToAngleYXZ_l(mat, ang);
        MovementBasicInfoReset_l(move + 128, ang);
        *(uint32_t *)(move + 260) &= ~0x100;
        iMovementGobjUpdateExtendedBodyInfo_l(gobj);
        *(int32_t *)(move + 340) = 0;
        *(int32_t *)(move + 356) = 0;
        *(int32_t *)(move + 360) = 0;
        *(int32_t *)(move + 364) = 0;
        *(int32_t *)(move + 372) = 0;
        *(int32_t *)(move + 376) = 0;
        *(int32_t *)(move + 380) = 0;
        *(uint32_t *)(move + 260) &= ~0x400;
        *(uint32_t *)(move + 260) &= ~0x800;
        *(int16_t *)(move + 262) = -32767;
    }
}
