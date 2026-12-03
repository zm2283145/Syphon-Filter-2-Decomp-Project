/* PAL-only variants of published US routines (all supplied PAL releases).
 *
 * These bodies are compiled only for the regional builds listed in
 * regional/variants.json; the US build keeps its own source under src/.
 */
#include "sf/recovered.h"

/* PAL also records the display line count while a movie is registered.
 * gPalMovieScreenLines: authored name - this PAL-only halfword has no
 * counterpart in the NTSC prototype SYPHON.MAP. */
int32_t EGSDisplayAddMovie(uint8_t *movie)
{
    extern uint16_t gPalMovieScreenLines;

    if (*(uint16_t *)(movie + 6) & 2)
        return 29;
    gPalMovieScreenLines = 240;
    *(uint16_t *)(movie + 6) |= 2;
    return 0;
}

int32_t EGSDisplayDeleteMovie(uint8_t *movie)
{
    extern uint16_t gPalMovieScreenLines;

    *(uint16_t *)(movie + 6) &= ~2u;
    gPalMovieScreenLines = 254;
    return 0;
}

/* PAL builds allocate 910 list nodes instead of the US 880. */
void EGSListInit(void)
{
    int32_t i;
    listCount = 0;
    for (i = 0; i < 910; ++i) {
        if (i < 909)
            tempList[i].next = (SfAddress)(uintptr_t)&tempList[i + 1];
        else
            tempList[i].next = 0;
        if (i)
            tempList[i].previous = (SfAddress)(uintptr_t)&tempList[i - 1];
        else
            tempList[i].previous = 0;
        tempList[i].value = 0;
    }
    listCache = (SfAddress)(uintptr_t)tempList;
    __asm__ volatile ("" : : : "memory");
}