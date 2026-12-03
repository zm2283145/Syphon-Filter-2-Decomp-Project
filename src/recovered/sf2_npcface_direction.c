#include "sf/recovered.h"

int NPCFaceDirection(uint8_t *gobj, int32_t *target)
{
    extern int abs(int);
    extern int ratan2(int y, int x);
    extern int rcos(int a);
    extern int rsin(int a);
    extern int32_t sf_npc_face_direction_delta_801333b4[]; /* map: function-static "delta" #559 */
    extern void MovementGobjSetOrientationXZ_l(uint8_t *gobj, int32_t *dir, int mode) __asm__("MovementGobjSetOrientationXZ");
    extern void MovementGobjRegisterCharacterMovement_l(uint8_t *gobj, int a, int b) __asm__("MovementGobjRegisterCharacterMovement");
    uint8_t *npc = *(uint8_t **)(gobj + 28);
    uint8_t *move = *(uint8_t **)(npc + 8);
    int16_t *m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
    int32_t fwd[4];
    int result = 1;
    int cur;
    int diff;
    int ad;

    fwd[0] = m[2];
    fwd[1] = m[5];
    fwd[2] = m[8];
    fwd[1] = -fwd[1];
    cur = ratan2(fwd[2], fwd[0]);
    diff = ratan2(target[2], target[0]) - cur;
    if (diff > 2048) {
        diff -= 4096;
    }
    if (diff < -2048) {
        diff += 4096;
    }
    ad = abs(diff);
    if (ad < 819) {
        *(uint32_t *)npc &= ~0x400;
        MovementGobjSetOrientationXZ_l(gobj, target, 0);
        MovementGobjRegisterCharacterMovement_l(gobj, 0, 6);
    } else {
    if (diff > 0) {
        cur += 819;
    } else {
        cur -= 819;
    }
    sf_npc_face_direction_delta_801333b4[0] = rcos(cur);
    sf_npc_face_direction_delta_801333b4[2] = rsin(cur);
    sf_npc_face_direction_delta_801333b4[1] = 0;
    MovementGobjSetOrientationXZ_l(gobj, sf_npc_face_direction_delta_801333b4, 0);
    MovementGobjRegisterCharacterMovement_l(gobj, 0, 6);
    result = 0;
    if (!(*(uint32_t *)npc & 0x400)) {
        *(int32_t *)(move + 16) = target[0];
        *(int32_t *)(move + 20) = target[1];
        *(int32_t *)(move + 24) = target[2];
        *(uint32_t *)npc |= 0x400;
    }
    }
    return result;
}
