#include "sf/recovered.h"

/* Bulk sweep round 14: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* menu_07BE0: MENU overlay initialisation: allocates the menu packet area, opens the per-level menu HOG and streams its text block, initialises the text sprites and four text windows (colours, justification, mini font), builds the 6x4 frame line primitives, saves the background image, sets up the plasma effect and its poly, and adds that poly to the text camera. */
void menu_07BE0(void) {
    typedef struct {
        uint32_t type : 8;
        uint32_t flag : 1;
        uint32_t mode : 7;
        uint32_t width : 8;
        uint32_t height : 8;
        uint8_t b4;
        uint8_t b5;
        uint8_t b6;
        uint8_t b7;
        int32_t speed;
    } Plasma;
    extern uint8_t *MenuGlobal_80114920[];
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC34;
    extern int32_t MenuGlobal_8014AC38;
    extern int32_t MenuGlobal_8014AC3C;
    extern int16_t gSysInfo[];
    extern char *gLevelNames[];
    extern char D_8014255C[];
    extern char D_8014256C[];
    extern uint8_t D_80142188[];
    extern uint8_t movieCdErrorText[];
    extern void iMenuTextFinallyHere(void);
    extern uint8_t *EGSDisplayPacketAreaMalloc(int32_t size);
    extern void TextActivateAllWindows(int32_t on);
    extern void StoreImage(void *rect, void *dst);
    extern void PlasmaInitPalette(int32_t n, void *pal);
    extern void PlasmaInit(uint8_t *plasma, int32_t width, int32_t height, int32_t type);
    extern void func_800C2350(uint8_t *plasma, uint8_t *poly, int32_t a, int32_t b);
    typedef struct { uint8_t b[0x18]; } LineF;
    uint8_t *base;
    LineF *lines;
    struct Poly { uint8_t p0[4]; int16_t h4; int16_t h6; uint8_t p8[4]; uint8_t c0; uint8_t c1; uint8_t c2; uint8_t code; } *poly;
    Plasma *plasma;
    uint32_t i;
    int32_t j;
    int32_t ya;
    int32_t yb;
    char name[32];

    base = EGSDisplayPacketAreaMalloc(0x1E164);
    MenuGlobal_80114920[0] = base;
    sprintf(name, D_8014255C, gLevelNames[gSysInfo[0]]);
    *(uint32_t *)(base + 0x5F98) = LevelGetMenuHogHeader();
    OpenHogForStreaming(name, *(SfHogSectorHeaderView **)(base + 0x5F98));
    StreamHogBlock(D_8014256C, (SfAddress)(base + 0x5F9C), 0x17000, -1, (SfAddress)iMenuTextFinallyHere);
    *(int32_t *)(base + 0x1D534) = 0;
    TextSpriteInitialize(base + 0x3288, 0x2E);
    TextSpriteInitialize(base + 0x3568, 0x15E);
    TextSpriteInitialize(base + 0x4B48, 0x19);
    TextActivateAllWindows(0);
    MenuGlobal_8014AC30 = TextAddWindow(-0x8C, -0x5B, 0xA5, 0xA8);
    MenuGlobal_8014AC34 = TextAddWindow(0x41, 0xC, 0x5A, 0x64);
    MenuGlobal_8014AC3C = TextAddWindow(0x2C, -0x50, 0x6D, 0x46);
    MenuGlobal_8014AC38 = TextAddWindow(-0x8C, 0x50, 0xA5, 0xA);
    TextSetWindowColor(MenuGlobal_8014AC30, 0x6E, 0x82, 0xC8);
    TextSetWindowColor(MenuGlobal_8014AC3C, 0x6E, 0x82, 0xC8);
    TextSetWindowColor(MenuGlobal_8014AC34, 0x6E, 0x82, 0xC8);
    TextSetWindowJustification(MenuGlobal_8014AC34, 0);
    TextSetWindowMini(MenuGlobal_8014AC3C, 1);
    TextSetWindowJustification(MenuGlobal_8014AC38, 0);
    lines = (LineF *)(base + 0x5CF8);
    i = 0;
    ya = 0xA;
    yb = 0x15;
    for (; i < 6; i++) {
        for (j = 0; j < 4; j++) {
            int32_t xy0 = ((j & 2) ? 0x9B : 0x41) | ((j & 2) ? yb << 16 : ya << 16);
            int32_t xy1 = ((j & 1) ? 0x9B : 0x41) | (!(j & 1) ? yb << 16 : ya << 16);
            EGSDisplayBuildLineF(lines[j + i * 4].b, 0xC8826E, xy0, xy1);
        }
        ya += 0x10;
        yb += 0x10;
    }
    DrawSync(0);
    StoreImage(D_80142188, base + 0x1D558);
    plasma = (Plasma *)(base + 0x1D958);
    PlasmaInitPalette(4, movieCdErrorText);
    PlasmaInit((uint8_t *)plasma, 0x10, 0x40, 0x1A);
    poly = (struct Poly *)(base + 0x5F38);
    ((Plasma *)(base + 0x1D958))->b4 = 8;
    ((Plasma *)(base + 0x1D958))->b6 = 4;
    ((Plasma *)(base + 0x1D958))->b5 = 0x20;
    ((Plasma *)(base + 0x1D958))->b7 = 0x20;
    plasma->mode |= 2;
    ((Plasma *)(base + 0x1D958))->speed = 0xFEB;
    func_800C2350((uint8_t *)plasma, (uint8_t *)poly, 1, 1);
    *(uint32_t *)&poly->c0 = 0x2C604040;
    poly->h6 = 1;
    poly->code |= 2;
    poly->h4 = 2;
    EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)poly);
}

/* menu_0805C: MENU overlay shutdown: forces the interface off, plays the exit cue, removes the pending query string, runs the current mode's leave handler (or the highlighted item's when on the top menu) once the change delay has elapsed, deletes every menu poly from the text camera, removes the four text windows, frees the packet area, pops the system state, restores the saved background, restreams any VRAM pages the menu evicted, and returns the interface to mode 1. */
void menu_0805C(void) {
    extern uint8_t *MenuGlobal_80114920[];
    extern int32_t MenuGlobal_8014B1B4[];
    extern char D_801423FC[];
    extern uint32_t mMenuChangeTime;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern uint8_t D_8014AEEC[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[16];
        void (*leave)(int32_t mode);
        void (*enter)(int32_t mode);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC34;
    extern int32_t MenuGlobal_8014AC38;
    extern int32_t MenuGlobal_8014AC3C;
    extern int32_t MenuGlobal_8014AEE4;
    extern int32_t D_8014AC48;
    extern int16_t D_8011F1E0;
    extern uint8_t D_80136B4C[];
    extern uint16_t MenuGlobal_80120906;
    extern uint8_t D_80142188[];
    extern void MenuCallee_801434C8(void);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void TextActivateAllWindows(int32_t on);
    extern void SysStatePop(void);
    extern void LoadImage(void *rect, void *src);
    extern void StreamVramPage(int32_t page, int32_t bank);
    uint8_t *base;
    uint8_t *p;
    uint8_t *cam;
    int32_t i;
    int32_t mode;
    struct SF2MenuMode32 *modes;

    base = MenuGlobal_80114920[0];
    InterfaceForceOff(0, 1);
    SysPlaySong(5, 2, 0, 0);
    if (MenuGlobal_8014B1B4[0] != -1) {
        TextRemoveString(TextReplaceString(MenuGlobal_8014B1B4[0], D_801423FC));
        MenuGlobal_8014B1B4[0] = -1;
    }
    if (gSystemTick[0] >= mMenuChangeTime) {
        mode = mMenuMode;
        if (mode == 5) {
            MenuCallee_801434C8();
            mode = mMenuMode;
        }
        modes = mMenuModes;
        if (modes[mode].leave != 0)
            modes[mode].leave(0xE);
        else if (mode == 0 && modes[D_8014AEEC[mCurItem]].leave != 0)
            modes[D_8014AEEC[mCurItem]].leave(0xE);
    }
    cam = (uint8_t *)gTextCamera;
    MenuGlobal_80114920[0] = 0;
    for (p = base + 0x4CD8; p < base + 0x5278; p += 0x30)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + 0x5278; p < base + 0x5818; p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + 0x5818; p < base + 0x5B48; p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + 0x5B48; p < base + 0x5CF8; p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + 0x5CF8; p < base + 0x5F38; p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    EGSDisplayDeletePoly(cam, base + 0x5F38);
    for (p = base + 0x1D538; p < base + 0x1D558; p += 0x20)
        EGSDisplayDeletePoly(cam, p);
    TextRemoveWindowNow(MenuGlobal_8014AC30);
    TextRemoveWindowNow(MenuGlobal_8014AC34);
    TextRemoveWindowNow(MenuGlobal_8014AC38);
    TextRemoveWindowNow(MenuGlobal_8014AC3C);
    MenuGlobal_8014AEE4 = -1;
    mMenuChangeTime = -1;
    TextActivateAllWindows(1);
    EGSDisplayPacketAreaFree();
    SysStatePop();
    DrawSync(0);
    LoadImage(D_80142188, base + 0x1D558);
    if (D_8014AC48 & 0x80) {
        for (i = 0; i < 3; i++) {
            if (D_80136B4C[i])
                StreamVramPage(i, 0);
            else if (D_80136B4C[i + 6])
                StreamVramPage(i + 6, 0);
            else if (D_8011F1E0 >= 2) {
                if (D_80136B4C[i + 0x20])
                    StreamVramPage(i, 1);
                else if (D_80136B4C[i + 0x26])
                    StreamVramPage(i + 6, 1);
            }
        }
    }
    if (D_8014AC48 & 0x40) {
        StreamVramPage(0xE, 0);
        StreamVramPage(0xF, 0);
        StreamVramPage(0x1E, 0);
    }
    MenuGlobal_80120906 = (MenuGlobal_80120906 | 1) & ~0x80;
    InterfaceSetMode(0, 1);
}

/* menu_08980: MENU overlay per-frame update (called from MAIN at 0x80029AB4): restarts the menu while the start delay is pending, initialises the menu when no packet area is allocated, fires the mode-change transition on the change tick or runs the current mode's update handler afterwards, then (once started) services pending queries, animates and eases the plasma background, and updates the menu, text and interface. */
void menu_08980(void) {
    extern uint8_t *MenuGlobal_80114920;
    extern uint32_t MenuGlobal_8014AEE4;
    extern uint32_t mMenuChangeTime;
    extern int32_t mMenuMode;
    extern int32_t gPacketAreaMallocSize;
    extern int32_t D_8014B1C8;
    extern int32_t D_8014B1CC;
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[16];
        void (*leave)(int32_t mode);
        void (*enter)(int32_t mode);
        void (*update)(void);
    } mMenuModes[];
    extern void iMenuStart(void);
    extern void func_80149D30(void);
    extern void func_8014A67C(int32_t a);
    extern void func_80148D98(void);
    extern void func_800C26D4(uint8_t *plasma);
    extern void func_801490C8(void);
    extern void TextUpdate(void);
    extern void InterfaceUpdate(void);
    extern uint32_t gSystemTickNow __asm__("gSystemTick");
    uint8_t *plasma;

    if (gSystemTickNow < MenuGlobal_8014AEE4)
        iMenuStart();
    if (gPacketAreaMallocSize == 0) {
        InterfaceSetMode(0, 7);
        func_80149D30();
    }
    if (gSystemTickNow == mMenuChangeTime)
        func_8014A67C(-1);
    else if (gSystemTickNow > mMenuChangeTime && mMenuModes[mMenuMode].update != 0)
        mMenuModes[mMenuMode].update();
    if (gSystemTickNow >= MenuGlobal_8014AEE4) {
        plasma = MenuGlobal_80114920 + 0x1D958;
        if (D_8014B1C8 != 0 || D_8014B1CC != 0)
            func_80148D98();
        func_800C26D4(plasma);
        if (*plasma != 0x1A)
            *plasma = (*plasma + 0x1A) >> 1;
        func_801490C8();
        TextUpdate();
        InterfaceUpdate();
    }
}

/* menu_0852C: MENU overlay mode text builder: clears the menu string-ticket pool, picks the current mode (or the mode mapped from the current item), runs its init hook when restarting, skips used font slots for mode 10, then for each entry from the start index builds one to three strings by entry type (plain, dashed, on/off or slider pairs via iCreateMultiString, fixed labels), adds them to the menu text window, records their tickets and advances the font cursor; it truncates the mode on a full window and finally runs the mode's done and enter hooks. */
void menu_0852C(int32_t start)
{
    struct SF2Font16 { uint32_t word[4]; };
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern uint8_t D_8014AEEC[];
    extern int32_t MenuSource_8014B128[];
    extern char *D_8014B4D8[4];
    extern char *D_8014B578[2];
    extern char D_80142580[];
    extern char *D_8014B5C4;
    extern char *D_8014B580;
    extern char *D_8014B5A8[3];
    extern struct SF2MenuEntry12 {
        int32_t type;
        char **text;
        int32_t *strings;
    } mGenericMenuEntries[];
    extern struct SF2MenuMode32 {
        int32_t count;
        struct SF2MenuEntry12 *entries;
        uint8_t unknown_08[4];
        void (*init)(void);
        void (*done)(void);
        void (*leave)(int32_t mode);
        void (*enter)(int32_t item);
        void (*update)(void);
    } mMenuModes[];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern int32_t TextAddStringMulti(int32_t window, int32_t count, char **texts, int32_t flags, struct SF2Font16 *font, int32_t *tickets);
    extern void TextStringMakeNoise(int32_t ticket, int32_t noise);
    extern int32_t TextStringLength(int32_t ticket, int32_t all);
    char buffer[24];
    char *strs[6];
    struct SF2Font16 *font = (struct SF2Font16 *)(MenuGlobal_80114920 + 0x3568);
    int32_t mode = mMenuMode;
    struct SF2MenuMode32 *m;
    struct SF2MenuEntry12 *entry;
    int32_t *cursor;
    int32_t window;
    int32_t i;
    int32_t n;
    if (MenuGlobal_8014AC30 == -1)
        return;
    for (i = 34; i >= 0; i--)
        MenuSource_8014B128[i] = -1;
    {
        int32_t index;
        if (mode == 0)
            index = D_8014AEEC[mCurItem];
        else
            index = mode;
        m = &mMenuModes[index];
    }
    if (start < 0) {
        if (m->init != 0)
            m->init();
        start = 0;
    }
    window = MenuGlobal_8014AC30;
    if (mode == 10 || (mode == 0 && D_8014AEEC[mCurItem] == 10)) {
        while ((font++)->word[0] != 0)
            ;
        font--;
    }
    entry = &m->entries[start];
    if (entry != 0) {
        cursor = MenuSource_8014B128;
        for (i = start; i < m->count; i++, entry++) {
            if (m->entries == mGenericMenuEntries && entry >= m->entries + 16)
                break;
            strs[0] = *entry->text;
            n = 0;
            switch (entry->type) {
            case 0:
                if (entry->text != 0)
                    n = 1;
                break;
            case 1:
                strs[0] = D_80142580;
                n = 2;
                strs[1] = *entry->text;
                break;
            case 2:
                if (entry->text != 0) {
                    n = 3;
                    iCreateMultiString(2, buffer, &strs[1], D_8014B4D8[3], D_8014B4D8[2]);
                } else {
                    n = 2;
                    iCreateMultiString(2, buffer, &strs[0], D_8014B4D8[3], D_8014B4D8[2]);
                }
                break;
            case 3:
                if (entry->text != 0) {
                    n = 3;
                    iCreateMultiString(2, buffer, &strs[1], D_8014B4D8[1], D_8014B4D8[0]);
                } else {
                    n = 2;
                    iCreateMultiString(2, buffer, &strs[0], D_8014B4D8[1], D_8014B4D8[0]);
                }
                break;
            case 4:
                iCreateMultiString(2, buffer, &strs[1], D_8014B578[1], D_8014B578[0]);
                n = 3;
                break;
            case 5:
                n = 2;
                strs[1] = D_8014B5C4;
                break;
            case 6:
                n = 2;
                strs[1] = D_8014B580;
                break;
            case 7:
                n = 3;
                strs[0] = D_8014B5A8[0];
                strs[1] = D_8014B5A8[1];
                strs[2] = D_8014B5A8[2];
                break;
            }
            if (n != 0) {
                entry->strings = cursor;
                cursor += n;
                if (n == 1)
                    *entry->strings = TextAddString(window, strs[0], -1, font);
                else
                    TextAddStringMulti(window, n, strs, -1, font, entry->strings);
                if (*entry->strings == -1) {
                    m->count = i;
                    return;
                }
                TextStringMakeNoise(*entry->strings, 1);
                font += TextStringLength(*entry->strings, 1);
            } else {
                entry->strings = 0;
            }
        }
    }
    if (m->done != 0)
        m->done();
    if (mode != 0 && m->enter != 0)
        m->enter(mCurItem);
}

/* iExecuteMain: MENU main-menu select handler: switches on the current item; pushes menu 7 when D_8014AE04 points at D_8014B624, pushes the item's mapped menu when weapons are available (item 1) or more than one briefing exists (item 4) or unconditionally (item 5), and otherwise plays the refusal sound. */
void iExecuteMain(void)
{
    extern int32_t mCurItem;
    extern uint8_t D_8014AEEC[];
    extern int32_t *D_8014AE04;
    extern int32_t D_8014B624[];
    extern uint8_t *gPlayerInfo;
    extern int32_t *gBriefings;
    extern void iMenuPushMenu(int32_t mode);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    switch (mCurItem) {
    case 0:
        if (D_8014AE04 == D_8014B624) {
            iMenuPushMenu(7);
            break;
        }
        goto fail;
    case 1:
        if ((int32_t)WeaponNumAvailable(gPlayerInfo) <= 0)
            goto fail;
        goto push;
    case 4:
        if (gBriefings[3] < 2)
            goto fail;
    case 5:
    push:
        iMenuPushMenu(D_8014AEEC[mCurItem]);
        break;
    case 2:
    case 3:
    fail:
        SysPlaySong(5, 0, 0, 0);
        break;
    case 6:
        break;
    }
}

/* menu_01C34: MENU cheat-menu select handler: switches on iWhichCheat for the current item; kinds 0 and 1 set the current item to 21 or 22, push menu 13 and clear the target rectangle; kinds 3 and 4 show query 0x75 on hard difficulty, otherwise kind 3 records 21 and pushes menu 2 and kind 4 runs the MENU routine at 0x80143D44. */
void menu_01C34(void)
{
    extern int32_t mCurItem;
    extern int32_t D_8014AF3C;
    extern uint8_t gDifficultyHard;
    extern int32_t iWhichCheat(int32_t item);
    extern void iMenuPushMenu(int32_t mode);
    extern void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h);
    extern void MenuFunction_01634(int32_t text, int32_t a, int32_t b, void (*callback)(void));
    extern void MenuFunction_01BF4(void);
    int32_t item;
    switch (iWhichCheat(mCurItem)) {
    case 0:
        item = 0x15;
        goto select;
    case 1:
        item = 0x16;
    select:
        mCurItem = item;
        iMenuPushMenu(13);
        iSetTargetRect(0, 0, 0, 0);
        break;
    case 2:
        break;
    case 3:
        if (gDifficultyHard) {
            MenuFunction_01634(0x75, 0, 0, 0);
            break;
        }
        D_8014AF3C = 0x15;
        iMenuPushMenu(2);
        break;
    case 4:
        if (!gDifficultyHard) {
            MenuFunction_01BF4();
            break;
        }
        MenuFunction_01634(0x75, 0, 0, 0);
        break;
    }
}

/* iExecuteOption: MENU options select handler: switches on the current item; items 0, 1 and 3 open confirmation queries 0x4C, 0x4D and 0x4A with their MENU callbacks, item 2 records the highest saved level plus one and pushes menu 2, and items 9 and 8 push menus 1 and 4. */
void iExecuteOption(void)
{
    extern int32_t mCurItem;
    extern int32_t D_8014AF3C;
    extern void MenuFunction_01418(void);
    extern void MenuFunction_01494(void);
    extern void MenuFunction_014D4(void);
    extern void MenuFunction_01634(int32_t text, int32_t a, int32_t b, void (*callback)(void));
    extern int32_t SaveGetHighestLevel(void);
    extern void iMenuPushMenu(int32_t mode);
    switch (mCurItem) {
    case 0:
        MenuFunction_01634(0x4c, 2, 0, MenuFunction_014D4);
        break;
    case 1:
        MenuFunction_01634(0x4d, 2, 0, MenuFunction_01494);
        break;
    case 3:
        MenuFunction_01634(0x4a, 2, 0, MenuFunction_01418);
        break;
    case 2:
        D_8014AF3C = SaveGetHighestLevel() + 1;
        iMenuPushMenu(2);
        break;
    case 9:
        iMenuPushMenu(1);
        break;
    case 8:
        iMenuPushMenu(4);
        break;
    }
}

/* iMenuQueryDirect: Opens a menu query: records the query type, switches to (or pushes) menu mode 5, stores the callback, query text and initial item, then by type draws the instruction line and sets the query answer state. */
void iMenuQueryDirect(int32_t text, int32_t type, int32_t item, void (*callback)(void))
{
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern int32_t MenuGlobal_8014AEDC;
    extern void (*MenuGlobal_8014AEE0)(void);
    extern int32_t D_8014AEC0;
    extern int32_t D_8014AED0;
    extern int32_t D_8014AED4;
    extern int32_t D_8014AF9C;
    extern void iMenuSetMenu(int32_t mode);
    extern void iMenuPushMenu(int32_t mode);
    extern void iDrawInstructions(int32_t first, int32_t second);
    int32_t *state = &D_8014AF9C;
    MenuGlobal_8014AEDC = type;
    if (mMenuMode == 5)
        iMenuSetMenu(5);
    else
        iMenuPushMenu(5);
    MenuGlobal_8014AEE0 = callback;
    D_8014AEC0 = text;
    mCurItem = item;
    switch ((uint32_t)type) {
    case 0:
        iDrawInstructions(8, 10);
    case 1:
        *state = 1;
        D_8014AED0 = 0;
        D_8014AED4 = 0;
        break;
    case 2:
        iDrawInstructions(0, 4);
        *state = 2;
        D_8014AED0 = 2;
        D_8014AED4 = 0;
        break;
    }
}

/* iLeaveCentering: Leaves the screen-centering menu: deletes the centering poly from the text camera, resets the six centering strings' intensities (the last one highlighted), shifts POSITION by the change between the old and new screen offset, stores the new offset and clears bit 0 of MenuGlobal_80120906. */
void iLeaveCentering(void)
{
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t D_8014B1D8[];
    extern uint16_t gScreenOffset[];
    extern uint16_t POSITION[];
    extern uint16_t mCurItem[];
    extern uint16_t MenuGlobal_80120906;
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    uint32_t i;
    EGSDisplayDeletePoly(gTextCamera, MenuGlobal_80114920 + 0x1D538);
    for (i = 0; i < 6; i++) {
        if (i == 5)
            TextSetStringIntensity(D_8014B1D8[i], 180, 180, 240);
        else
            TextSetStringIntensity(D_8014B1D8[i], 110, 130, 200);
    }
    POSITION[0] -= gScreenOffset[0] - mCurItem[0];
    POSITION[1] -= gScreenOffset[1] - mCurItem[1];
    gScreenOffset[0] = mCurItem[0];
    gScreenOffset[1] = mCurItem[1];
    MenuGlobal_80120906 &= 0xfffe;
}

/* iChangeWeapon: Weapon-select change handler: hides the current item's sprite if shown, runs the generic change step and redraws instructions; unless the direction is 0x7F, re-adds the sprite for the newly selected weapon and either builds/updates the persistent rounds string (weapons whose gWeaponInfo byte +0xD is set) or clears and removes it. */
void iChangeWeapon(int32_t direction)
{
    extern uint8_t *MenuGlobal_80114920[];
    extern int32_t mCurItem;
    extern uint32_t gPlayerInfo;
    extern uint8_t gWeaponInfo[][36];
    extern int32_t MenuGlobal_8014B1B4[];
    extern char *D_8014B644;
    extern char D_801423FC[];
    extern void iChangeGeneric(int32_t direction);
    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern int32_t MenuFunction_01F44(int32_t item);
    extern void WeaponMakeRoundsString(uint32_t player, int32_t weapon, char *text);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern int32_t TextAddPersistentString(char *text, void *font, int32_t x, int32_t y);
    extern void TextRemoveString(int32_t string);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    uint8_t **base = MenuGlobal_80114920;
    uint8_t *sprites = *base + 0x1cff4;
    uint32_t player = gPlayerInfo;
    int32_t weapon;
    void *font;
    char text[24];

    if (*(int32_t *)(sprites + mCurItem * 44 + 0x28) != 0)
        EGSDisplayDeleteSprite((uint8_t *)gTextCamera, sprites + mCurItem * 44);
    iChangeGeneric(direction);
    iDrawInstructions(0, 4);
    if (direction == 0x7f)
        return;
    weapon = MenuFunction_01F44(mCurItem);
    EGSDisplayAddSprite((uint8_t *)gTextCamera, sprites + mCurItem * 44);
    if (gWeaponInfo[weapon][0xd] != 0) {
        int32_t *handle;
        font = *base + 0x4a58;
        strcpy(text, D_8014B644);
        WeaponMakeRoundsString(player, weapon, text + 6);
        handle = MenuGlobal_8014B1B4;
        if (*handle != -1) {
            *handle = TextReplaceString(*handle, text);
        } else {
            *handle = TextAddPersistentString(text, font, 0x31, -0x54);
            TextSetStringIntensity(*handle, 110, 130, 200);
        }
    } else {
        int32_t *handle = MenuGlobal_8014B1B4;
        if (*handle != -1) {
            int32_t string = *handle;
            *handle = -1;
            TextRemoveString(TextReplaceString(string, D_801423FC));
        }
    }
}

/* iInitializeController: Initializes the controller options page: copies the nine gJoyMap entries into the menu's button map, refreshes the configuration-name string, sets the vibration, player-flag and D_8012A90D on/off items, and replaces the text for each mapped button item with its gButtonStrings label. One local register-variable hint (documented in source, no instructions emitted) reproduces retail's s0/s1 assignment in the second loop. */
void iInitializeController(void)
{
    struct MenuText { int32_t unk0; int32_t string; };
    struct MenuItem { int32_t unk0; int32_t unk4; struct MenuText *text; };
    extern int32_t gJoyMap[];
    extern uint8_t D_8014B0E0[];
    extern struct MenuItem D_8014AE0C[];
    extern char *D_8014B638[];
    extern char *gButtonStrings[];
    extern uint8_t D_8012A90D;
    extern uint8_t **gPlayerInfo;
    extern int32_t MenuFunction_03FB0(void);
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern int32_t ControllerVibrateResult(uint32_t a, uint32_t b, uint32_t c, uint32_t d) __asm__("EGSDeviceControllerVibrate");
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    int32_t i;
    int32_t string;
    char **buttons;
    struct MenuItem *item;

    for (i = 0; i < 9; i++)
        D_8014B0E0[i] = gJoyMap[i];
    string = MenuFunction_03FB0();
    item = D_8014AE0C;
    D_8014AE0C[3].text->string = TextReplaceString(D_8014AE0C[3].text->string, D_8014B638[string]);
    iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 0);
    item++;
    iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xdc) + 0x18) & 1, 0);
    iMenuSetOnOffItem(item + 1, D_8012A90D, 0);
    for (i = 0, buttons = gButtonStrings; i < 9; i++) {
        int32_t map = D_8014B0E0[i];
        /* Register hint: retail keeps the replaced string handle in s0 and the item offset in s1. */
        register int32_t handle __asm__("$16");
        if (map >= 0) {
            handle = TextReplaceString(D_8014AE0C[map + 5].text->string, *buttons);
            TextSetStringJustification(handle, 0);
            D_8014AE0C[map + 5].text->string = handle;
        }
        buttons++;
    }
}

/* menu_06204: Enters screen centering: switches interface mode, clears instructions, dims the six centering strings, adds a persistent prompt string and builds a Poly4F backdrop 5x4 pixels around its rectangle, marks the poly semi-transparent and adds it to the text camera, then saves the string handle and the current screen offset and sets bit 0 of MenuGlobal_80120906. Counterpart of iLeaveCentering. */
void menu_06204(void)
{
    extern uint8_t *MenuGlobal_80114920[];
    extern int32_t D_8014B1D8[];
    extern char *D_8014B634;
    extern int32_t MenuGlobal_8014B1B4;
    extern uint16_t gScreenOffset[];
    extern uint16_t mCurItem[];
    extern uint16_t MenuGlobal_80120906;
    extern void iDrawInstructions(int32_t which, int32_t detail);
    extern int32_t TextAddPersistentString(char *text, void *font, int32_t x, int32_t y);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern int16_t *TextStringRect(int32_t string, int32_t mode);
    uint32_t i;
    int32_t string;
    int16_t *rect;
    uint8_t **menu;
    uint8_t *base;
    uint8_t *poly;

    InterfaceSetMode(0, 1);
    iDrawInstructions(10, 10);
    for (i = 0; i < 6; i++)
        TextSetStringIntensity(D_8014B1D8[i], 0, 0, 0);
    menu = MenuGlobal_80114920;
    string = TextAddPersistentString(D_8014B634, *menu + 0x3568, 0, 0);
    TextSetStringJustification(string, 0);
    TextSetStringIntensity(string, 130, 160, 200);
    rect = TextStringRect(string, 0);
    base = *menu;
    poly = base + 0x1d538;
    EGSDisplayBuildPoly4F(poly, 0,
        ((rect[0] - 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] - 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16));
    base[0x1d547] |= 2;
    EGSDisplayAddPoly((uint8_t *)gTextCamera, poly);
    MenuGlobal_8014B1B4 = string;
    mCurItem[0] = gScreenOffset[0];
    mCurItem[1] = gScreenOffset[1];
    MenuGlobal_80120906 |= 1;
}

/* iMenuMoveCursor: Eases the four menu selection-cursor rectangle components (x, y, w, h in 10.6 fixed point at D_8014B1C0) toward mSelectionRect: while the distance exceeds half the per-component step it adds the step, otherwise it snaps to the target and clears the step. Then writes the rectangle as the four xy words of the cursor POLY_G4 at MenuGlobal_80114920+0x5F40. */
void iMenuMoveCursor(void)
{
    #define ABS(x) ((x) < 0 ? -(x) : (x))
    #define MOVE_CURSOR(i)                                          \
        if (ABS(D_8014B1C8[i] / 2) < ABS(mSelectionRect[i] - D_8014B1C0[i])) \
            D_8014B1C0[i] += D_8014B1C8[i];                                       \
        else {                                                      \
            D_8014B1C8[i] = 0;                                             \
            D_8014B1C0[i] = mSelectionRect[i];                             \
        }
    extern int16_t mSelectionRect[];
    extern int16_t D_8014B1C0[];
    extern int16_t D_8014B1C8[];
    extern uint8_t *MenuGlobal_80114920;
    int32_t half;
    int32_t x, y, x2, y2;
    uint8_t *base;

    MOVE_CURSOR(0)
    MOVE_CURSOR(1)
    MOVE_CURSOR(2)
    MOVE_CURSOR(3)
    x = D_8014B1C0[0] >> 6;
    y = D_8014B1C0[1] >> 6;
    x2 = x + (D_8014B1C0[2] >> 6);
    y2 = y + (D_8014B1C0[3] >> 6);
    base = MenuGlobal_80114920;
    *(uint32_t *)(base + 0x5f48) = (x & 0xffff) | (y << 16);
    *(uint32_t *)(base + 0x5f58) = (x2 & 0xffff) | (y << 16);
    *(uint32_t *)(base + 0x5f50) = (x & 0xffff) | (y2 << 16);
    *(uint32_t *)(base + 0x5f60) = (x2 & 0xffff) | (y2 << 16);
}

/* iMenuSetController: Controller options page handler: dims the previously selected item (on/off items for vibration, the player's stick setting and D_8012A90D, intensity changes for the button rows), remaps the incoming selection (13 wraps back to 26-current, page wrap between items 5 and 14 when MenuFunction_04014 reports the long list, 4 maps to 8-current), selects it with iChangeGeneric, draws the matching instructions, then highlights the new item. */
void iMenuSetController(int32_t button)
{
    struct MenuText { int32_t string0; int32_t string1; int32_t string2; };
    struct MenuItem { int32_t unk0; int32_t unk4; struct MenuText *text; };
    extern int32_t mCurItem;
    extern struct MenuItem D_8014AE0C[];
    extern uint8_t D_8012A90D;
    extern uint8_t **gPlayerInfo;
    extern int32_t ControllerVibrateResult(uint32_t a, uint32_t b, uint32_t c, uint32_t d) __asm__("EGSDeviceControllerVibrate");
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern int32_t MenuFunction_04014(void);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    struct MenuItem *item = &D_8014AE0C[mCurItem];
    int32_t which;

    switch (mCurItem) {
    case 0:
        iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 0);
        break;
    case 1:
        iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xdc) + 0x18) & 1, 0);
        break;
    case 2:
        iMenuSetOnOffItem(item, D_8012A90D, 0);
        break;
    case 14:
        TextSetStringIntensity(item->text->string2, 0x6e, 0x82, 0xc8);
    default:
        TextSetStringIntensity(item->text->string1, 0x6e, 0x82, 0xc8);
        break;
    }
    if (button == 13)
        button = 26 - mCurItem;
    else if (MenuFunction_04014()) {
        if (button < 5)
            button = 14;
        else if (button >= 15)
            button = 5;
    } else if (button == 4)
        button = 8 - mCurItem;
    iChangeGeneric(button);
    if (mCurItem == 14)
        which = 0;
    else if (mCurItem >= 5)
        which = 7;
    else
        which = 4;
    iDrawInstructions(which, 10);
    item = &D_8014AE0C[mCurItem];
    switch (mCurItem) {
    case 0:
        iMenuSetOnOffItem(item, ControllerVibrateResult(5, 0, 0, 0) == 7, 1);
        break;
    case 1:
        iMenuSetOnOffItem(item, *(int32_t *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)gPlayerInfo + 0x20) + 0xdc) + 0x18) & 1, 1);
        break;
    case 2:
        iMenuSetOnOffItem(item, D_8012A90D, 1);
        break;
    case 4:
        break;
    case 14:
        TextSetStringIntensity(item->text->string0, 0xf0, 0x8c, 0x8c);
        break;
    case 3:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        TextSetStringIntensity(item->text->string1, 0xb4, 0xb4, 0xf0);
        break;
    }
}

/* menu_05098: Chained menu picture loader. For an index below 34 it uploads the picture already streamed into the work buffer (MenuGlobal_80114920+0x5F9C) as a texture sprite for slot index, marks the sprite ready and syncs. Unless the abort flag 0x40 is set, it then queues the next picture by name through StreamHogBlock with itself as the completion callback, wrapping to the closing request when the list returns to the first entry. For index 34 and above it copies the buffer into the palette area, runs iMenuSetupTextPointers over the 34 entries and sets flag 0x40. */
void menu_05098(uint32_t index)
{
    struct HogName { int32_t word[3]; };
    extern uint8_t *MenuGlobal_80114920;
    extern uint32_t MenuGlobal_8014AC44;
    extern uint16_t POSITION;
    extern uint16_t D_8013E6AA;
    extern struct HogName D_801424E8;
    extern char D_801424F4[];
    extern int32_t MenuFunction_01F44(int32_t index);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void iMenuSetupTextPointers(int32_t count, uint8_t *dst, uint8_t *src);
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureLoad(void *texture);
    uint8_t *base = MenuGlobal_80114920;
    uint8_t *buffer = base + 0x5f9c;
    uint8_t *sprite;
    int32_t first;
    int32_t id;
    char name[20];
    int32_t ok;
    uint8_t *texture[12];

    if (index < 34) {
        sprite = base + 0x1cff4 + index * 44;
        first = MenuFunction_01F44(0);
        texture[0] = buffer;
        EGSTextureCreate(texture);
        EGSTextureCreateSprite(texture, sprite, POSITION + 0x27, D_8013E6AA - 0x56, 0, 0);
        EGSTextureLoad(texture);
        *(int32_t *)(sprite + 0x24) = 3;
        DrawSync(0);
        if (MenuGlobal_8014AC44 & 0x40)
            return;
        index++;
        do {
            id = MenuFunction_01F44(index);
            if (id != first) {
                if (id == 0x17)
                    *(struct HogName *)name = D_801424E8;
                else
                    MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)buffer, 0x17000, index, (SfAddress)menu_05098);
            } else
                ok = StreamHogBlock(D_801424F4, (SfAddress)buffer, 0x17000, -1, (SfAddress)menu_05098);
            if (!ok)
                return;
            index++;
        } while (id != first);
    } else {
        EGSMiscMemcpy(base + 0xaf0, buffer, 0x9c4);
        iMenuSetupTextPointers(0x22, base + 0x3200, base + 0xaf0);
        MenuGlobal_8014AC44 |= 0x40;
    }
}

/* menu_05284: Weapon picture menu setup. Walks the player's weapons with WeaponGetNextID from the first one, filling one generic menu entry per weapon (cleared flag, the weapon's use-message row from gWeaponInfo, and its MenuSource_8014B128 slot) and storing the entry count. If pictures are not loaded yet, it clears the 16 sprite records and queues each weapon's picture through StreamHogBlock with the chained loader at 0x801471E8 as the callback; otherwise it requests the closing block and sets flag 0x40 on success. With no weapons it writes one default entry. */
void menu_05284(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014B128[];
    extern uint8_t *gUseMsgs[][4];
    extern struct { uint8_t pad[0x1c]; uint8_t msg; uint8_t rest[7]; } gWeaponInfo[];
    extern uint8_t *gPlayerInfo;
    extern uint8_t *MenuGlobal_80114920;
    extern uint32_t MenuGlobal_8014AC44;
    extern uint32_t D_8014AC48;
    extern int32_t D_8014AFBC;
    extern uint8_t D_8014B4E8[];
    extern char D_801424F4[];
    extern int32_t WeaponGetNextID(uint8_t *gobj, int32_t id);
    extern void MenuFunction_05004(int32_t id, char *name);
    extern void D_801471E8(uint32_t index);
    uint8_t *player = gPlayerInfo;
    Ent *e = mGenericMenuEntries;
    int32_t first;
    int32_t id;
    int32_t i;
    int32_t ok;
    uint8_t *sprite;
    char name[20];

    first = WeaponGetNextID(player, 0);
    id = first;
    if (WeaponNumAvailable(player)) {
        do {
            e->a = 0;
            e->b = gUseMsgs[gWeaponInfo[id].msg];
            e->c = &MenuSource_8014B128[id];
            e++;
            id = WeaponGetNextID(player, id);
        } while (id != first);
        D_8014AFBC = e - mGenericMenuEntries;
        if (!(MenuGlobal_8014AC44 & 0x40)) {
            sprite = MenuGlobal_80114920 + 0x1cff4;
            D_8014AC48 |= 0x40;
            do {
                for (i = 0; i < 16; i++) {
                    *(int16_t *)(sprite + i * 44 + 0xa) = 0;
                    *(int16_t *)(sprite + i * 44 + 8) = 0;
                }
                MenuGlobal_8014AC44 &= ~0x40;
                MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)(MenuGlobal_80114920 + 0x5f9c), 0x17000, 0, (SfAddress)D_801471E8);
                id = WeaponGetNextID(player, id);
                if (!ok)
                    return;
            } while (id != first);
        } else if (StreamHogBlock(D_801424F4, (SfAddress)(MenuGlobal_80114920 + 0x5f9c), 0x17000, -1, (SfAddress)D_801471E8))
            MenuGlobal_8014AC44 |= 0x40;
    } else {
        e->a = 0;
        mGenericMenuEntries[0].b = D_8014B4E8;
        mGenericMenuEntries[0].c = MenuSource_8014B128;
        D_8014AFBC = 1;
    }
}

/* menu_05598: Streamed-picture completion callback for the two-slot picture view. It builds a texture sprite for slot index (88-byte records at MenuGlobal_80114920+0x1CF9C) from the work buffer, marks it state 6, duplicates the 44-byte sprite record into the second half, and offsets the copy (x +0x100, width -0x100, the halfword at +0xC +2) while the first half gets width 0x100. It then syncs, loads the texture and calls MenuFunction_05500(1). */
void menu_05598(int32_t index)
{
    typedef struct {
        int32_t w0;
        int16_t x;
        int16_t h6;
        int16_t w;
        int16_t ha;
        int16_t hc;
        int16_t he;
        int32_t pad[5];
        int32_t state;
        int32_t w28;
    } Sprite;
    extern uint8_t *MenuGlobal_80114920;
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureCreateSprite(void *texture, void *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureLoad(void *texture);
    extern void MenuFunction_05500(int32_t arg);
    uint8_t *base = MenuGlobal_80114920;
    Sprite *s;
    uint8_t *texture[12];

    texture[0] = base + 0x5f9c;
    s = (Sprite *)(base + 0x1cf9c + index * 88);
    EGSTextureCreate(texture);
    EGSTextureCreateSprite(texture, s, 0, 0, 0, 0);
    s[0].state = 6;
    s[1] = s[0];
    s[0].w = 0x100;
    s[1].hc += 2;
    s[1].x += 0x100;
    s[1].w -= 0x100;
    DrawSync(0);
    EGSTextureLoad(texture);
    MenuFunction_05500(1);
}

/* menu_05C94: Objectives menu list builder. Writes a header entry (D_8014B610) into mGenericMenuEntries, then three passes over gObjectives' active bits: open objectives (active, not done, not failed), completed ones (active and done, not failed; a D_8014B614 header before the first) and failed ones (active and failed; a D_8014B618 header before the first). Each objective entry points at its name word at gObjectives+0x98+i*4 and takes two MenuSource words. If nothing was added, a D_8014B4E8 placeholder is used. The entry count is stored in D_8014AFFC. */
void menu_05C94(void)
{
    typedef struct { int32_t a; void *b; void *c; } Ent;
    typedef struct { int32_t count; uint32_t done; uint32_t failed; uint32_t active; uint8_t pad[0x88]; uint32_t names[1]; } Obj;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014B128[];
    extern Obj *gObjectives;
    extern uint8_t D_8014B610[];
    extern uint8_t D_8014B614[];
    extern uint8_t D_8014B618[];
    extern uint8_t D_8014B4E8[];
    extern int32_t D_8014AFFC;
    Ent *e = mGenericMenuEntries;
    int32_t *src = MenuSource_8014B128;
    int32_t i;
    int32_t n;

    mGenericMenuEntries[0].a = 0;
    mGenericMenuEntries[0].c = src++;
    mGenericMenuEntries[0].b = D_8014B610;
    e++;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && !(gObjectives->done & (1 << i)) && !(gObjectives->failed & (1 << i))) {
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
        }
    }
    n = 0;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && (gObjectives->done & (1 << i)) && !(gObjectives->failed & (1 << i))) {
            if (n == 0) {
                e->a = 0;
                e->c = src;
                src++;
                e->b = D_8014B614;
                e++;
            }
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
            n++;
        }
    }
    n = 0;
    for (i = 0; i < gObjectives->count; i++) {
        if (gObjectives && (gObjectives->active & (1 << i)) && (gObjectives->failed & (1 << i))) {
            if (n == 0) {
                e->a = 0;
                e->c = src;
                src++;
                e->b = D_8014B618;
                e++;
            }
            e->a = 1;
            e->b = &gObjectives->names[i];
            e->c = src;
            src += 2;
            e++;
            n++;
        }
    }
    if (e == &mGenericMenuEntries[1]) {
        e->a = 1;
        e++;
        mGenericMenuEntries[1].b = D_8014B4E8;
        mGenericMenuEntries[1].c = src;
    }
    D_8014AFFC = e - mGenericMenuEntries;
}
