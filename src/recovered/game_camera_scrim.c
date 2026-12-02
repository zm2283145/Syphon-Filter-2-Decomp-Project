#include "sf/recovered.h"

void GameCameraSetScrimFlag(void *camera, uint8_t flag)
{
    ((uint8_t *)camera)[0x132C] = flag;
}

void GameCameraSetScrimFR(void *camera, uint32_t fr)
{
    *(uint32_t *)((uint8_t *)camera + 0x1328) = fr & 0xff;
}
