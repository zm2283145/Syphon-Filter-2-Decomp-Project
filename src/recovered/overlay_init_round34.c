#include "sf/recovered.h"

SfAddress EGSAnimCreateMasterAnim(SfAddress animation, uint32_t flags)
{
    extern SfAddress InitCallee_80166568(SfAddress animation, int32_t mode, uint32_t flags);
    extern void InitCallee_80017EAC(SfAddress master, SfAddress animation);
    SfAddress master;
    if (animation == 0) {
        return 0;
    }
    master = InitCallee_80166568(animation, 0, flags);
    if ((flags & 0x1000000) == 0) {
        InitCallee_80017EAC(master, animation);
    }
    *(SfAddress *)(uintptr_t)(master + 0x20) = animation;
    return master;
}
