#include "sf/recovered.h"

void EGSDisplayFlushCamera(uint8_t *display)
{
    EGSListFlush((SfAddress *)(display + 0x8C));
    EGSListFlush((SfAddress *)(display + 0x90));
    EGSListFlush((SfAddress *)(display + 0x94));
    EGSListFlush((SfAddress *)(display + 0x98));
    *(uint32_t *)(display + 0x9C) = 0;
}
