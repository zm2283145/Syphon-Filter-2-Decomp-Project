#include "sf/recovered.h"

int32_t EGSAnimGetFrame(const SfAnim *animation, SfAddress *frame)
{
    if (animation == 0)
        return 1;
    *frame = animation->frame;
    return 0;
}
