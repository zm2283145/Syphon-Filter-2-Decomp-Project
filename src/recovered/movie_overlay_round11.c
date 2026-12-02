#include "sf/recovered.h"

int32_t MovieClose(void)
{
    extern uint8_t movieOpenFlag;
    extern uint8_t movieState[];
    extern void movieStopInput(void);
    extern void movieStopStream(void);
    extern void movieClearDecoder(uint32_t mode);
    extern void movieClearOutput(uint32_t mode);
    extern void movieFreeState(uint8_t *state);

    if (movieOpenFlag) {
        movieStopInput();
        movieStopStream();
        movieClearDecoder(0);
        movieClearOutput(0);
        movieFreeState(movieState);
        movieOpenFlag = 0;
    }
    return 0;
}
