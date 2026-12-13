/* PAL TITLE localized interface lines, menu placement and player strings. */

uint8_t AnimateMemCardScreen(uint8_t start, int32_t step)
{
    extern uint8_t *gInterface;
    extern uint8_t *mData;
    extern uint8_t D_8014BA70[];
    extern uint32_t D_80157388[];
    extern uint32_t D_801578F8[];
    extern uint32_t D_80157E68[];
    extern void TitleCallee_800621C4(int32_t kind, void *style, uint32_t *frame, uint32_t *line,
                                     uint8_t *packets);
    extern void TitleCallee_800623B8(uint32_t *line, int32_t cols, int32_t rows, int32_t x,
                                     int32_t y, int32_t dx, int32_t dy, int32_t w, int32_t h);
    extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame,
                                       uint32_t *line);
    extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line);
    uint8_t *iface = gInterface;
    uint8_t *line = iface + TITLE_LINE_OFFSET;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            TitleCallee_800621C4(13, D_8014BA70, D_80157388, D_801578F8, mData + 0x19CB4);
            TitleCallee_800623B8(D_80157E68, 20, 10, -124, 120, -42, 58, 5, 6);
            EGSDisplayBuildLineF(line, 0xB4645A, 0x440080, 0x440080);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
            line = iface + (TITLE_LINE_OFFSET + 24);
            EGSDisplayBuildLineF(line, 0xB4645A, 0x370080, 0x440080);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
        } else {
            EGSDisplayDeletePoly(gTextCamera, line);
            line = iface + (TITLE_LINE_OFFSET + 24);
            EGSDisplayDeletePoly(gTextCamera, line);
        }
    } else {
        *(uint32_t *)(iface + (TITLE_LINE_OFFSET + 16)) = ((128 - step * 139 / 12) & 0xFFFF) | 0x440000;
    }
    InterfaceAnimateBorder(step, 13, D_80157388, D_801578F8);
    InterfaceAnimateGrid(step, 20, 10, D_80157E68);
    return 1;
}

uint8_t AnimateTwoPlayerScreen(uint8_t start, int32_t step)
{
    extern uint8_t *gInterface;
    extern uint8_t *mData;
    extern uint8_t D_8014BAE0[];
    extern uint8_t D_8014BB48[];
    extern uint32_t D_80157388[];
    extern uint32_t D_801578F8[];
    extern uint32_t D_80157E68[];
    extern int32_t D_80157A70;
    extern int32_t D_80157A74;
    extern int32_t D_80157B30;
    extern int32_t D_80157B34;
    extern int32_t D_801575D8;
    extern int32_t D_801575E8;
    extern int32_t D_801578E0;
    extern int32_t D_801578F0;
    extern void TitleCallee_800621C4(int32_t kind, void *style, uint32_t *frame, uint32_t *line,
                                     uint8_t *packets);
    extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame,
                                       uint32_t *line);
    extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line);
    register uint8_t *frame __asm__("$17"); /* register hint: retail keeps the border-frame pointer (later the second header line) in s1; emits no code */
    uint8_t *iface;
    uint8_t *line = gInterface + TITLE_LINE_OFFSET;
    uint8_t *packets;
    int32_t i;
    int32_t x;
    int32_t y;
    int32_t x0;
    int32_t x1;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            frame = (uint8_t *)D_80157388;
            packets = mData + 0x19CB4;
            line = (uint8_t *)D_801578F8;
            TitleCallee_800621C4(12, D_8014BAE0, (uint32_t *)frame, (uint32_t *)line, packets);
            D_80157B34 = 0x04000400;
            D_80157B30 = 0x04000400;
            D_80157A74 = 0x04000400;
            D_80157A70 = 0x04000400;
            TitleCallee_800621C4(15, D_8014BB48, (uint32_t *)(frame + 576), (uint32_t *)(line + 576), packets);
            D_801575E8 = 0xFFBCFF98;
            D_801575D8 = 0xFFB0FF9E;
            D_801578F0 = 0xFFBC005B;
            D_801578E0 = 0xFFB0004D;
            line = (uint8_t *)D_80157E68;
            for (x = -163, i = 0; i < 28; i++, x += 12) {
                if (i < 7)
                    y = -68;
                else if (i < 19)
                    y = -100;
                else if (i == 19)
                    y = -90;
                else
                    y = -68;
                EGSDisplayBuildLineF(line, 0, (x & 0xFFFF) | (y << 16), (x & 0xFFFF) | 0x5F0000);
                *(int16_t *)(line + 4) = 5;
                line += 24;
            }
            for (x = -94, i = 0; i < 19; i++, x += 10) {
                x0 = i < 3 ? -82 : -168;
                if (i == 0)
                    x1 = 62;
                else
                    x1 = i < 3 ? 72 : 168;
                EGSDisplayBuildLineF(line, 0, (x0 & 0xFFFF) | (x << 16), x1 | (x << 16));
                *(int16_t *)(line + 4) = 5;
                line += 24;
            }
            iface = gInterface;
            line = iface + TITLE_LINE_OFFSET;
            EGSDisplayBuildLineF(line, 0xB4645A, 0x190004, 0x1D0000);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
            frame = iface + (TITLE_LINE_OFFSET + 24);
            EGSDisplayBuildLineF(frame, 0xB4645A, 0x1D0000, 0x1D0000);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, frame);
            EGSDisplayBuildLineF(iface + (TITLE_LINE_OFFSET + 48), 0xB4645A, 0x510000, 0x55FFFC);
        } else {
            uint8_t *p;
            for (i = 0, p = line; i < 3; i++, p += 24) {
                if (*(int32_t *)p != 0)
                    EGSDisplayDeletePoly(gTextCamera, p);
            }
        }
    }
    InterfaceAnimateBorder(step, 27, D_80157388, D_801578F8);
    InterfaceAnimateGrid(step, 28, 19, D_80157E68);
    *(int32_t *)(line + 44) = (step * 52 / 12 + 29) << 16;
    if (step >= 10) {
        if (*(int32_t *)(line + 48) == 0)
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line + 48);
    } else {
        if (*(int32_t *)(line + 48) != 0)
            EGSDisplayDeletePoly(gTextCamera, line + 48);
    }
    return 1;
}

uint8_t AnimateTallyScreen(uint8_t start, int32_t step)
{
    extern uint8_t *gInterface;
    extern uint8_t *mData;
    extern uint8_t D_8014BBD8[];
    extern uint8_t D_8014BC38[];
    extern uint32_t D_80157388[];
    extern uint32_t D_801578F8[];
    extern uint32_t D_80157E68[];
    extern int32_t D_80157A58;
    extern int32_t D_80157AEC;
    extern int32_t D_801575B8;
    extern int32_t D_801575A8;
    extern int32_t D_80157738;
    extern int32_t D_80157740;
    extern void TitleCallee_800621C4(int32_t kind, void *style, uint32_t *frame, uint32_t *line,
                                     uint8_t *packets);
    extern void InterfaceAnimateBorder(int32_t step, int32_t total, uint32_t *frame,
                                       uint32_t *line);
    extern void InterfaceAnimateGrid(int32_t step, int32_t cols, int32_t rows, uint32_t *line);
    register uint8_t *frame __asm__("$17");
    int32_t dx, top, bottom;
    uint8_t *line = gInterface + TITLE_LINE_OFFSET;
    register uint8_t *packets __asm__("$16");
    int32_t i;
    int32_t x;
    int32_t y;
    int32_t x0;
    int32_t x1;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            frame = (uint8_t *)D_80157388;
            packets = mData + 0x19CB4;
            /* Keep the border-frame address live through packet setup. */
            __asm__ ("" : "=r"(frame) : "0"(frame));
            line = (uint8_t *)D_801578F8;
            TitleCallee_800621C4(11, D_8014BBD8, (uint32_t *)frame, (uint32_t *)line, packets);
            D_80157A58 = 0xFFA60058;
            D_80157AEC = 0xFFA6FFA8;
            TitleCallee_800621C4(9, D_8014BC38, (uint32_t *)(frame + 528), (uint32_t *)(line + 528), packets);
            D_801575B8 = 0xFFA6FFAC;
            D_801575A8 = 0xFFB0FFAC;
            D_80157738 = 0xFFA60054;
            D_80157740 = 0xFFB00054;
            line = (uint8_t *)D_80157E68;
            for (x = -163, i = 0; i < 28; i++, x += 12) {
                if (i < 8)
                    y = -81;
                else if (i < 20)
                    y = -100;
                else
                    y = -81;
                EGSDisplayBuildLineF(line, 0, (x & 0xFFFF) | ((uint32_t)y << 16), (x & 0xFFFF) | 0x5F0000);
                {
                    register int32_t depth __asm__("$2") = 5;
                    *(int16_t *)(line + 4) = depth;
                }
                line += 24;
            }
            for (x = -94, i = 0; i < 19; i++, x += 10) {
                x0 = i < 2 ? -76 : -168;
                x1 = i < 2 ? 76 : 168;
                EGSDisplayBuildLineF(line, 0, (x0 & 0xFFFF) | ((uint32_t)x << 16), x1 | ((uint32_t)x << 16));
                *(int16_t *)(line + 4) = 5;
                line += 24;
            }
            line = gInterface + TITLE_LINE_OFFSET;
            for (i = 0; i < 4; ++i) {
                EGSDisplayBuildLineF(line + i * 24, 0xB4645A, 0x04000400, 0x04000400);
                EGSDisplayAddPoly((uint8_t *)gTextCamera, line + i * 24);
            }
        } else {
            uint8_t *p;
            for (i = 0, p = line; i < 4; i++, p += 24) {
                if (*(int32_t *)p != 0)
                    EGSDisplayDeletePoly(gTextCamera, p);
            }
        }
    }

    InterfaceAnimateBorder(step, 20, D_80157388, D_801578F8);
    InterfaceAnimateGrid(step, 28, 19, D_80157E68);
    top = 12 - step * 10 / 12;
    dx = step * 40 / 12;
    bottom = 12 + step * 42 / 12;
    *(int32_t *)(line + 16) = ((-120 - dx) & 0xFFFF) | 0xC0000;
    *(int32_t *)(line + 20) = ((-120 + dx) & 0xFFFF) | 0xC0000;
    *(int32_t *)(line + 40) = 0xFF88 | ((uint32_t)top << 16);
    *(int32_t *)(line + 44) = 0xFF88 | ((uint32_t)bottom << 16);
    *(int32_t *)(line + 64) = ((120 - dx) & 0xFFFF) | 0xC0000;
    *(int32_t *)(line + 68) = ((120 + dx) & 0xFFFF) | 0xC0000;
    *(int32_t *)(line + 88) = 120 | ((uint32_t)top << 16);
    *(int32_t *)(line + 92) = 120 | ((uint32_t)bottom << 16);
    return 1;
}

int32_t AnimateLevel(int32_t arg0, int32_t arg1) {
    extern uint8_t D_8014BC88[];
    extern uint8_t D_80157388[];
    extern uint8_t D_801578F8[];
    extern uint8_t D_80157E68[];
    extern uint8_t *gInterface[];
    extern int32_t mData;
    uint8_t *line = gInterface[0] + TITLE_LINE_OFFSET;
    uint8_t *iface = line - TITLE_LINE_OFFSET;
    if (arg1 < 0) {
        return arg0 & 0xFF;
    }
    if (arg1 == 0) {
        if (arg0 & 0xFF) {
            TitleCallee_800621C4(0xE, (int32_t) D_8014BC88, (int32_t) D_80157388, (int32_t) D_801578F8, mData + 0x19CB4);
            TitleCallee_800623B8((int32_t) D_80157E68, 0x10, 0x12, -0x5A, 0x66, -0x5F, 0x58, 5, 6);
            iface = gInterface[0];
            line = iface + TITLE_LINE_OFFSET;
            EGSDisplayBuildLineF((int32_t) line, 0xB4645A, 0x61FF99, 0x61FF99);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
            line = iface + (TITLE_LINE_OFFSET + 24);
            EGSDisplayBuildLineF((int32_t) line, 0xB4645A, 0x58FF99, 0x61FF99);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
        } else {
            EGSDisplayDeletePoly(gTextCamera, line);
            line = iface + (TITLE_LINE_OFFSET + 24);
            EGSDisplayDeletePoly(gTextCamera, line);
        }
    } else {
        *(int32_t *)(iface + (TITLE_LINE_OFFSET + 16)) = (((-0x67 - (-(arg1 * 0x74) / 12)) & 0xFFFF) | 0x610000);
    }
    InterfaceAnimateBorder(arg1, 0xE, (int32_t) D_80157388, (int32_t) D_801578F8);
    InterfaceAnimateGrid(arg1, 0x10, 0x12, (int32_t) D_80157E68);
    return 1;
}

void title_01718(void)
{
    struct Rect { int32_t x; int32_t y; int32_t w; int32_t h; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern struct Rect D_8014BD20[];
    extern char *D_80158698;
    extern char *D_80158690;
    extern char *D_8015868C;

    extern int32_t TextAddString(int32_t window, char *text, int32_t a, int32_t b);
    int32_t i;
    int32_t *rect;
    int32_t w1;
    int32_t w2;
    int32_t w4;
    int32_t w5;

    for (i = 0; i < 2; i++) {
        if (*(int32_t *)(mData + 0x9a90 + i * 4) != -1) {
            TextRemoveWindowNow(*(int32_t *)(mData + 0x9a90 + i * 4));
            *(int32_t *)(mData + 0x9a90 + i * 4) = -1;
        }
    }
    switch (mTitleMode) {
    case 4:
    case 7:
        w1 = TextAddWindow(D_8014BD20[0].x, D_8014BD20[0].y, D_8014BD20[0].w, D_8014BD20[0].h);
        TextSetWindowColor(w1, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w1, 1);
        *(int32_t *)(mData + 0x9a90) = w1;
        TextAddString(w1, D_80158698, -1, 0);
        TextAddString(*(int32_t *)(mData + 0x9a90), D_80158690, -1, 0);
        break;
    case 8:
        rect = &D_8014BD20[1].x;
        w2 = TextAddWindow(rect[0], rect[1], rect[2], rect[3]);
        TextSetWindowColor(w2, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w2, 1);
        *(int32_t *)(mData + 0x9a90) = w2;
        TextAddString(w2, D_80158698, -1, 0);
        rect += 4;
        w4 = TextAddWindow(rect[0], rect[1], rect[2], rect[3]);
        TextSetWindowColor(w4, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w4, -1);
        *(int32_t *)(mData + 0x9a94) = w4;
        TextAddString(w4, D_8015868C, -1, 0);
        TextAddString(*(int32_t *)(mData + 0x9a94), D_80158690, -1, 0);
        break;
    case 13:
        w5 = TextAddWindow(D_8014BD20[3].x, D_8014BD20[3].y, D_8014BD20[3].w, D_8014BD20[3].h);
        TextSetWindowColor(w5, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w5, -1);
        *(int32_t *)(mData + 0x9a90) = w5;
        TextAddString(w5, D_80158690, -1, 0);
        break;
    }
}

typedef struct SfTitlePlasma { uint32_t type : 8; uint32_t flag : 1; uint32_t mode : 7; uint32_t width : 8; uint32_t height : 8; uint8_t b4; uint8_t b5; uint8_t b6; uint8_t b7; int32_t speed; } SfTitlePlasma; typedef struct SfTitleData { char *text; uint8_t unknown0004[0x8004 - 0x4]; int32_t windows[7]; uint8_t unknown8020[0x8098 - 0x8020]; uint8_t font[0x9A7C - 0x8098]; int32_t state; uint8_t unknown9A80[0x9A98 - 0x9A80]; uint8_t sprites[0x9CB4 - 0x9A98]; uint8_t hogBuffer[0x19CB4 - 0x9CB4]; SfTitlePlasma plasma; } SfTitleData; typedef struct SfTitleCorner { uint32_t tag; uint16_t h4; uint16_t h6; uint8_t unknown8[7]; uint8_t flags; int32_t xy[4]; } SfTitleCorner; typedef struct SfTitleHog { SfAddress header; uint32_t unknown4; } SfTitleHog; typedef struct SfTitleModeKey { uint8_t key; uint8_t unknown1[23]; } SfTitleModeKey; void iTitleStart(void)
{
    extern SfTitleData *mData;
    extern int32_t mTitleModeStackDepth;
    extern SfTitleModeKey D_801565E4[];
    extern uint8_t D_8014BA5C[9][2];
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
    EGSMiscMemset((uint32_t *)D_80157388, 0, 1296);
    EGSMiscMemset((uint32_t *)D_801578F8, 0, 1296);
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

void title_048A0(void)
{
    extern uint32_t mMovieInterruptTime;
    extern uint32_t D_80156BE4[];
    extern uint8_t movieOpenFlag;
    extern uint8_t *mStartupMovies[];
    extern void SysStopMovie(void);
    extern void UnpauseTerrainStream(void);
    extern void SysPlayMovie(uint8_t *movie);
    extern void iTitlePushMode(int32_t mode);

    if (gSystemTick[0] >= mMovieInterruptTime) {
        if ((int32_t)D_80156BE4[0] >= 4 || !movieOpenFlag) {
            SysStopMovie();
            UnpauseTerrainStream();
            while (*mStartupMovies[++D_80156BE4[0]] == 0xFF && D_80156BE4[0] < 5)
                ;
            if (D_80156BE4[0] < 5) {
                SysPlayMovie(mStartupMovies[D_80156BE4[0]]);
                mMovieInterruptTime = gSystemTick[0] + 40;
            } else {
                iTitlePushMode(0);
            }
        }
    }
}

void sf_title_setup_mp_80151228(void) {
    extern uint8_t D_8014C010[];
    extern int32_t D_801565E0;
    extern int32_t D_80156BE8;
    extern int32_t D_80157004;
    extern int32_t D_80157008;
    extern int32_t D_80157020;
    extern int32_t gCheatInfo;
    extern int32_t titleModeWord;
    extern uint8_t *mData;
    extern int32_t mMpArenasUnlocked;
    extern int32_t mMpPositions;
    extern int32_t mTitleMpMode;
    int32_t w0, w1, w2;
    int32_t cheat;

    D_80157004 = 2;
    D_80157008 = 3;
    mTitleMpMode = 0;
    mMpPositions = 1;
    D_80157020 = 1;
    titleModeWord = 0;
    D_80156BE8 = 0;
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 9);
    w0 = TextAddWindow(-0x59, -0x1B, 0xB2, 0x63);
    TextSetWindowColor(w0, 0x6E, 0x82, 0xC8);
    TextSetWindowJustification(w0, 0);
    *(int32_t *)(mData + 0x8004) = w0;
    w1 = TextAddWindow(-0xA0, 0x12, 0x96, 0x64);
    TextSetWindowColor(w1, 0x6E, 0x82, 0xC8);
    TextSetWindowJustification(w1, -1);
    *(int32_t *)(mData + 0x8008) = w1;
    w2 = TextAddWindow(0xA, 0x12, 0x96, 0x64);
    TextSetWindowColor(w2, 0x6E, 0x82, 0xC8);
    TextSetWindowJustification(w2, 1);
    *(int32_t *)(mData + 0x800C) = w2;
    {
    uint8_t *name = D_8014C010;
    EGSFileOpen((int32_t)name, (int32_t)(mData + 0x1ACC0));
    EGSFileReadHogDirectory(*(int32_t *)(mData + 0x1ACC0), (int32_t)(mData + 0x1A4C0));
    OpenHogForStreaming((int32_t)name, (int32_t)(mData + 0x1A4C0));
    }
    func_801540C0(-1);
    {
    uint8_t *d = mData;
    cheat = gCheatInfo;
    D_801565E0 = 0x06958403;
    *(int32_t *)(d + 0x19CBC) = 0x1000;
    }
    if (cheat & 0x20) D_801565E0 = 0x0EFDC407;
    if (cheat & 0x40) D_801565E0 |= 0x01002B90;
    if (cheat & 0x80) D_801565E0 |= 0x21068;
    mMpArenasUnlocked = 0x4B15E;
    if (cheat & 0x100) mMpArenasUnlocked = 0x4B1DE;
    if (cheat & 0x200) mMpArenasUnlocked |= 1;
    if (cheat & 0x400) mMpArenasUnlocked |= 0x200;
    if (cheat & 0x800) mMpArenasUnlocked |= 0x80000;
    if (cheat & 0x1000) mMpArenasUnlocked |= 0x20;
    if (cheat & 0x2000) mMpArenasUnlocked |= 0x4000;
    if (cheat & 0x4000) mMpArenasUnlocked |= 0x10000;
    if (gCheatInfo & 0x8000) mMpArenasUnlocked |= 0x400;
    if (gCheatInfo & 0x10000) mMpArenasUnlocked |= 0x20000;
    if (gCheatInfo & 0x20000) mMpArenasUnlocked |= 0x800;
}

void iMpSpriteLoader(uint32_t index)
{
    typedef struct { uint32_t *loaded; char *format; char **names; uint32_t base; int32_t count; } SfMpLoad;
    typedef struct { uint8_t id; uint8_t unknown1[0x43]; } SfMpSelect;
    typedef struct { uint8_t r, g, b, cd; } SfTallyColor;
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    inline void BitArraySet(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        bitarray[word] |= mask;
    }
    extern SfMpLoad tallyLoadTable[2];
    extern SfTallyColor tallyTint;
    extern uint8_t *mData;
    extern int16_t POSITION[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t tallyArena;
    extern SfMpSelect tallyPlayer[2];
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureLoad(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureSetSpriteTransparency(uint8_t *sprite, int32_t on);
    char name[32];
    uint8_t *texture[12];
    SfTallyColor color;
    SfMpLoad *load;
    int32_t which;
    int32_t id;
    int32_t count;
    int32_t n;
    int32_t ok;
    int32_t x;
    int32_t y;
    uint8_t *sprite;

    for (which = 0; which != 2; which++) {
        uint32_t base, end;

        load = &tallyLoadTable[which];
        base = load->base;
        end = base + load->count;
        if (index >= base && index < end)
            break;
    }
    if (which != 2) {
        color = tallyTint;
        id = index - load->base;
        BitArraySet(load->loaded, id);
        switch (which) {
        case 0:
            sprite = mData + 0x1e4c4 + id * 44;
            count = 1;
            x = POSITION[0] - 0x35;
            y = POSITION[1] - 0x56;
            break;
        case 1:
            sprite = mData + 0x1e834 + id * 44;
            count = 2;
            x = POSITION[0] - 0xa0;
            y = POSITION[1] - 0x37;
            break;
        }
        texture[0] = mData + 0x1acc4;
        DrawSync(0);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        for (n = 0; n < count; n++) {
            EGSTextureCreateSprite(texture, sprite, x, y, 0, 0);
            sprite[0x14] = color.r;
            sprite[0x15] = color.g;
            sprite[0x16] = color.b;
            EGSTextureSetSpriteTransparency(sprite, 1);
            sprite += 0x4d0;
            x = POSITION[0] + 0x61;
        }
    } else {
        which = 0;
        id = 0;
        load = &tallyLoadTable[0];
    }
    n = gSystemTick[0] & 1;
    if (!BitArrayTest(mMpArenasLoaded, tallyArena)) {
        which = 0;
        id = tallyArena;
    } else if (!BitArrayTest(mMpPlayersLoaded, tallyPlayer[n].id)) {
        which = 1;
        id = tallyPlayer[n].id;
    } else if (!BitArrayTest(mMpPlayersLoaded, tallyPlayer[1 - n].id)) {
        which = 1;
        id = tallyPlayer[1 - n].id;
    } else if (++id >= load->count) {
        id = 0;
        if (++which == 2)
            which = 0;
    }
    load = &tallyLoadTable[which];
    for (;;) {
        while (id + load->base != index) {
            if (!BitArrayTest(load->loaded, id))
                break;
            if (++id >= load->count) {
                id = 0;
                if (++which == 2)
                    which = 0;
                load = &tallyLoadTable[which];
            }
        }
        if (BitArrayTest(load->loaded, id))
            ok = 0;
        else {
            sprintf(name, load->format, load->names[id]);
            ok = StreamHogBlock(name, (SfAddress)(mData + 0x1acc4), 0x3800, id + load->base, (SfAddress)iMpSpriteLoader);
        }
        if (ok == 0)
            return;
        BitArraySet(load->loaded, id);
    }
}

void iSetupMpMain(void)
{
    typedef struct TitleDataView {
        uint8_t unknown[0x8004];
        int32_t mp_window;
    } TitleDataView;
    extern char *mStrings[];
    extern char mMpScoreString[32], mMpTimeString[32];
    extern TitleDataView *mData;
    char buffer[32];
    int window;

    sprintf(buffer, mStrings[45], 100);
    sprintf(mMpScoreString, mStrings[41], buffer);
    sprintf(buffer, mStrings[46], 100);
    sprintf(mMpTimeString, mStrings[42], buffer);
    window = TextAddWindow(-89, -27, 178, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->mp_window = window;
}

void iSetupMpOptions(void)
{
    extern uint8_t *mData;
    extern uint8_t gMpGameInfo;
    extern SfAddress mStrings;
    extern uint8_t mMpSfxString[], mMpMusicString[], mMpVoiceString[];
    extern int32_t sprintf(char *destination, const char *format, ...);
    int32_t window = TextAddWindow(-89, -60, 178, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    (&gMpGameInfo)[141] = SysSoundGetMasterVolume(0);
    (&gMpGameInfo)[142] = SysSoundGetMasterVolume(1);
    (&gMpGameInfo)[143] = SysSoundGetMasterVolume(2);
    sprintf((char *)mMpSfxString, (char *)(uintptr_t)(&mStrings)[54], 100);
    sprintf((char *)mMpMusicString, (char *)(uintptr_t)(&mStrings)[55], 100);
    sprintf((char *)mMpVoiceString, (char *)(uintptr_t)(&mStrings)[56], 100);
}

void iSetupMpPlayer(int32_t index)
{
    extern uint8_t titleMpPlayerEntries[];
    extern void *titleMpPlayerSource;
    extern void titleMpPlayerCopy(void *destination, void *source, int32_t size);

    titleMpPlayerCopy(&titleMpPlayerEntries[index * 50], titleMpPlayerSource, 100);
}

void iInitializeMpPlayer(int32_t player)
{
    typedef struct { int32_t value; void *text; int32_t *rectangles; } SfTitleMpEntry;
    typedef struct { int32_t count; SfTitleMpEntry *entries; uint8_t unknown[24]; } SfTitleMpMode;
    typedef struct { uint8_t unknown_00[8]; uint32_t flags; uint8_t unknown_0c[56]; } SfMpGameInfo68;
    extern int32_t mTitleMpMode[7];
    extern SfTitleMpMode mMpModes[6];
    extern SfMpGameInfo68 gMpGameInfo[];
    extern uint8_t **mMpModelNames;
    extern uint8_t mMpPlayerHandicapString[][50];
    extern SfAddress mStrings;
    extern int32_t TextReplaceString(int32_t string, uint8_t *text);
    extern void iModifyMpBool(int32_t *entries, int32_t enabled);
    SfTitleMpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    SfMpGameInfo68 *info = &gMpGameInfo[player];
    int32_t *text;

    text = entries[0].rectangles;
    *text = TextReplaceString(*text, mMpModelNames[((uint8_t *)info)[8]]);
    sprintf((char *)mMpPlayerHandicapString[player], (char *)(uintptr_t)(&mStrings)[61], ((uint8_t *)info)[10]);
    text = entries[1].rectangles;
    *text = TextReplaceString(*text, mMpPlayerHandicapString[player]);
    iModifyMpBool(entries[2].rectangles + 1, (info->flags >> 9) & 1);
    iModifyMpBool(entries[3].rectangles + 1, (info->flags >> 10) & 1);
}
