#include "sf/recovered.h"

/* TITLE.OVL iInitializeMpMain (SYPHON.MAP), ported from the SF3 TITLE2 match;
 * SF2 relocations decoded from the retail TITLE.OVL bytes. */

void iInitializeMpMain(void)
{
    typedef struct { int32_t value; void *text; int32_t *rectangles; } SfTitleMpEntry;
    extern SfTitleMpEntry mMpMainEntries[];
    extern uint8_t gMpGameInfo[];
    extern uint32_t mMpArenasUnlocked;
    extern char **mMpArenaNames;
    extern char *mMpLockedString;
    extern char *mMpOffString;
    extern char *mStrings[];
    extern char mMpScoreString[32];
    extern char mMpTimeString[32];
    extern int32_t TextReplaceString(int32_t string, char *text);
    uint8_t *info = &gMpGameInfo[136];
    SfTitleMpEntry *entries = mMpMainEntries;
    int32_t arena = info[0];
    SfAddress bits = (SfAddress)(uintptr_t)&mMpArenasUnlocked;
    int32_t bit = arena;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    uint32_t word;
    char *name;
    int32_t *text;
    char buffer[32];

    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    word = ((const uint32_t *)(uintptr_t)bits)[word_index];
    if (word & mask) {
        name = mMpArenaNames[arena];
    } else {
        name = mMpLockedString;
    }
    text = entries[0].rectangles;
    *text = TextReplaceString(*text, name);
    if (info[1] != 0) {
        sprintf(buffer, mStrings[45], info[1]);
        sprintf(mMpScoreString, mStrings[41], buffer);
    } else {
        sprintf(mMpScoreString, mStrings[41], mMpOffString);
    }
    text = entries[1].rectangles;
    *text = TextReplaceString(*text, mMpScoreString);
    if (info[2] != 0) {
        sprintf(buffer, mStrings[46], info[2]);
        sprintf(mMpTimeString, mStrings[42], buffer);
    } else {
        sprintf(mMpTimeString, mStrings[42], mMpOffString);
    }
}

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
    uint8_t *line = iface + 3272;

    if (step < 0)
        return start;
    if (step == 0) {
        if (start) {
            TitleCallee_800621C4(13, D_8014BA70, D_80157388, D_801578F8, mData + 0x19CB4);
            TitleCallee_800623B8(D_80157E68, 20, 10, -124, 120, -42, 58, 5, 6);
            EGSDisplayBuildLineF(line, 0xB4645A, 0x440080, 0x440080);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
            line = iface + 3296;
            EGSDisplayBuildLineF(line, 0xB4645A, 0x370080, 0x440080);
            EGSDisplayAddPoly((uint8_t *)(uintptr_t)gTextCamera, line);
        } else {
            EGSDisplayDeletePoly(gTextCamera, line);
            line = iface + 3296;
            EGSDisplayDeletePoly(gTextCamera, line);
        }
    } else {
        *(uint32_t *)(iface + 3288) = ((128 - step * 139 / 12) & 0xFFFF) | 0x440000;
    }
    InterfaceAnimateBorder(step, 13, D_80157388, D_801578F8);
    InterfaceAnimateGrid(step, 20, 10, D_80157E68);
    return 1;
}

void iQuery(int32_t query, int32_t type, int32_t unused, void (*callback)(int32_t choice))
{
    extern int32_t mTitleMode;
    extern int32_t mNewMenu;
    extern uint8_t *mData;
    extern int32_t D_80156B18;
    extern int32_t D_80156B28;
    extern uint8_t *D_80156B2C;
    extern int32_t mQueryType;
    extern void (*mQueryCallback)(int32_t choice);
    extern uint32_t D_8014BD10[];
    extern uint8_t D_80158694[];
    extern void iTitlePushMode(int32_t mode);
    extern void iRemoveWindows(void);
    int32_t mode = mTitleMode;
    SfAddress bits = (SfAddress)(uintptr_t)D_8014BD10;
    int32_t bit = mode;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    int32_t window;

    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    if (!(((const uint32_t *)(uintptr_t)bits)[word_index] & mask))
        return;
    if (mode != 1) {
        iTitlePushMode(1);
    } else {
        if (query == D_80156B18)
            return;
        iRemoveWindows();
        mNewMenu = mode;
    }
    InterfaceSetMode(0, 9);
    window = TextAddWindow(-114, -38, 220, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mQueryCallback = callback;
    D_80156B18 = query;
    mQueryType = type;
    *(int32_t *)(mData + 0x8004) = window;
    switch ((uint32_t)type) {
    case 0:
        break;
    case 1:
        D_80156B28 = 0;
        D_80156B2C = D_80158694;
        break;
    case 4:
        D_80156B28 = 0;
        D_80156B2C = 0;
        break;
    case 2:
        D_80156B28 = 1;
        D_80156B2C = 0;
        break;
    }
}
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
