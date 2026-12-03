#include "sf/recovered.h"

/* iGameSysGobjForceFemaleSkeletonHackStep1: SYPHON.MAP name (SF2 counterpart by size 336 and references iBonesModGetSkeletonType, mBonesModShoulderWidth, mBonesModArmLength). Writes per-skeleton shoulder width and arm lengths into the bone frames. The comparison kept in a boolean local reproduces retail's xori/beqz. */

void iGameSysGobjForceFemaleSkeletonHackStep1(uint8_t *gobj)
{
    extern uint8_t mBonesModShoulderWidth[];
    extern uint8_t mBonesModArmLength[][4];
    extern int32_t iBonesModGetSkeletonType(uint8_t *gobj);
    uint8_t *model = *(uint8_t **)(gobj + 8);
    int32_t type = iBonesModGetSkeletonType(gobj);
    SfBone *bone;

    int32_t male = type == 4;
    if (male)
        return;
    bone = (*(SfBone ***)(model + 0x18))[5];
    bone->frame_20->x_14 = mBonesModShoulderWidth[type];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[11];
    bone->frame_20->x_14 = -mBonesModShoulderWidth[type];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[3];
    bone->frame_20->y_18 = mBonesModArmLength[type][0];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[9];
    bone->frame_20->y_18 = mBonesModArmLength[type][1];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[2];
    bone->frame_20->y_18 = mBonesModArmLength[type][2];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[8];
    bone->frame_20->y_18 = mBonesModArmLength[type][3];
}
