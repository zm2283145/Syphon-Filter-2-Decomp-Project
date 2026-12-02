#include "sf/recovered.h"

int32_t movieStartStreaming(void)
{
    extern void StClearRing(void);
    extern void StSetMask(int32_t, int32_t, int32_t);
    extern void EGSFileStreamPlay(void *, int32_t, int32_t);
    extern int32_t gEndFrameNumber;
    extern void *gMovieFile;
    extern uint8_t gMustStartStreamingFlag;

    StClearRing();
    StSetMask(0, 1, gEndFrameNumber);
    EGSFileStreamPlay(gMovieFile, 0, 0);
    gMustStartStreamingFlag = 0;
    return 0;
}
