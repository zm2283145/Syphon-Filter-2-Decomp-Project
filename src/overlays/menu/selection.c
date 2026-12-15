#include "sf/recovered.h"

/* MENU overlay routines (agent ovl-b), round 6. Name from SYPHON.MAP; the
 * nested inline tagged bit-field test is an authored reconstruction. */
uint8_t iWeaponChangeAllowed(void)
{
    extern SfAddress gPlayerInfo;
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            return bits[word] & mask;
        }
    }
    uint32_t *cas = (uint32_t *)((SfAddress *)gPlayerInfo)[4];
    uint8_t mode = ((uint8_t *)cas)[12];
    if ((mode == 1 || mode == 2) && mode != 8
        && !testBit(cas, 12)
        && !testBit(cas, 13)
        && !testBit(cas, 11)
        && !(cas[2] & 0x80))
        return 1;
    return 0;
}

int32_t MenuFunction_01F44(int32_t count)
{
    extern SfAddress menuState_8012A574;
    extern int32_t MenuCallee_80063818(SfAddress state, int32_t previous);
    int32_t previous = 0;
    SfAddress state = menuState_8012A574;
    while (count-- >= 0) {
        previous = MenuCallee_80063818(state, previous);
    }
    return previous;
}

void iSelectWeapon(void)
{
    extern uint8_t gInterface[];
    extern SfAddress gPlayerInfo;
    extern uint8_t mPrevMenuDepth;
    extern struct SF2MenuModeEntry {
        uint8_t mode;
        uint8_t item;
    } mPrevMenuModes[];
    extern int32_t iGetWeaponID(int32_t item);
    extern uint8_t iWeaponChangeAllowed(void);
    extern void iMenuStop(void);
    extern void WeaponSelect(SfAddress player, int32_t weapon, int32_t flags);
    extern void iMenuQuery(int32_t text, int32_t a, int32_t b, int32_t c);
    struct SF2WeaponSlot44 {
        uint8_t unknown_00[40];
        SfAddress sprite;
    };
    SfAddress player = gPlayerInfo;
    int32_t item = mPrevMenuModes[mPrevMenuDepth].item;
    if (iWeaponChangeAllowed()) {
        struct SF2WeaponSlot44 *slot = &((struct SF2WeaponSlotTable {
            uint8_t unknown_00[0x1cff4];
            struct SF2WeaponSlot44 slots[1];
        } *)*(SfAddress *)(gInterface + 0x21c))->slots[item];
        if (slot->sprite)
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, (uint8_t *)slot);
        iMenuStop();
        WeaponSelect(player, iGetWeaponID(item), 0);
    } else {
        iMenuQuery(71, 0, 0, 0);
    }
}

/* MENU overlay routines (agent ovl-b), round 2. Function and global names
 * are SYPHON.MAP names (gInterface+0x21C is a field of the mapped
 * gInterface object); struct tags/fields are authored. */
void iExecuteWeapon(void)
{
    extern uint8_t gInterface[];
    extern int32_t mCurItem;
    extern int32_t iGetWeaponID(int32_t item);
    extern void iMenuQueryDirect(SfAddress text, int32_t a, int32_t b, void (*callback)(void));
    extern void iSelectWeapon(void);
    extern uint8_t iWeaponChangeAllowed(void);
    extern void iDrawInstructions(int32_t first, int32_t second);
    SfAddress *weapons = (SfAddress *)(*(SfAddress *)(gInterface + 0x21c) + 0x3200);
    int32_t i;
    for (i = 0; i < 34; i++) {
        if (weapons[i] == 0)
            StreamSynchronous();
    }
    iMenuQueryDirect(weapons[iGetWeaponID(mCurItem)], 1, 0, iSelectWeapon);
    if (iWeaponChangeAllowed())
        iDrawInstructions(3, 4);
    else
        iDrawInstructions(4, 10);
}

void Menu_iExecuteQuery(void)
{
    extern int32_t MenuGlobal_8014AC40;
    extern uint32_t MenuGlobal_8014AEDC;
    extern SfAddress MenuGlobal_8014AEE0;
    extern void MenuCallee_801434C8(void);
    int32_t saved;
    uint32_t mode;
    saved = MenuGlobal_8014AC40;
    MenuCallee_801434C8();
    mode = MenuGlobal_8014AEDC;
    if (mode < 2) {
        goto low_mode;
    }
    if (mode == 2) {
        goto saved_mode;
    }
    return;
low_mode:
    {
        SfAddress callback = MenuGlobal_8014AEE0;
        if (!callback) {
            return;
        }
        ((void (*)(int32_t))(uintptr_t)callback)(1);
        return;
    }
saved_mode:
    ((void (*)(int32_t))(uintptr_t)MenuGlobal_8014AEE0)(saved);
}

void MenuFunction_021D4(void)
{
    extern uint16_t menuSourcePair_8011EDE0[2];
    extern uint16_t menuDestinationPair_8014AC40[2];
    extern void MenuCallee_801434C8(void);
    menuDestinationPair_8014AC40[0] = menuSourcePair_8011EDE0[0];
    menuDestinationPair_8014AC40[1] = menuSourcePair_8011EDE0[1];
    MenuCallee_801434C8();
}

/* menu_02214: Clears the menu item values from the given index down, removes the two menu text windows and redraws with the remaining count. */
void menu_02214(int32_t n)
{
    struct MenuItem { int32_t a; int32_t b; int32_t *c; };
    struct MenuMode { struct MenuItem *items; int32_t pad[7]; };
    extern int32_t mMenuMode;
    extern struct MenuMode D_8014AF00[];
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC3C;
    extern void func_8014A67C(int32_t);
    struct MenuItem *items = D_8014AF00[mMenuMode].items;
    int32_t cnt;
    int32_t i;

    for (i = n; i >= 0; i--)
        if (*items[i].c != -1)
            break;
    cnt = i + 1;
    for (; i >= 0; i--)
        *items[i].c = -1;
    TextRemoveWindowNow(MenuGlobal_8014AC30);
    TextRemoveWindowNow(MenuGlobal_8014AC3C);
    func_8014A67C(cnt);
}

/* Claude overlay matcher round co5: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iChangeGeneric: Generic menu item change: shows the generic instructions when this is the mode's change handler, dims the current item once the change delay has passed, wraps the new index, plays the move sound on a change, then highlights the new item and targets its rectangle (or hands an item without a string to menu_02214). */
void iChangeGeneric(int32_t item)
{
    typedef struct {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } MenuEntry12;
    typedef struct {
        int32_t count;
        MenuEntry12 *entries;
        uint8_t unknown_08[16];
        void (*change)(int32_t item);
        uint8_t unknown_1C[4];
    } MenuMode32;
    extern int32_t mMenuMode;
    extern MenuMode32 mMenuModes[];
    extern int32_t mCurItem;
    extern uint32_t mMenuChangeTime;
    extern uint32_t SysTick[] __asm__("gSystemTick");
    extern void iDrawInstructions(int32_t first, int32_t second);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void MenuFunction_00EEC(SfAddress rect);
    extern void menu_02214(int32_t item);
    extern void iChangeGeneric(int32_t item);
    MenuMode32 *mode = &mMenuModes[mMenuMode];
    MenuEntry12 *entry;

    if (mode->change == iChangeGeneric) {
        iDrawInstructions(0, 4);
    }
    if (SysTick[0] >= mMenuChangeTime && mCurItem < mode->count) {
        MenuEntry12 *cur = &mode->entries[mCurItem];
        if (cur->strings[0] != (SfAddress)-1) {
            TextSetStringIntensity(cur->strings[0], 110, 130, 200);
        }
    }
    if (item == 127) {
        return;
    }
    if (item < 0) {
        item = mode->count - 1;
    } else if (item >= mode->count) {
        item = 0;
    }
    if (mCurItem != item) {
        SysPlaySong(5, 2, 0, 0);
        mCurItem = item;
    }
    if (SysTick[0] >= mMenuChangeTime) {
        entry = &mode->entries[item];
        if (entry->strings[0] != (SfAddress)-1) {
            MenuFunction_00EEC(TextStringRect(entry->strings[0], 0));
            TextSetStringIntensity(entry->strings[0], 180, 180, 240);
        } else {
            menu_02214(item);
        }
    }
}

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

void iChangeBriefing(int32_t item)
{
    extern int32_t *gBriefings;
    extern uint32_t mMenuChangeTime;
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } mGenericMenuEntries[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[28];
    } mMenuModes[];
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void iMenuPopMenu(void);
    extern void TextRemoveString(SfAddress string);
    extern void iDrawInstructions(int32_t first, int32_t second);
    int32_t next = item + 1;
    if (next >= gBriefings[3]) {
        SysPlaySong(5, 0, 0, 0);
        return;
    }
    if (mMenuChangeTime < gSystemTick[0]) {
        struct SF2MenuMode32 *mode;
        if (next <= 0)
            iMenuPopMenu();
        else
            mCurItem = item;
        mode = &mMenuModes[10];
        TextRemoveString(mGenericMenuEntries[mode->count - 1].strings[0]);
        mode->count = 1;
        mGenericMenuEntries[0].text = (SfAddress)&gBriefings[next + 4];
        mMenuChangeTime = gSystemTick[0] + 10;
        SysPlaySong(5, 2, 0, 0);
    }
    if (next == gBriefings[3] - 1)
        iDrawInstructions(4, 10);
    else if (next <= 0)
        iDrawInstructions(1, 6);
    else
        iDrawInstructions(1, 4);
}

/* MENU overlay routines (agent ovl-b), round 7. Names are SYPHON.MAP names;
 * struct tags/fields are authored. */

/* SYPHON.MAP name: iChangeQuery (MENU.OVL); suffixed because TITLE.OVL has its own iChangeQuery. */
void iChangeQuery_menu(int32_t item)
{
    extern int32_t mQueryType;
    extern int32_t mCurItem;
    extern struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress string;
    } mQueryMenuEntries[];
    extern void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void iSetStandardTargetRect(SfAddress rect);
    SfAddress *strings;
    if ((uint32_t)mQueryType < 2) {
        iSetTargetRect(0, 0, 0, 0);
        return;
    }
    SysPlaySong(5, 2, 0, 0);
    strings = (SfAddress *)mQueryMenuEntries[1].string;
    if (item >= 2)
        item = 0;
    else if (item < 0)
        item = 1;
    TextSetStringIntensity(strings[mCurItem], 110, 130, 200);
    mCurItem = item;
    TextSetStringIntensity(strings[item], 180, 180, 240);
    iSetStandardTargetRect(TextStringRect(strings[mCurItem], 0));
}

/* iChangeMap: Map screen item change: picks the next selectable map marker for the current level (searching in the requested direction and skipping markers whose objective bit is not available), replaces the marker caption (formatted with the objective name for the special marker position), positions the caption window and its pointer polygon from the marker's packed x/y/flags word, restores the previous marker's quad and plays the menu sound. */
void iChangeMap(int32_t item)
{
    #define MAP_X(b) ((int32_t)((b) << 18) >> 22)
    #define MAP_Y(b) ((int32_t)((b) << 10) >> 24)
    struct MapList { int32_t count; uint32_t *items; int32_t unk8; int32_t unkC; };
    extern int32_t MenuGlobal_8014AC44;
    extern int16_t gSysInfo;
    extern const struct MapList D_80142280[];
    extern int32_t mCurItem;
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t MenuGlobal_8014AC30;
    extern uint8_t *gObjectives;
    extern char D_80142460[];
    extern int32_t D_8014B630;
    extern uint32_t D_8014ADFC;
    extern char *D_8014B62C;
    extern int32_t MenuSource_8014B128;

    extern int32_t func_801425F0(void);

    extern int32_t TextAddString(int32_t window, char *text, int32_t a, uint8_t *font);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    extern int16_t *TextStringRect(int32_t string, int32_t mode);
    extern void TextMoveString(int32_t string, int32_t x, int32_t y);
    extern void MenuFunction_00EEC(int16_t *rect);
    extern void InterfacePlaceQuad(uint8_t *quad, int32_t a, uint32_t pos, int32_t b, int32_t c);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);

    char buf[80];
    int32_t old;
    const struct MapList *map;
    int32_t count;
    uint8_t *base;
    uint8_t *win;
    uint8_t *font;
    uint32_t *entry;
    uint32_t bits;
    int32_t mask;
    int32_t i;
    int32_t step;

    uint16_t w;
    int32_t h;
    int32_t string;
    int16_t *rect;
    int32_t x = 0;
    int32_t y = 0;
    int32_t x2;
    int32_t yy;
    uint8_t *quad;
    uint32_t pos;

    if (!(MenuGlobal_8014AC44 & 0x80)) {
        StreamSynchronous();
        return;
    }
    map = &D_80142280[gSysInfo];
    count = map->count;
    if (count == 0)
        item = -1;
    old = mCurItem;
    base = MenuGlobal_80114920;
    if (item != -1) {
        mask = func_801425F0();
        if (item < 0) {
            for (i = count - 1; i >= 0; i--) {
                if ((mask >> (map->items[i] & 0xf)) & 1) {
                    item = i;
                    break;
                }
            }
        } else if (item > count)
            item = -1;
        else {
            step = 1;
            if (item - old < 0)
                step = -1;
            for (i = old + step; i >= 0 && i < map->count; i += step) {
                if ((mask >> (map->items[i] & 0xf)) & 1) {
                    item = i;
                    break;
                }
            }
            if (i < 0 || i >= map->count)
                item = -1;
        }
    }
    if (mCurItem == item)
        return;
    TextRemoveWindowNow(MenuGlobal_8014AC30);
    win = base + 0x5f68;
    mCurItem = item;
    font = base + 0x3568;
    if (item >= 0) {
        entry = &map->items[item];
        bits = *entry;
        if ((bits & 0x3ffff0) != 0x1509c0)
            string = TextAddString(MenuGlobal_8014AC30, *(char **)(gObjectives + (bits & 0xf) * 4 + 0x98), -1, font);
        else {
            sprintf(buf, D_80142460, D_8014B630, *(char **)(gObjectives + (bits & 0xf) * 4 + 0x98));
            string = TextAddString(MenuGlobal_8014AC30, buf, -1, font);
            TextSetStringJustification(string, 0);
            rect = TextStringRect(string, 0);
            w = rect[2];
            h = rect[3];
            *(uint32_t *)(base + 0x5f94) = 0x04000400;
            *(uint32_t *)(base + 0x5f90) = 0x04000400;
            *(uint32_t *)(base + 0x5f7c) = 0x04000400;
            *(uint32_t *)(base + 0x5f78) = 0x04000400;
            x = MAP_X(bits) - (int16_t)w / 2;
            y = MAP_Y(bits) - h;
        }
    } else {
        entry = &D_8014ADFC;
        string = TextAddString(MenuGlobal_8014AC30, D_8014B62C, -1, font);
    }
    if (item < 0 || (*entry & 0x3ffff0) != 0x1509c0) {
        bits = *entry;
        if ((bits >> 22) & 2) {
            TextSetStringJustification(string, 1);
            x = MAP_X(bits) - 8;
            x2 = MAP_X(bits) - 14;
        } else {
            TextSetStringJustification(string, -1);
            x = MAP_X(bits) + 8;
            x2 = MAP_X(bits) + 16;
        }
        bits = *entry;
        if ((bits >> 22) & 1) {
            yy = MAP_Y(bits) + 8;
            y = MAP_Y(bits) + 11;
        } else {
            rect = TextStringRect(string, 0);
            yy = MAP_Y(bits) - 8;
            y = MAP_Y(bits) - rect[3] - 10;
        }
        *(uint32_t *)(win + 0x14) = *(uint32_t *)(win + 0x28) = (x & 0xffff) | (yy << 16);
        *(uint32_t *)(win + 0x10) = (MAP_X(*entry) & 0xffff) | (MAP_Y(*entry) << 16);
        *(uint32_t *)(win + 0x2c) = (x2 & 0xffff) | (yy << 16);
    }
    TextMoveString(string, x, y);
    MenuFunction_00EEC(TextStringRect(string, 0));
    MenuSource_8014B128 = string;
    if (mCurItem >= 0) {
        quad = base + (mCurItem * 64 + 0x1d2f4);
        *(int16_t *)(quad + 4) = 0;
    }
    if (old >= 0) {
        entry = &map->items[old];
        if ((*entry & 0x3ffff0) != 0x1509c0) {
            quad = base + (old * 64 + 0x1d2f4);
            pos = (MAP_X(*entry) & 0xffff) | (MAP_Y(*entry) << 16);
            *(int16_t *)(quad + 4) = 1;
            *(uint32_t *)(quad + 0xc) = 0x28c08000;
            InterfacePlaceQuad(quad, 0, pos, 1, 1);
            InterfacePlaceQuad(quad + 0x20, 0, pos, 2, 2);
        }
    }
    SysPlaySong(5, 2, 0, 0);
}
