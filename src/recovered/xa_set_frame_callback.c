#include "sf/recovered.h"

void SysXASetFrameCB(uint32_t argument)
{
    extern const uint8_t sf_xa_frame_callback_code[];
    snd_SetXACallbackFunction((uint32_t)(uintptr_t)sf_xa_frame_callback_code, argument, 0);
}
