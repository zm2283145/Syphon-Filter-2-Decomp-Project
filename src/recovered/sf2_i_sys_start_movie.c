#include "sf/recovered.h"

void iSysStartMovie(void)
{
    extern char mStrings[];
    extern int32_t gSystemStateWord __asm__("gSystemState");
    extern struct {
        uint8_t index;
        uint8_t unknown_01;
        uint8_t color24;
        uint8_t playing;
        uint8_t unknown_04[4];
        int16_t width;
        int16_t height;
        uint8_t unknown_0c[8];
        int32_t frame_size;
    } gMovieInfo;
    extern uint8_t gMovieCount;
    extern int32_t gMovieStartSector[];
    extern int32_t gMovieEndSector[];
    extern void MovieSetStreamBufferNumSectors(int32_t sectors);
    extern void MovieSetDoubleDecodeBuffers(int32_t enable);
    extern int32_t MovieOpen(int32_t start, int32_t end, int32_t width, int32_t height,
                             int32_t loops, void (*done)(void), char *name, int32_t frame_size);
    extern void SysPlayMovieCB(void);
    char *name = mStrings + 0x1f8;
    int32_t result;

    if (gSystemStateWord == 9)
        SysStatePop();
    MovieSetStreamBufferNumSectors(25);
    MovieSetDoubleDecodeBuffers(0);
    if (gMovieInfo.color24)
        EGSDeviceGraphicsSetColorMode(1);
    if (gMovieInfo.height)
        gMovieInfo.frame_size = 0x20f58;
    else
        gMovieInfo.frame_size = 0x25d78;
    if (gMovieInfo.index >= gMovieCount)
        result = 5;
    else
        result = MovieOpen(gMovieStartSector[gMovieInfo.index], gMovieEndSector[gMovieInfo.index],
                           gMovieInfo.width, gMovieInfo.height, -1, SysStopMovie, name,
                           gMovieInfo.frame_size);
    if (result == 0) {
        SysPlayMovieCB();
    } else {
        gMovieInfo.playing = 0;
        if (gSystemStateWord == 3)
            SysStatePop();
        SysStopMovie();
    }
}

