#include "sf/recovered.h"

int32_t MovieSetStreamBufferNumSectors(int32_t sectorCount)
{
    extern int32_t movieStreamBufferSectorCount;
    movieStreamBufferSectorCount = sectorCount;
    return 0;
}
