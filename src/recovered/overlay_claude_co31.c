#include "sf/recovered.h"

/* Claude overlay matcher round co31: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iUpdateTitle: Title-menu update callback: drops the cursor off item 1 while the card state is set; while the title movie is open fades the five menu entries (disabled ones dim by 10 to 0, the current item brightens to 200, the others settle at 70), else calls iTitleMovieDone. */
void iUpdateTitle(void)
{
    typedef struct { uint8_t r, g, b, cd; } SfTitleColor;
    typedef struct { uint8_t r, g, b; uint8_t unknown3[41]; } SfTitleMenuEntry;
    typedef struct { uint8_t unknown0[0x9A7C]; int32_t state; uint8_t unknown9A80[0x9BEC - 0x9A80]; SfTitleMenuEntry entries[5]; } SfTitleData;
    extern uint8_t movieOpenFlag;
    extern uint32_t gMovieFrameNumber;
    extern SfTitleData *mData;
    extern uint8_t mNumSyphonFiles;
    extern int32_t D_80156BE4[];
    extern void iTitleMovieDone(void);
    SfTitleColor color;
    int32_t i;

    if (D_80156BE4[0] == 1 && mData->state != 0)
        D_80156BE4[0] = 0;
    if (movieOpenFlag) {
        for (i = 0; i < 5; i++) {
            color.r = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r;
            color.g = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g;
            color.b = ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b;
            if ((i == 0 && mData->state == 6) || (i == 1 && (mData->state != 0 || !mNumSyphonFiles)) ||
                (i == 2 && mData->state != 6) || i >= 3 || gMovieFrameNumber >= 0x275) {
                if (color.r == 0)
                    continue;
                if (color.r > 10)
                    color.r -= 10;
                else
                    color.r = 0;
                color.g = color.b = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g = color.g;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b = color.b;
            } else {
                if (i == D_80156BE4[0]) {
                    if (color.r == 200)
                        continue;
                    if (color.r >= 190)
                        color.r = 200;
                    else
                        color.r += 10;
                } else {
                    if (color.r == 70)
                        continue;
                    if (color.r > 80)
                        color.r -= 10;
                    else if (color.r < 60)
                        color.r += 10;
                    else
                        color.r = 70;
                }
                color.g = color.b = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].r = color.r;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].g = color.g;
                ((SfTitleData *)(i * sizeof(SfTitleMenuEntry) + (uint8_t *)mData))->entries[0].b = color.b;
            }
        }
    } else {
        iTitleMovieDone();
    }
}
