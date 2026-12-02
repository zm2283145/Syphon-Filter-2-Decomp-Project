#include "sf/recovered.h"

int32_t movieResetStreaming(void)
{
    extern SfFileSlot *gMovieFile;
    extern int32_t gEndFrameNumber;
    extern uint8_t gMustStartStreamingFlag;
    extern void StSetMask(int32_t, int32_t, int32_t);
    extern void StClearRing(void);
    extern void MovieClose(void);
    int32_t result = EGSFileRewind(gMovieFile);

    if (result != 0) {
        MovieClose();
        return result;
    }
    StSetMask(1, 1, gEndFrameNumber);
    StClearRing();
    gMustStartStreamingFlag = 1;
    return 0;
}
