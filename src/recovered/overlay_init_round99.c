#include "sf/recovered.h"

void EGSAnimHMDLink(uint8_t *object, uint8_t *parent, SfAddress animation, int32_t option)
{
    extern void InitCallee_80166728(uint8_t *parent, uint8_t *object, int32_t option);
    *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x10) + 0x20) = (SfAddress)(uintptr_t)parent;
    *(uint32_t *)(uintptr_t)(*(SfAddress *)(object + 0x10) + 0x28) |= 0x400000;
    *(SfAddress *)(object + 0x18) = 0;
    *(SfAddress *)(object + 0x24) = 0;
    if (!(*(uint32_t *)(uintptr_t)(*(SfAddress *)(object + 0x10) + 0x28) & 0x800000)
        && (!option || !*(SfAddress *)(parent + 0x10))) {
        InitCallee_80166728(parent, object, option);
    }
    *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x10) + 0x2C) = animation;
    *(SfAddress *)(object + 0x20) = 0;
}
