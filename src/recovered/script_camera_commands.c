#include "sf/recovered.h"

void ssCameraSector(uint32_t sector, uint32_t camera)
{
    SysPostMessage(15, 2, camera | 0x8000, (uint16_t)sector, 0, 0, 0, 0);
}

void ssCameraObjectOn(uint32_t object, uint32_t camera)
{
    SysPostMessage(15, 2, camera | 0x2000, (uint16_t)object, 0, 0, 0, 0);
}

void ssCameraObjectOff(uint32_t object, uint32_t camera)
{
    SysPostMessage(15, 2, camera | 0x1000, (uint16_t)object, 0, 0, 0, 0);
}

void ssCameraLens(uint32_t lens, uint32_t camera)
{
    SysPostMessage(15, 2, camera | 0x800, (uint16_t)lens, 0, 0, 0, 0);
}

void ssHelicopterAttachNpc(uint32_t npc, uint32_t helicopter)
{
    SysPostMessage(0x12, 5, helicopter, (uint16_t)npc, 0, 0, 0, 0);
}

void ssMonitorOn(uint32_t monitor, uint32_t on)
{
    SysPostMessage(on ? 0x10 : 0x11, 2, 0xFFFE, (uint16_t)monitor, 0, 0, 0, 0);
}
