#include "sf/recovered.h"

/* Bulk sweep round 27: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iTitleStart: Title-screen start: loads the title hog, sets up text, corner polys, selection boxes and the plasma background. */
typedef struct SfTitlePlasma { uint32_t type : 8; uint32_t flag : 1; uint32_t mode : 7; uint32_t width : 8; uint32_t height : 8; uint8_t b4; uint8_t b5; uint8_t b6; uint8_t b7; int32_t speed; } SfTitlePlasma; typedef struct SfTitleData { char *text; uint8_t unknown0004[0x8004 - 0x4]; int32_t windows[7]; uint8_t unknown8020[0x8098 - 0x8020]; uint8_t font[0x9A7C - 0x8098]; int32_t state; uint8_t unknown9A80[0x9A98 - 0x9A80]; uint8_t sprites[0x9CB4 - 0x9A98]; uint8_t hogBuffer[0x19CB4 - 0x9CB4]; SfTitlePlasma plasma; } SfTitleData; typedef struct SfTitleCorner { uint32_t tag; uint16_t h4; uint16_t h6; uint8_t unknown8[7]; uint8_t flags; int32_t xy[4]; } SfTitleCorner; typedef struct SfTitleHog { SfAddress header; uint32_t unknown4; } SfTitleHog; typedef struct SfTitleModeKey { uint8_t key; uint8_t unknown1[23]; } SfTitleModeKey; void iTitleStart(void)
{
    extern SfTitleData *mData;
    extern int32_t mTitleModeStackDepth;
    extern SfTitleModeKey D_801565E4[];
    extern uint8_t D_8014BA5C[8][2];
    extern int8_t D_8011F608;
    extern char D_8014BD50[];
    extern char D_8014BD60[];
    extern char *D_80158670[];
    extern SfTitleCorner D_801584C8[];
    extern int32_t mTitleSelection[];
    extern int32_t D_80157388[];
    extern int32_t D_801578F8[];
    extern int32_t D_80157E68[];
    extern uint8_t D_8014BD00[];
    extern void *EGSDisplayPacketAreaMalloc(int32_t size);
    extern void iTitleInit(SfTitleData *data);
    extern uint32_t EGSHogGetBlockByName(SfTitleHog *hog, const char *name, uint32_t *output);
    extern void iSetupTextPointers(int count, char **dest, char *text);
    extern void func_80143A40(void);
    extern void PlasmaInitPalette(int32_t count, uint8_t *keys);
    extern void PlasmaInit(SfTitlePlasma *plasma, int32_t width, int32_t height, int32_t type);
    SfTitleHog hog;
    SfAddress file;
    uint8_t *buffer;
    int32_t window;
    int32_t i;
    SfTitleData *data;
    SfTitlePlasma *plasma;
    SfTitleCorner *corner;
    int32_t *xy;
    int32_t *wh;

    InitStreamRequests();
    InterfaceForceOff(0, 0);
    mTitleModeStackDepth = 0;
    mData = EGSDisplayPacketAreaMalloc(0x1F1D4);
    iTitleInit(mData);
    if ((uint8_t)D_8011F608 < 2) {
        for (i = 0; i < sizeof(D_8014BA5C) / sizeof(D_8014BA5C[0]); i++)
            D_801565E4[i].key = D_8014BA5C[i][D_8011F608];
    }
    buffer = mData->hogBuffer;
    EGSFileOpen(D_8014BD50, &file);
    EGSHogOpen_Common(file, 0, 0, buffer, 0x10000);
    hog.header = (SfAddress)buffer;
    EGSHogGetBlockByName(&hog, D_8014BD60, (uint32_t *)mData);
    iSetupTextPointers(129, D_80158670, mData->text);
    func_80143A40();
    window = TextAddWindow(-114, -38, 220, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->windows[0] = window;
    TextSpriteInitialize(mData->sprites, 20);
    for (i = 0; i < 2; i++) {
        corner = &D_801584C8[i];
        EGSDisplayBuildPoly4F((uint8_t *)corner, i == 0 ? 0x5A3228 : 0x325A28, 0, 0, 0, 0);
        corner->h4 = 1;
        corner->h6 = 1;
        corner->flags |= 2;
        EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)corner);
    }
    xy = mTitleSelection;
    for (i = 0; i < 6; i++) {
        wh = xy + 1;
        wh[i * 2] = 0;
        xy[i * 2] = 0;
    }
    TextSpriteInitialize(mData->font, 410);
    data = mData;
    plasma = &data->plasma;
    EGSMiscMemset((uint32_t *)D_80157388, 0, 1392);
    EGSMiscMemset((uint32_t *)D_801578F8, 0, 1392);
    EGSMiscMemset((uint32_t *)D_80157E68, 0, 1128);
    PlasmaInitPalette(4, D_8014BD00);
    PlasmaInit(plasma, 16, 64, 26);
    data->plasma.b4 = 8;
    data->plasma.b6 = 4;
    data->plasma.b5 = 32;
    data->plasma.b7 = 32;
    plasma->mode |= 2;
    data->plasma.speed = 4075;
}
