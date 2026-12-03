#include "sf/recovered.h"

void ShadowRequestDraw(uint32_t request)
{
    extern SfAddress mShadowRequestList;
    EGSListAdd(&mShadowRequestList, request);
}
