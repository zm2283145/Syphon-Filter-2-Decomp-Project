#include "sf/recovered.h"

int32_t MovieRewind(void)
{
    extern uint8_t movieOpenFlag;
    extern uint32_t movieStateWord;
    extern uint8_t movieFlag19;
    extern uint8_t movieFlag1A;
    extern uint8_t movieFlag1B;
    extern uint8_t movieFlag1C;
    extern uint8_t movieFlag1E;
    extern int32_t movieRewindStream(uint32_t state);
    extern void movieClearDecoder(uint32_t mode);
    extern int32_t MovieClose(void);
    int32_t result;

    if (!movieOpenFlag)
        return 28;

    movieFlag19 = 1;
    movieFlag1A = 1;
    movieFlag1B = 0;
    movieFlag1C = 0;
    movieFlag1E = 1;
    result = movieRewindStream(movieStateWord);
    if (result) {
        MovieClose();
        return result;
    }
    movieClearDecoder(0);
    return 0;
}
