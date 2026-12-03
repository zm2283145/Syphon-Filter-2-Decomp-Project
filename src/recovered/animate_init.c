#include "sf/recovered.h"

void AnimateInit(void)
{
    extern uint8_t mAnimateAimListInfo[];
    int32_t offset;
    for (offset = 600; offset >= 0; offset -= 100) {
        mAnimateAimListInfo[offset + 1] = 0;
    }
}
