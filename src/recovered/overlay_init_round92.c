#include "sf/recovered.h"

void SYSCameraInit(void)
{
    extern void InitCallee_80025E40(void *destination, int32_t value, int32_t size);
    extern void InitCallee_800F4190(void *destination, int32_t value, int32_t size);
    extern uint8_t CameraBuffer0;
    extern uint8_t CameraBuffer1;
    extern uint8_t CameraBuffer2;
    extern int16_t CameraGlobal0;
    extern int32_t CameraGlobal1;
    extern int32_t CameraGlobal2;
    extern int32_t CameraGlobal3;
    CameraGlobal0 = 0;
    CameraGlobal1 = 0;
    CameraGlobal2 = 0;
    InitCallee_80025E40(&CameraBuffer0, 0, 0x230);
    InitCallee_80025E40(&CameraBuffer1, 0, 0x1950);
    InitCallee_800F4190(&CameraBuffer2, 0, 8);
    CameraGlobal3 = 0;
}
