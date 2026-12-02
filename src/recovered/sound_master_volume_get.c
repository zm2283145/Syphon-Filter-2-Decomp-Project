#include "sf/recovered.h"

extern int8_t sf_master_volume_bytes[];

int32_t SysSoundGetMasterVolume(uint32_t index)
{
    return sf_master_volume_bytes[index];
}
