#include "sf/recovered.h"

/* BonesMod* sequence (SYPHON.MAP names), ported from SF3 main-b; gate helper iBonesModApplies in sf/recovered.h. */

void BonesModLengths(uint8_t *gobj)
{
    void iGameSysGobjForceFemaleSkeletonHackStep1(uint8_t *gobj);
    void iShrinkPlayerWhenCrawling(uint8_t *gobj);
    if (iBonesModApplies(gobj)) {
        iGameSysGobjForceFemaleSkeletonHackStep1(gobj);
        iShrinkPlayerWhenCrawling(gobj);
    }
}

void BonesModScalesAndAngles(uint8_t *gobj)
{
    void iGameSysGobjForceFemaleSkeletonHackStep2(uint8_t *gobj);
    if (iBonesModApplies(gobj)) {
        iGameSysGobjForceFemaleSkeletonHackStep2(gobj);
    }
}

void BonesModUndo(uint8_t *gobj)
{
    void EGSFrameUpdateHierarchy(SfAddress frame);
    if (iBonesModApplies(gobj)) {
        EGSFrameUpdateHierarchy(*(SfAddress *)(*(uint8_t **)(gobj + 8) + 0xc));
    }
}
