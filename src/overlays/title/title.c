#include "sf/recovered.h"

/* TITLE.OVL iInitializeMpMain (SYPHON.MAP), ported from the SF3 TITLE2 match;
 * SF2 relocations decoded from the retail TITLE.OVL bytes. */

/* iKillCursor: SYPHON.MAP name; it sits 0x32C after iSetSelection in both the prototype
 * (0x801513B4) and retail (TITLE.OVL +0x16B8). Clears selection rectangle `index`, retargets it
 * with iSetSelection and steps it once with iRunSelection (prototype 0x80151164, same delta).
 * Ported from the SF3 decomp's TITLE2 source. */
void iKillCursor(int32_t index)
{
    typedef struct SfTitleSelRect {
        int16_t c[4];
    } SfTitleSelRect;
    typedef struct SfTitleSelection {
        SfTitleSelRect current[2];
        SfTitleSelRect target[2];
        SfTitleSelRect step[2];
    } SfTitleSelection;
    extern SfTitleSelection mTitleSelection;
    extern void iSetSelection(int32_t index, int32_t x, int32_t y, int32_t w, int32_t h);
    extern void iRunSelection(int32_t index);

    int32_t *xy = (int32_t *)&mTitleSelection;
    int32_t *b = &xy[index * 2];
    int32_t *wh = xy + 1;
    int32_t *a = &wh[index * 2];

    *a = 0;
    *b = 0;
    iSetSelection(index, 0, 0, 0, 0);
    iRunSelection(index);
}

/* title_01718: Title query windows: removes the two title query windows, then for title modes 4/7, 8 and 13 creates the matching window set (colour, justification) from the rectangle table and adds the prompt strings. */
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
        w5 = TextAddWindow(D_8014BD20[2].x, D_8014BD20[2].y, D_8014BD20[2].w, D_8014BD20[2].h);
        TextSetWindowColor(w5, 0x6e, 0x82, 0xc8);
        TextSetWindowJustification(w5, 0);
        *(int32_t *)(mData + 0x9a90) = w5;
        TextAddString(w5, D_80158690, -1, 0);
        break;
    }
}

void iRemoveWindows(void)
{
    extern uint8_t *mData;
    int32_t index;

    for (index = 0; index < 7; index++) {
        int32_t value = ((int32_t *)(mData + 0x8004))[index];
        if (value != -1)
            TextRemoveWindowNow((uint32_t)value);
        if (index != 0)
            ((int32_t *)(mData + 0x8004))[index] = -1;
    }
}

/* Claude overlay matcher round co15: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_01AC0: Title mode switch: runs the current mode's exit callback from the 32-byte mode table, stores the new mode, then for the multiplayer mode (8) resets the multiplayer setup (clears flag 0x100 of both player records, zeroes both current items, positions 1, mode counters 2/3) and otherwise sets the new-menu flag and clears the current item; mode 0 also clears the selection state, before removing the windows. */
void title_01AC0(int32_t mode)
{
    struct TitleModeDef { void (*exit)(void); uint8_t pad[28]; };
    struct MpGame { uint8_t pad00[8]; uint32_t flags; uint8_t pad0c[0x38]; };
    struct Selection { int32_t a; int32_t b; };
    extern int32_t mTitleMode;
    extern struct TitleModeDef D_80156C10[];
    extern int32_t mNewMenu;
    extern int32_t D_80156BE4[];
    extern int32_t mMpPositions[];
    extern struct MpGame gMpGameInfo[];
    extern int32_t D_80157004;
    extern int32_t mTitleMpMode;
    extern int32_t D_80157008;
    extern struct Selection mTitleSelection[];
    extern int32_t D_801584D8, D_801584DC, D_801584E0, D_801584E4;
    extern int32_t D_801584F8, D_801584FC, D_80158500, D_80158504;
    extern void iRemoveWindows(void);
    auto inline void clearMp(struct MpGame *g);
    auto inline void clearMp(struct MpGame *g) { g->flags &= ~0x100; }
    auto inline void clear2(int32_t *a, int32_t *b);
    auto inline void clear2(int32_t *a, int32_t *b) { *b = 0; *a = 0; }
    int32_t i;
    int32_t j;

    if (D_80156C10[mTitleMode].exit)
        D_80156C10[mTitleMode].exit();
    mTitleMode = mode;
    if (mode != 8) {
        mNewMenu = 1;
        D_80156BE4[0] = 0;
    } else {
        D_80157004 = 2;
        mTitleMpMode = 0;
        D_80157008 = 3;
        for (i = 0; i < 2; i++) {
            clearMp(&gMpGameInfo[i]);
            D_80156BE4[i] = 0;
            mMpPositions[i] = 1;
        }
        mNewMenu = 7;
    }
    if (mode == 0) {
        D_801584E4 = 0;
        D_801584E0 = 0;
        D_801584DC = 0;
        D_801584D8 = 0;
        D_80158504 = 0;
        D_80158500 = 0;
        D_801584FC = 0;
        D_801584F8 = 0;
        for (j = 0; j < 6; j++) {
            clear2(&mTitleSelection[j].a, &mTitleSelection[j].b);
        }
    }
    iRemoveWindows();
}

/* TITLE.OVL routines recovered by agent ovl-a (round 2, several ported from the SF3 TITLE/TITLE2 matches); names from SYPHON.MAP unless marked AUTHORED. */
void iTitlePushMode(int32_t mode)
{
    typedef struct { int16_t item; int16_t mode; } SfTitleModeStackEntry;
    extern int32_t mTitleMode;
    extern int32_t mTitleModeStackDepth;
    extern int32_t mCurItem;
    extern SfTitleModeStackEntry mTitleModeStack[];
    extern void iTitleSetMode(int32_t mode);
    if (mTitleMode != 3) {
        mTitleModeStack[mTitleModeStackDepth].mode = mTitleMode;
        mTitleModeStack[mTitleModeStackDepth++].item = mCurItem;
    }
    iTitleSetMode(mode);
}

/* TITLE.OVL routines recovered by agent ovl-a; names from SYPHON.MAP unless marked AUTHORED. */
void iTitlePopMode(void)
{
    typedef struct { int16_t item; int16_t mode; } SfTitleModeStackEntry;
    extern int32_t mTitleMode;
    extern int32_t mTitleModeStackDepth;
    extern int32_t mCurItem;
    extern SfTitleModeStackEntry mTitleModeStack[];
    extern void iOperationFlush(void);
    extern void iTitleSetMode(int32_t mode);
    if (mTitleModeStackDepth >= 2) {
        if (mTitleMode != 1 && mTitleMode != 5 && mTitleMode != 7) {
            iOperationFlush();
        }
        mTitleModeStackDepth--;
        while (mTitleModeStack[mTitleModeStackDepth].mode == 5) {
            mTitleModeStackDepth--;
        }
        iTitleSetMode(mTitleModeStack[mTitleModeStackDepth].mode);
        mCurItem = mTitleModeStack[mTitleModeStackDepth].item;
    }
}

void iTitleInit(uint32_t *data)
{
    int32_t index;

    EGSMiscMemset(data, 0, 0x1F1D4);
    for (index = 0; index < 7; index++)
        *(int32_t *)((uint8_t *)data + 0x8004 + index * 4) = -1;
    *(int32_t *)((uint8_t *)data + 0x9A90) = -1;
    *(int32_t *)((uint8_t *)data + 0x9A94) = -1;
    *(int32_t *)((uint8_t *)data + 0x9A7C) = 6;
}

void iSetupTextPointers(int count, char **dest, char *text)
{
    while (count-- > 0) {
        *dest = text;
        switch (*text) {
        case 0:
            count = 0;
            break;
        case '*':
            *text = 0;
            text += 3;
            break;
        default:
            while (text[2] != '*')
                text++;
            *text = 0;
            text += 5;
            break;
        }
        dest++;
    }
}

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

void iTitleStop(void)
{
    extern void MemCardStop(void);
    extern uint8_t mCursorPoly[2][32];
    extern uint8_t *mData;
    extern void iRemoveWindows(void);

    MemCardStop();
    EGSDisplayDeletePoly(gTextCamera, mCursorPoly[0]);
    EGSDisplayDeletePoly(gTextCamera, mCursorPoly[1]);
    EGSFileClose((SfAddress *)(mData + 0x1ACC0));
    InterfaceForceOff(0, 1);
    iRemoveWindows();
    EGSDisplayPacketAreaFree();
    EGSDisplayTextOverMovies((uint8_t *)gTextCamera, 0);
}

void iSaveReallyComplete(void)
{
    extern int32_t mContinueToNextLevel;
    extern int32_t mStartLevel;
    extern int32_t mTitleMode;
    extern int32_t titleLevelStartState;
    extern uint8_t *mData;
    extern void iSetSelection(int, int, int, int, int);
    extern void iTitlePushMode(int);
    extern void iTitlePopMode(void);
    extern void iKillCursor(int);

    if (mContinueToNextLevel) {
        mStartLevel = sf2_level_index[0];
        iSetSelection(0, 0, 0, 0, 0);
        titleLevelStartState = 0;
        iTitlePushMode(11);
    } else {
        *(int32_t *)(mData + 0x9A7C) = 6;
        if (mTitleMode != 8)
            iTitlePopMode();
        iKillCursor(0);
        iKillCursor(1);
    }
}

void iOperationPush(int32_t operation)
{
    typedef struct TitleOperationState {
        uint8_t prefix[0x9A52];
        uint16_t end;
    } TitleOperationState;
    extern uint8_t *mData;
    TitleOperationState *state = (TitleOperationState *)mData;
    int16_t *current = (int16_t *)((uint8_t *)state + 0x9A50);

    ++state->end;
    if ((int16_t)state->end >= 10)
        state->end = 0;
    ((int32_t *)(current + 2))[(int16_t)state->end] = operation;
}
