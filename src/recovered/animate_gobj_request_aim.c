#include "sf/recovered.h"

/* AnimateGobjRequestAim (SYPHON.MAP; iAnimateGobjAddToAimList, mAnimateAimListInfo, gGobjArray,
 * LOSGetGobjLOSTestPoint, EGSMathFIXMul). Registers an aim request for a game object: the aim point is the given
 * point, else the LOS test point of the target (or of the object the gobj's target index names), else a point
 * 0x640 along the root frame's facing from the root position (Y negated). Slot fields are authored names. */

void AnimateGobjRequestAim(SfAddress gobj, SfLosVector *point, SfAddress target, uint8_t use_gobj, uint8_t kind,
                           uint8_t request, int32_t data)
{
    typedef struct SfAnimateAimRequestView {
        uint8_t pad_00[0xC];
        int32_t active_0c;
        uint8_t kind_10;
        uint8_t pad_11[3];
        int32_t state_14;
        SfLosVector aim_18;
        int32_t data_28;
        uint8_t pad_2c[0x38];
    } SfAnimateAimRequestView;
    extern SfAnimateAimRequestView mAnimateAimListInfo[];
    extern int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);
    extern SfAddress *gGobjArray;
    extern void LOSGetGobjLOSTestPoint(SfAddress gobj, SfLosVector *point);
    SfLosVector aim;
    int32_t position[3];
    int32_t offset[3];
    uint8_t local = request;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);
    int16_t *index;
    uint8_t *frame;

    if (slot >= 0) {
        mAnimateAimListInfo[slot].active_0c = 1;
        mAnimateAimListInfo[slot].kind_10 = kind;
        mAnimateAimListInfo[slot].state_14 = 2;
        if (point != 0 && !use_gobj) {
            aim = *point;
        } else {
            index = *(int16_t **)(gobj + 20);
            if (index != 0 && *index >= 0 && target == 0 && !use_gobj) {
                target = gGobjArray[*index];
            }
            if (target != 0 && !use_gobj) {
                LOSGetGobjLOSTestPoint(target, &aim);
            } else {
                frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
                position[0] = *(int32_t *)(frame + 20);
                position[1] = *(int32_t *)(frame + 24);
                position[2] = *(int32_t *)(frame + 28);
                position[1] = -position[1];
                frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
                offset[0] = *(int16_t *)(frame + 4);
                offset[1] = *(int16_t *)(frame + 10);
                offset[2] = *(int16_t *)(frame + 16);
                offset[1] = -offset[1];
                offset[0] = EGSMathFIXMul(offset[0], 1600);
                offset[1] = EGSMathFIXMul(offset[1], 1600);
                offset[2] = EGSMathFIXMul(offset[2], 1600);
                aim.vx = position[0] + offset[0];
                aim.vy = position[1] + offset[1];
                aim.vz = position[2] + offset[2];
            }
        }
        mAnimateAimListInfo[slot].aim_18 = aim;
        mAnimateAimListInfo[slot].data_28 = data;
    }
}
