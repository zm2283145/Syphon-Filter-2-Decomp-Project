#include "sf/recovered.h"

/* Claude overlay matcher round co2: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iChangeMain: Main menu item change: wraps the requested item (0..5), shows the instruction line for it (short help for the map, briefing and items that are unavailable: no second briefing page or no weapons), calls the previous item's link leave callback, un-highlights the old entry and its four polygons, switches mCurItem, drops the item windows, then highlights the new entry and its polygons and moves the target rectangle. */
void iChangeMain(int32_t item)
{
    struct MenuItem { int32_t unk0; int32_t unk4; int32_t *text; };
    struct MenuMode { int32_t unk0; int32_t unk4; void (*select)(void); int32_t unkC; int32_t unk10; void (*leave)(int32_t mode); void (*change)(int32_t item); int32_t unk1C; };
    struct Poly { int32_t unk0; int32_t unk4; int32_t unk8; uint32_t rgbc; int32_t unk10; int32_t unk14; };
    extern int32_t mCurItem;
    extern uint8_t D_8014AEEC[];
    extern struct MenuMode mMenuModes[];
    extern struct MenuItem mMainMenuEntries[];
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC3C;
    extern uint32_t mMenuChangeTime;
    extern uint8_t *gBriefings;
    extern uint8_t **gPlayerInfo;

    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern void TextSetWindowJustification(uint32_t index, int32_t justification);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h);
    struct Poly *poly;
    int32_t i;
    uint32_t color;

    if (item < 0)
        item = 5;
    else if ((uint32_t)item > 5)
        item = 0;
    if (item == 2 || item == 3 || item == 0 || (item == 4 && *(int32_t *)(gBriefings + 0xc) < 2)
        || (item == 1 && !WeaponNumAvailable((uint8_t *)gPlayerInfo)))
        iDrawInstructions(6, 10);
    else if (item == 4)
        iDrawInstructions(1, 6);
    else
        iDrawInstructions(0, 6);
    if (item != mCurItem) {
        if (mMenuModes[D_8014AEEC[mCurItem]].leave)
            mMenuModes[D_8014AEEC[mCurItem]].leave(D_8014AEEC[item]);
        TextSetStringIntensity(mMainMenuEntries[mCurItem].text[0], 0x6e, 0x82, 0xc8);
        color = 0x40c8826e;
    poly = (struct Poly *)(MenuGlobal_80114920 + 0x5cf8) + mCurItem * 4;
        for (i = 3; i >= 0; i--)
            poly[i].rgbc = color;
        mCurItem = item;
        TextRemoveWindow(MenuGlobal_8014AC30);
        TextRemoveWindow(MenuGlobal_8014AC3C);
        mMenuChangeTime = gSystemTick[0] + 10;
    }
    if (mCurItem == 0)
        TextSetWindowJustification(MenuGlobal_8014AC30, 0);
    else
        TextSetWindowJustification(MenuGlobal_8014AC30, -1);
    TextSetStringIntensity(mMainMenuEntries[mCurItem].text[0], 0xb4, 0xb4, 0xf0);
    color = 0x40f0b4b4;
    poly = (struct Poly *)(MenuGlobal_80114920 + 0x5cf8) + mCurItem * 4;
    for (i = 3; i >= 0; i--)
        poly[i].rgbc = color;
    SysPlaySong(5, 2, 0, 0);
    iSetTargetRect(0x41, (mCurItem << 4) | 10, 0x5a, 0xb);
}

/* iSetupParameters: Builds the generic menu entry list for the mission parameters page: a header entry, one entry per active incomplete objective, a second header plus one entry per completed objective, and a fallback entry when there are no objectives; stores the entry count. */
void iSetupParameters(void)
{
    struct Entry { int32_t type; void *text; void *data; };
    extern struct Entry mGenericMenuEntries[];
    extern uint8_t MenuSource_8014B128[];
    extern uint8_t *gObjectives;
    extern char *D_8014B61C;
    extern char *D_8014B620;
    extern char *D_8014B4E8;
    extern int32_t D_8014B01C;
    struct Entry *e = mGenericMenuEntries;
    uint8_t *src = MenuSource_8014B128;
    int32_t i;
    int32_t n;

    e->type = 0;
    e->text = &D_8014B61C;
    e->data = src;
    src += 4;
    e++;
    for (i = 0; i < *(int32_t *)(gObjectives + 0x18); i++) {
        if (gObjectives && (*(uint32_t *)(gObjectives + 0x20) & (1 << i)) && !(*(uint32_t *)(gObjectives + 0x1c) & (1 << i))) {
            e->type = 1;
            e->text = (char **)(gObjectives + 0xe0) + i;
            e->data = src;
            src += 8;
            e++;
        }
    }
    n = 0;
    for (i = 0; i < *(int32_t *)(gObjectives + 0x18); i++) {
        if (gObjectives && (*(uint32_t *)(gObjectives + 0x20) & (1 << i)) && (*(uint32_t *)(gObjectives + 0x1c) & (1 << i))) {
            if (n == 0) {
                e->type = 0;
                e->text = &D_8014B620;
                e->data = src;
                src += 4;
                e++;
            }
            e->type = 1;
            e->text = (char **)(gObjectives + 0xe0) + i;
            e->data = src;
            src += 8;
            e++;
            n++;
        }
    }
    if (e == &mGenericMenuEntries[1]) {
        e->type = 1;
        e->text = &D_8014B4E8;
        e->data = src;
        e++;
    }
    D_8014B01C = e - mGenericMenuEntries;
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
