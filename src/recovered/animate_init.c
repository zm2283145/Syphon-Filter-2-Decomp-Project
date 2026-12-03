#include "sf/recovered.h"

void AnimateInit(void)
{
    extern uint8_t mAnimateAimListInfo[];
    int32_t offset;
    for (offset = 600; offset >= 0; offset -= 100) {
        mAnimateAimListInfo[offset + 1] = 0;
    }
}

void AnimateGobj(SfAddress gobj, uint8_t value, uint8_t request)
{
    extern uint8_t mAnimateAimListInfo[];
    extern int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);
    uint8_t local = request;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);
    if (slot >= 0) {
        mAnimateAimListInfo[slot * 100 + 1] = value;
    }
}

void AnimateGobjRequestShotRecoil(SfAddress gobj, uint8_t recoil)
{
    typedef struct SfAnimateAimInfoView {
        uint8_t pad_00[0x44];
        uint8_t request_44;
        uint8_t pad_45[3];
        int32_t recoil_48;
        uint8_t pad_4c[0x18];
    } SfAnimateAimInfoView;
    extern SfAnimateAimInfoView mAnimateAimListInfo[];
    extern int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);
    uint8_t local = recoil;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);
    if (slot >= 0) {
        if (local) {
            mAnimateAimListInfo[slot].recoil_48 = 10;
        } else {
            mAnimateAimListInfo[slot].recoil_48 = 0;
        }
        mAnimateAimListInfo[slot].request_44 = 1;
    }
}

void AnimateGobjRequestHit(SfAddress gobj, SfVector3Words12 *direction, uint8_t hit)
{
    typedef struct SfVector16View { uint32_t word[4]; } SfVector16View;
    typedef struct SfAnimateAimInfoView {
        uint8_t pad_00[0x4C];
        uint8_t request_4c;
        uint8_t pad_4d[3];
        int32_t hit_50;
        SfVector16View direction_54;
    } SfAnimateAimInfoView;
    extern SfAnimateAimInfoView mAnimateAimListInfo[];
    extern int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);
    uint8_t local = hit;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);
    if (slot >= 0) {
        if (local) {
            mAnimateAimListInfo[slot].hit_50 = 10;
        } else {
            mAnimateAimListInfo[slot].hit_50 = 0;
        }
        mAnimateAimListInfo[slot].request_4c = 1;
        mAnimateAimListInfo[slot].direction_54 = *(SfVector16View *)direction;
        GTEMath_VectorNormal(mAnimateAimListInfo[slot].direction_54.word, mAnimateAimListInfo[slot].direction_54.word);
    }
}
