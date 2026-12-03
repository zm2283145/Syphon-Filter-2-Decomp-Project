#include "sf/recovered.h"

/* MOVIE overlay routine (agent ovl-b). Function/global names are SYPHON.MAP
 * names; movieCdErrorText is authored (unnamed rodata). */

int32_t MoviePlayNextFrame(void)
{
    struct SF2CdErrorText {
        char text[7];
    };
    extern uint8_t gMovieOpenFlag;
    extern uint8_t gMustStartStreamingFlag;
    extern uint8_t gPauseFlag;
    extern uint8_t gStartOfMovieFlag;
    extern uint8_t gEndOfMovieFlag;
    extern uint8_t gMovieJustOpenedFlag;
    extern uint8_t gLoopFlag;
    extern SfAddress gEndOfMovieCallbackFunction;
    extern SfAddress gMovieFile;
    extern const struct SF2CdErrorText movieCdErrorText;
    extern int32_t movieStartStreaming(void);
    extern int32_t movieResetStreaming(SfAddress file);
    extern int32_t movieStepA_GetFrame(void);
    extern int32_t movieStepB_DrawFrame(void);
    extern int32_t MovieWaitTillFinishDrawFrame(void);
    extern int32_t MovieRewind(void);
    extern int32_t MoviePause(void);
    extern void MovieClose(void);
    extern void SysStopMovie(void);
    int32_t result;
    int32_t tries;
    if (!gMovieOpenFlag)
        return 28;
    if (gMustStartStreamingFlag && !gPauseFlag) {
        result = movieStartStreaming();
        if (result)
            goto close;
        gMustStartStreamingFlag = 0;
    }
    if (gStartOfMovieFlag && !gPauseFlag) {
        for (tries = 0; tries < 10; tries++) {
            gEndOfMovieFlag = 0;
            result = movieStepA_GetFrame();
            if (result)
                goto close;
            if (!gEndOfMovieFlag)
                goto started;
            result = movieResetStreaming(gMovieFile);
            if (result)
                goto close;
            result = movieStartStreaming();
            if (result)
                goto close;
            if (!gEndOfMovieFlag)
                goto started;
        }
        MovieClose();
        SysStopMovie();
        *(struct SF2CdErrorText *)cdError = movieCdErrorText;
started:
        gStartOfMovieFlag = 0;
        gMovieJustOpenedFlag = 0;
    }
    result = movieStepB_DrawFrame();
    if (result)
        goto close;
    if (!gPauseFlag) {
        result = movieStepA_GetFrame();
        if (result)
            goto close;
    }
    result = MovieWaitTillFinishDrawFrame();
    if (result)
        goto close;
    if (!gEndOfMovieFlag)
        return 0;
    result = MovieWaitTillFinishDrawFrame();
    if (result)
        goto close;
    result = MovieRewind();
    if (result)
        goto close;
    if (!gLoopFlag) {
        result = MoviePause();
        if (result)
            goto close;
    }
    gEndOfMovieFlag = 0;
    if (gEndOfMovieCallbackFunction && !gLoopFlag) {
        gEndOfMovieCallbackFunction = 0;
        MovieClose();
    }
    return 0;
close:
    MovieClose();
    return result;
}