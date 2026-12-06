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

/* title_04198: Loads the five title menu sprites (NEW/LOAD/SEARCH/ONEPLAY/TWOPLAY.TIM) from the title HOG, creates and loads each texture, creates its sprite at POSITION plus a per-entry offset, colours it black and makes it semi-transparent. */
void title_04198(void)
{
    typedef struct SfTitleTexture { uint32_t word[11]; } SfTitleTexture;
    typedef struct SfTitleColor { uint8_t r, g, b, cd; } SfTitleColor;
    typedef struct SfTitleXY { uint8_t x, y; } SfTitleXY;
    typedef struct SfTitleEntry { uint8_t sprite[20]; SfTitleColor color; uint8_t unknown18[20]; } SfTitleEntry;
    typedef struct SfTitleHog { SfAddress header; uint32_t unknown4; } SfTitleHog;
    typedef struct SfTitleData {
        uint8_t unknown0000[0x9BD8];
        SfTitleEntry entries[5];
        uint8_t hogBuffer[0xE000];
    } SfTitleData;
    extern int16_t POSITION[];
    #define iTitleXY(px, py) ((SfTitleXY){ POSITION[0] + (px), POSITION[1] + (py) })
    extern SfTitleData *mData;
    extern const SfTitleColor D_8014BF84;
    extern char D_8014BF88[], D_8014BF90[], D_8014BF9C[], D_8014BFA8[], D_8014BFB4[];
    extern uint32_t EGSHogGetBlockByName(SfTitleHog *hog, const char *name, uint32_t *output);
    extern uint32_t EGSTextureCreate(SfTitleTexture *texture);
    extern void EGSTextureLoad(SfTitleTexture *texture);
    extern void EGSTextureCreateSprite(SfTitleTexture *texture, SfTitleEntry *sprite, int32_t x, int32_t y, int32_t a, int32_t b);
    extern void EGSTextureSetSpriteTransparency(SfTitleEntry *sprite, int32_t on);
    SfTitleTexture texture;
    SfTitleColor color = D_8014BF84;
    char *names[5] = { D_8014BF88, D_8014BF90, D_8014BF9C, D_8014BFA8, D_8014BFB4 };
    SfTitleXY pos[5] = { iTitleXY(106, 50), iTitleXY(41, 50), iTitleXY(43, 59), iTitleXY(-102, 50), iTitleXY(-2, 50) };
    int32_t i;
    uint8_t r, g, b;

    {
        SfTitleHog hog;
        SfTitleEntry *entry;

        hog.header = (SfAddress)mData->hogBuffer;
        for (i = 0; i < 5; i++) {
            EGSHogGetBlockByName(&hog, names[i], (uint32_t *)&texture);
            EGSTextureCreate(&texture);
            EGSTextureLoad(&texture);
            entry = &mData->entries[i];
            EGSTextureCreateSprite(&texture, entry, pos[i].x, pos[i].y, 0, 0);
            r = color.r;
            g = color.g;
            b = color.b;
            entry->color.r = r;
            entry->color.g = g;
            entry->color.b = b;
            EGSTextureSetSpriteTransparency(entry, 1);
        }
    }
}
