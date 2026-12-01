#include "sf/recovered.h"

uint32_t EGSMemAvail(void)
{
    return gStaticChunkCurrent - gStaticChunk;
}

void UnpauseTerrainStream(void)
{
    gTerrainStreamPause = 0;
    __asm__ volatile ("" : : : "memory");
    cdError[0] = 0;
    __asm__ volatile ("" : : : "memory");
}
