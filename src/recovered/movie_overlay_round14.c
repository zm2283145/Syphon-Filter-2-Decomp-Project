#include "sf/recovered.h"

int32_t MoviePause(void)
{
    extern uint8_t movieOpenFlag;
    extern uint8_t moviePausedFlag;
    extern uint32_t movieStreamWord;
    extern void moviePauseDisplay(int32_t mode);
    extern void moviePauseStream(int32_t mode, int32_t zero, uint32_t state);
    extern void movieSyncStream(void);

    if (!movieOpenFlag)
        return 28;
    if (moviePausedFlag)
        return 0;
    moviePauseDisplay(1);
    moviePauseStream(1, 0, movieStreamWord);
    movieSyncStream();
    moviePausedFlag = 1;
    return 0;
}
