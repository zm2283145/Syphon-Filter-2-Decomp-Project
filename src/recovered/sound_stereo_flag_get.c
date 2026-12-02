#include "sf/recovered.h"

int32_t SysSoundGetStereoFlag(void)
{
    extern uint8_t sf_sound_stereo_flag;
    return sf_sound_stereo_flag == 0;
}
