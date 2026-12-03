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
