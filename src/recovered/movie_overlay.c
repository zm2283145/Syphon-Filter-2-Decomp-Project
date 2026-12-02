#include "sf/recovered.h"

uint16_t DecDCTBufSize(const uint16_t *header)
{
    return header[0];
}

int32_t MovieSetStreamBufferNumSectors(int32_t sectorCount)
{
    extern int32_t movieStreamBufferSectorCount;
    movieStreamBufferSectorCount = sectorCount;
    return 0;
}
