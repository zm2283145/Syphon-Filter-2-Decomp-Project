/* PAL MENU implementations adapted from the corresponding published SF2
 * US routines. The same bodies serve all nine PAL releases. The selected
 * language determines sprite counts and the following packet-area layout.
 */
#include "sf/recovered.h"
#include "pal_menu.h"

/* US counterpart in src/recovered/overlay_sweep_round10.c. */
void iMenuSetMenu(int32_t mode) {
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC3C;
    extern int32_t MenuGlobal_8014AEDC;
    extern uint8_t mPrevMenuDepth;
    extern int32_t MenuGlobal_8014B1B4[];
    extern int32_t mCurItem;
    extern uint32_t mMenuChangeTime;
    extern int32_t mMenuMode;
    extern uint8_t D_8014AEEC[];
    extern struct SF2MenuStack2 { uint8_t item; uint8_t mode; } D_8014B388[];
    extern struct SF2MenuMode32 {
        int32_t count;
        uint8_t unknown_04[16];
        void (*leave)(int32_t mode);
        void (*enter)(int32_t mode);
        uint8_t unknown_1C[4];
    } mMenuModes[];
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, void *position);
    extern char D_801423FC[];
    int32_t old = mMenuMode;
    struct SF2MenuMode32 *cur = &mMenuModes[old];
    struct SF2MenuMode32 *dst = &mMenuModes[mode];

    InterfaceSetMode(0, 7);
    MenuGlobal_80114920[(MENU_SPRITES + 0x964)] = 0x96;
    if (cur->leave != 0 && (mode != 0 || old != D_8014AEEC[D_8014B388[mPrevMenuDepth].mode]))
        cur->leave(mode);
    if (old == 0) {
        uint8_t next = D_8014AEEC[mCurItem];
        if (mMenuModes[next].leave != 0 && mode != next)
            mMenuModes[next].leave(mode);
    } else if (MenuGlobal_8014B1B4[0] != -1 && old != 5 && mode != 5) {
        TextRemoveString(TextReplaceString(MenuGlobal_8014B1B4[0], D_801423FC));
        MenuGlobal_8014B1B4[0] = -1;
    }
    if (mode == 0 && old == D_8014AEEC[D_8014B388[mPrevMenuDepth].mode]) {
        if (cur->enter != 0)
            cur->enter(0x7F);
        mMenuMode = 0;
    } else if (old == 0 && mode == D_8014AEEC[mCurItem]) {
        mCurItem = 0;
        mMenuMode = mode;
        if (dst->enter != 0)
            dst->enter(0);
    } else {
        TextRemoveWindow(MenuGlobal_8014AC30);
        TextRemoveWindow(MenuGlobal_8014AC3C);
        mCurItem = 0;
        mMenuMode = mode;
        mMenuChangeTime = gSystemTick[0] + 10;
    }
    TextSetWindowColor(MenuGlobal_8014AC30, 0x6E, 0x82, 0xC8);
    if (mode == 5 && MenuGlobal_8014AEDC != 1)
        TextSetWindowJustification(MenuGlobal_8014AC30, 0);
    else
        TextSetWindowJustification(MenuGlobal_8014AC30, -1);
    SysPlaySong(5, 1, 0, 0);
}

/* US counterpart in src/recovered/overlay_menu_ovlb2.c. */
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
            uint8_t unknown_00[MENU_SPRITES];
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

/* US counterpart in src/recovered/overlay_menu_ovlb2.c. */
void iExecuteWeapon(void)
{
    extern uint8_t gInterface[];
    extern int32_t mCurItem;
    extern int32_t iGetWeaponID(int32_t item);
    extern void iMenuQueryDirect(SfAddress text, int32_t a, int32_t b, void (*callback)(void));
    extern void iSelectWeapon(void);
    extern uint8_t iWeaponChangeAllowed(void);
    extern void iDrawInstructions(int32_t first, int32_t second);
    SfAddress *weapons = (SfAddress *)(*(SfAddress *)(gInterface + 0x21c) + 0x3b00);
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

/* US counterpart in src/recovered/overlay_claude_co2.c. */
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
    poly = (struct Poly *)(MenuGlobal_80114920 + MENU_LINES) + mCurItem * 4;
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
    poly = (struct Poly *)(MenuGlobal_80114920 + MENU_LINES) + mCurItem * 4;
    for (i = 3; i >= 0; i--)
        poly[i].rgbc = color;
    SysPlaySong(5, 2, 0, 0);
    iSetTargetRect(MENU_LEFT, (mCurItem << 4) | 10, MENU_WIDTH, 0xb);
}

/* US counterpart in src/recovered/overlay_claude_co1.c. */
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
    win = base + (MENU_LINES + 0x270);
    mCurItem = item;
    font = base + MENU_BODY_FONT;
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
            *(uint32_t *)(base + (MENU_LINES + 0x29c)) = 0x04000400;
            *(uint32_t *)(base + (MENU_LINES + 0x298)) = 0x04000400;
            *(uint32_t *)(base + (MENU_LINES + 0x284)) = 0x04000400;
            *(uint32_t *)(base + (MENU_LINES + 0x280)) = 0x04000400;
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
        quad = base + (mCurItem * 64 + (MENU_SPRITES + 0x300));
        *(int16_t *)(quad + 4) = 0;
    }
    if (old >= 0) {
        entry = &map->items[old];
        if ((*entry & 0x3ffff0) != 0x1509c0) {
            quad = base + (old * 64 + (MENU_SPRITES + 0x300));
            pos = (MAP_X(*entry) & 0xffff) | (MAP_Y(*entry) << 16);
            *(int16_t *)(quad + 4) = 1;
            *(uint32_t *)(quad + 0xc) = 0x28c08000;
            InterfacePlaceQuad(quad, 0, pos, 1, 1);
            InterfacePlaceQuad(quad + 0x20, 0, pos, 2, 2);
        }
    }
    SysPlaySong(5, 2, 0, 0);
}

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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
    uint8_t *sprites = *base + MENU_SPRITES;
    uint32_t player = gPlayerInfo;
    int32_t weapon;
    void *font;
    char text[32];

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
        font = *base + MENU_ROUNDS_FONT;
        strcpy(text, D_8014B644);
        WeaponMakeRoundsString(player, weapon, text + MENU_ROUNDS_PREFIX);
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

/* US counterpart in src/recovered/overlay_menu_round13.c. */
void MenuFunction_030C8(void)
{
    extern SfAddress menuHeap_80114920;
    extern void MenuCallee_80143BA8(void *slot);
    uint8_t *slot = (uint8_t *)(uintptr_t)(menuHeap_80114920 + MENU_STREAM);
    int32_t index;
    for (index = 0; index < 3; ++index, slot += 0x70)
        MenuCallee_80143BA8(slot);
}

/* US counterpart in src/recovered/overlay_sweep_round6.c. */
void sf_func_80145268(void) {
    struct MenuSpr { uint8_t d[0x28]; int32_t active; };
    struct MenuPq { int32_t active; uint8_t d[0x1C]; uint8_t poly2[0x20]; };
    struct MenuBlk {
        uint8_t p0[(MENU_LINES + 0x270)];
        uint8_t polyA[0x18];
        uint8_t polyB[MENU_PICTURE - (MENU_LINES + 0x288)];
        struct MenuSpr spr[2];
        uint8_t p1[(MENU_SPRITES + 0x2c0) - MENU_SPRITES];
        int32_t polyC[8];
        int32_t polyD[8];
        struct MenuPq pq[9];
    };
    extern int32_t D_8014B1D8[];
    extern struct MenuBlk *MenuGlobal_80114920;
    extern int32_t MenuGlobal_8014AC44;
    extern uint8_t D_80142178[];
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    extern void iSetTargetRect(int32_t, int32_t, int32_t, int32_t);
    extern void PlasmaInitPalette(int32_t, void *);
    struct MenuBlk *base;
    SfAddress cam;
    int32_t i;
    uint32_t j;

    base = MenuGlobal_80114920;
    cam = gTextCamera;
    if (!(MenuGlobal_8014AC44 & 0x80)) {
        StreamSynchronous();
    }
    for (i = 0; i < 2; i++) {
        if (base->spr[i].active != 0) {
            EGSDisplayDeleteSprite((uint8_t *)cam, (uint8_t *)&base->spr[i]);
        }
    }
    if (base->polyC[0] != 0) {
        EGSDisplayDeletePoly(cam, (uint8_t *)base->polyC);
        EGSDisplayDeletePoly(cam, (uint8_t *)base->polyD);
        EGSDisplayDeletePoly(cam, base->polyA);
        EGSDisplayDeletePoly(cam, base->polyB);
    }
    for (i = 0; i < 9; i++) {
        if (*(int32_t *)((uint8_t *)base + i * 0x40 + (MENU_SPRITES + 0x300)) != 0) {
            uint8_t *p = (uint8_t *)base + (MENU_SPRITES + 0x300) + i * 0x40;
            EGSDisplayDeletePoly(cam, p);
            EGSDisplayDeletePoly(cam, p + 0x20);
        }
    }
    for (j = 0; j < 6; j++) {
        TextSetStringIntensity(D_8014B1D8[j], 0x6E, 0x82, 0xC8);
    }
    iSetTargetRect(0, 0, 0, 0);
    PlasmaInitPalette(4, D_80142178);
}

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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
    EGSDisplayDeletePoly(gTextCamera, MenuGlobal_80114920 + (MENU_SPRITES + 0x544));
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

/* US counterpart in src/recovered/overlay_menu_round102.c. */
void iLeaveWeapon(int32_t mode)
{
    extern uint32_t MenuGlobal_8014AC44;
    extern SfAddress MenuGlobal_80114920;
    extern SfAddress MenuGlobal_8011F9C4;
    extern void MenuCallee_800A40C0(void);
    extern void MenuCallee_8001285C(SfAddress first, uint8_t *second);
    uint8_t *entry;
    SfAddress first;
    int32_t i;
    if (!(MenuGlobal_8014AC44 & 0x40)) {
        MenuCallee_800A40C0();
    }
    if (mode == 5) {
        return;
    }
    entry = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + MENU_SPRITES);
    first = MenuGlobal_8011F9C4;
    for (i = 0; i < 16; i++, entry += 0x2C) {
        if (*(SfAddress *)(entry + 0x28)) {
            MenuCallee_8001285C(first, entry);
        }
    }
}

/* US counterpart in src/recovered/overlay_claude_co13.c. */
void iMenuSetOption(int32_t button)
{
    struct MenuItem { int32_t unk0; int32_t unk4; void *text; };
    extern int32_t mCurItem;
    extern struct MenuItem mOptionMenuEntries[];
    extern uint8_t *MenuGlobal_80114920;
    extern void iMenuSetOnOffItem(struct MenuItem *item, int32_t on, int32_t redraw);
    extern void iMenuSelectSlider(uint8_t *slider, int32_t selected);
    extern void MenuFunction_00458(void);
    extern void iChangeGeneric(int32_t item);
    extern void iDrawInstructions(int32_t which, int32_t count);
    extern void iMenuVolumeSfx(void);
    extern void MenuFunction_03A6C(void);
    extern void MenuFunction_03AB4(void);
    auto inline uint8_t *MenuSliders(void);
    inline uint8_t *MenuSliders(void)
    {
        return MenuGlobal_80114920 + MENU_STREAM;
    }
    struct MenuItem *item = &mOptionMenuEntries[mCurItem];

    switch (mCurItem) {
    case 4:
    case 5:
    case 6:
        iMenuSelectSlider(&MenuSliders()[(mCurItem - 4) * 112], 0);
        if (snd_GetGlobalExcite() < 10)
            SysSetMusicExciteLevel(10);
        MenuFunction_00458();
        break;
    case 7:
        iMenuSetOnOffItem(item, (uint8_t)SysSoundGetStereoFlag(), 0);
        break;
    }
    iChangeGeneric(button);
    if (button == 127)
        return;
    if (mCurItem < 4 || mCurItem >= 8)
        iDrawInstructions(0, 4);
    else
        iDrawInstructions(4, 10);
    item = &mOptionMenuEntries[mCurItem];
    switch (mCurItem) {
    case 4:
    case 5:
    case 6:
        iMenuSelectSlider(&MenuSliders()[(mCurItem - 4) * 112], 1);
        switch (mCurItem) {
        case 4:
            iMenuVolumeSfx();
            break;
        case 5:
            MenuFunction_03A6C();
            break;
        case 6:
            MenuFunction_03AB4();
            break;
        }
        break;
    case 7:
        iMenuSetOnOffItem(item, (uint8_t)SysSoundGetStereoFlag(), 1);
        break;
    }
}

/* US counterpart in src/recovered/overlay_claude_co13.c. */
void iMenuVolumeSfx(void)
{
    struct Pos { int32_t vx, vy, vz, pad; };
    extern uint8_t *MenuGlobal_80114920;

    extern uint8_t *gPlayerInfo;
    extern uint32_t gTick __asm__("gSystemTick");
    extern void SysPauseSound(int32_t pause);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t *position);
    extern int32_t WeaponGetPlayerFireRate(int32_t player);
    extern void SysStopXA(void);
    uint32_t *next;
    struct Pos pos;

    next = (uint32_t *)(MenuGlobal_80114920 + (MENU_SPRITES + 0x540));
    SysPauseSound(0);
    if (*next <= gTick) {
        pos = **(struct Pos **)(gPlayerInfo + 0xC);
        SysPlaySong(1, 0x17, 0, (int32_t *)&pos);
        *next = gTick + WeaponGetPlayerFireRate(1);
    }
    if ((uint8_t)SysSoundIsXAPlaying())
        SysStopXA();
}

/* US counterpart in src/recovered/overlay_menu_ovlb7.c. */
void iMenuOptionVolumeChange(int32_t delta)
{
    extern int32_t mCurItem;
    extern uint8_t gInterface[];
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void iMenuChangeSlider(uint8_t *widget, int32_t amount);
    extern void iMenuVolumeXA(void);
    int32_t channel = mCurItem - 4;
    int16_t volume = SysSoundGetMasterVolume(channel) + delta;
    uint8_t *sliders;
    if (volume <= 0)
        volume = 1;
    if (volume >= 128)
        volume = 127;
    SysSoundSetMasterVolume(channel, volume);
    sliders = (uint8_t *)(*(SfAddress *)(gInterface + 0x21c) + MENU_STREAM);
    iMenuChangeSlider(sliders + channel * 112, volume);
    if (channel == 2 && !(uint8_t)SysSoundIsXAPlaying())
        iMenuVolumeXA();
}

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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
    uint8_t *buffer = base + MENU_STREAM;
    uint8_t *sprite;
    int32_t first;
    int32_t id;
    char name[20];
    int32_t ok;
    uint8_t *texture[12];

    if (index < 34) {
        sprite = base + MENU_SPRITES + index * 44;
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
        EGSMiscMemcpy(base + 0xc20, buffer, 0xbb8);
        iMenuSetupTextPointers(0x22, base + 0x3b00, base + 0xc20);
        MenuGlobal_8014AC44 |= 0x40;
    }
}

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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
            sprite = MenuGlobal_80114920 + MENU_SPRITES;
            D_8014AC48 |= 0x40;
            do {
                for (i = 0; i < 16; i++) {
                    *(int16_t *)(sprite + i * 44 + 0xa) = 0;
                    *(int16_t *)(sprite + i * 44 + 8) = 0;
                }
                MenuGlobal_8014AC44 &= ~0x40;
                MenuFunction_05004(id, name);
                ok = StreamHogBlock(name, (SfAddress)(MenuGlobal_80114920 + MENU_STREAM), 0x17000, 0, (SfAddress)D_801471E8);
                id = WeaponGetNextID(player, id);
                if (!ok)
                    return;
            } while (id != first);
        } else if (StreamHogBlock(D_801424F4, (SfAddress)(MenuGlobal_80114920 + MENU_STREAM), 0x17000, -1, (SfAddress)D_801471E8))
            MenuGlobal_8014AC44 |= 0x40;
    } else {
        e->a = 0;
        mGenericMenuEntries[0].b = D_8014B4E8;
        mGenericMenuEntries[0].c = MenuSource_8014B128;
        D_8014AFBC = 1;
    }
}

/* US counterpart in src/recovered/overlay_menu_round75.c. */
void MenuFunction_05500(void)
{
    extern SfAddress menuPool_8011F9C4;
    extern SfAddress menuBase_80114920;
    extern uint32_t menuFlags_8014AC44;
    extern SfAddress MenuCallee_80025C3C(uint8_t *pool, uint8_t *source);
    extern void MenuCallee_80144AFC(int32_t index);
    uint8_t *base = (uint8_t *)(uintptr_t)menuBase_80114920;
    uint8_t *source = base + MENU_PICTURE;
    SfAddress second;
    uint32_t flags;
    SfAddress first = MenuCallee_80025C3C((uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90, source);
    uint8_t *pool2 = (uint8_t *)(uintptr_t)menuPool_8011F9C4 + 0x90;
    uint8_t *source2 = source + 0x2C;
    *(SfAddress *)(base + (MENU_PICTURE + 0x28)) = first;
    second = MenuCallee_80025C3C(pool2, source2);
    flags = menuFlags_8014AC44;
    *(SfAddress *)(base + (MENU_PICTURE + 0x54)) = second;
    menuFlags_8014AC44 = flags | 0x80;
    MenuCallee_80144AFC(-1);
}

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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

    texture[0] = base + MENU_STREAM;
    s = (Sprite *)(base + MENU_PICTURE + index * 88);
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

/* US counterpart in src/recovered/overlay_sweep_round11.c. */
void menu_06178(void)
{
    typedef struct { int32_t a; int32_t *b; int32_t *c; } Ent;
    extern uint8_t *MenuGlobal_80114920;
    extern int32_t *gBriefings;
    extern Ent mGenericMenuEntries[];
    extern int32_t MenuSource_8014B128[];
    extern int32_t D_8014B03C;
    int32_t i;
    Ent *m = mGenericMenuEntries;

    if (*(int32_t *)(MenuGlobal_80114920 + MENU_BODY_FONT) == 0) {
        for (i = 0; i < 3; i++) {
            m[i].a = 0;
            m[i].b = &gBriefings[i];
            m[i].c = &MenuSource_8014B128[i];
        }
        m[3].c = &MenuSource_8014B128[3];
        m[3].a = 0;
        D_8014B03C = 4;
        m[3].b = &gBriefings[4];
    }
}

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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
    string = TextAddPersistentString(D_8014B634, *menu + MENU_BODY_FONT, 0, 0);
    TextSetStringJustification(string, 0);
    TextSetStringIntensity(string, 130, 160, 200);
    rect = TextStringRect(string, 0);
    base = *menu;
    poly = base + (MENU_SPRITES + 0x544);
    EGSDisplayBuildPoly4F(poly, 0,
        ((rect[0] - 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] - 4) << 16),
        ((rect[0] - 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16),
        ((rect[0] + rect[2] + 5) & 0xffff) | ((rect[1] + rect[3] + 4) << 16));
    base[(MENU_SPRITES + 0x553)] |= 2;
    EGSDisplayAddPoly((uint8_t *)gTextCamera, poly);
    MenuGlobal_8014B1B4 = string;
    mCurItem[0] = gScreenOffset[0];
    mCurItem[1] = gScreenOffset[1];
    MenuGlobal_80120906 |= 1;
}

/* US counterpart in src/recovered/overlay_menu_round105.c. */
void iInitializeOption(void)
{
    extern uint32_t MenuGlobal_8014AC44;
    extern SfAddress MenuGlobal_80114920;
    extern uint8_t MenuGlobal_8014ADA8;
    extern int32_t MenuCallee_8008CCB8(int32_t index);
    extern void MenuCallee_801438E0(uint8_t *entry, int32_t id, int32_t size, int32_t value);
    extern int32_t MenuCallee_8008CC64(void);
    extern void MenuCallee_801437B4(uint8_t *destination, uint8_t value, int32_t option);
    int32_t index = 0;
    int32_t id = MENU_OPTION_Y;
    int32_t offset = 0;
    MenuGlobal_8014AC44 &= ~0x40;
    do {
        uint8_t *base = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + MENU_STREAM);
        int32_t value = MenuCallee_8008CCB8(index++);
        MenuCallee_801438E0(base + offset, id, 0x80, value);
        id += 0x10;
        offset += 0x70;
    } while (index < 3);
    MenuCallee_801437B4(&MenuGlobal_8014ADA8, MenuCallee_8008CC64(), 0);
}

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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
    *(uint32_t *)(base + (MENU_LINES + 0x250)) = (x & 0xffff) | (y << 16);
    *(uint32_t *)(base + (MENU_LINES + 0x260)) = (x2 & 0xffff) | (y << 16);
    *(uint32_t *)(base + (MENU_LINES + 0x258)) = (x & 0xffff) | (y2 << 16);
    *(uint32_t *)(base + (MENU_LINES + 0x268)) = (x2 & 0xffff) | (y2 << 16);
}

/* US counterpart in src/recovered/overlay_menu_ovlb7.c. */
void iMenuTextFinallyHere(void)
{
    struct SF2Font16 {
        uint32_t word[4];
    };
    extern uint8_t gInterface[];
    extern char *mMenuStringTable[];
    extern int32_t mMainMenuWindow;
    extern struct SF2MenuEntry12 {
        int32_t value;
        char **text;
        int32_t *string;
    } mMainMenuEntries[];
    extern uint8_t gMultiPlayerFlag;
    extern int32_t mMenuMode;
    extern uint32_t mMenuChangeTime;
    extern struct SF2SelectionRect {
        int16_t target[4];
        int16_t current[4];
        int16_t step[4];
    } mSelectionRect;
    extern void iMenuSetupTextPointers(int32_t count, char **table, uint8_t *base);
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern void iMenuStop(void);
    extern void iMenuQuery(int32_t text, int32_t a, int32_t b, void (*callback)(void));
    extern void iMenuAbortGame(void);
    extern void iChangeMain(int32_t item);
    extern int32_t TextStringLength(int32_t string, int32_t on);
    uint8_t *base = (uint8_t *)*(SfAddress *)(gInterface + 0x21c);
    struct SF2Font16 *font = (struct SF2Font16 *)(base + MENU_FIRST_FONT);
    struct SF2MenuEntry12 *entry;
    uint32_t i;
    EGSMiscMemcpy(base, base + MENU_STREAM, 776);
    iMenuSetupTextPointers(118, mMenuStringTable, base);
    entry = mMainMenuEntries;
    for (i = 0; i < 6; i++, entry++) {
        *entry->string = TextAddString(mMainMenuWindow, *entry->text, -1, font);
        if (*entry->string == -1) {
            iMenuStop();
            break;
        }
        TextSetStringSpeed(*entry->string, 2048);
        font += TextStringLength(*entry->string, 1);
    }
    if (gMultiPlayerFlag) {
        mMenuMode = 5;
        iMenuQuery(75, 2, 0, iMenuAbortGame);
    } else {
        mSelectionRect.current[0] = (MENU_LEFT * 64);
        mSelectionRect.current[1] = 640;
        mSelectionRect.current[2] = 0;
        mSelectionRect.current[3] = 704;
        iChangeMain(0);
    }
    mMenuChangeTime = gSystemTick[0] + 1;
}

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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

    base = EGSDisplayPacketAreaMalloc(MENU_PACKET_BYTES);
    MenuGlobal_80114920[0] = base;
    sprintf(name, D_8014255C, gLevelNames[gSysInfo[0]]);
    *(uint32_t *)(base + (MENU_LINES + 0x2a0)) = LevelGetMenuHogHeader();
    OpenHogForStreaming(name, *(SfHogSectorHeaderView **)(base + (MENU_LINES + 0x2a0)));
    StreamHogBlock(D_8014256C, (SfAddress)(base + MENU_STREAM), 0x17000, -1, (SfAddress)iMenuTextFinallyHere);
    *(int32_t *)(base + (MENU_SPRITES + 0x540)) = 0;
    TextSpriteInitialize(base + MENU_FIRST_FONT, MENU_FIRST_GLYPHS);
    TextSpriteInitialize(base + MENU_BODY_FONT, MENU_BODY_GLYPHS);
    TextSpriteInitialize(base + MENU_LAST_FONT, MENU_LAST_GLYPHS);
    TextActivateAllWindows(0);
    MenuGlobal_8014AC30 = TextAddWindow(-0x8C, -0x5B, 0xA5, 0xA8);
    MenuGlobal_8014AC34 = TextAddWindow(MENU_LEFT, 0xC, MENU_WIDTH, 0x64);
    MenuGlobal_8014AC3C = TextAddWindow(0x2C, -0x50, 0x6D, 0x46);
    MenuGlobal_8014AC38 = TextAddWindow(-0x8C, 0x50, 0xA5, 0xA);
    TextSetWindowColor(MenuGlobal_8014AC30, 0x6E, 0x82, 0xC8);
    TextSetWindowColor(MenuGlobal_8014AC3C, 0x6E, 0x82, 0xC8);
    TextSetWindowColor(MenuGlobal_8014AC34, 0x6E, 0x82, 0xC8);
    TextSetWindowJustification(MenuGlobal_8014AC34, 0);
    TextSetWindowMini(MenuGlobal_8014AC3C, 1);
    TextSetWindowJustification(MenuGlobal_8014AC38, 0);
    lines = (LineF *)(base + MENU_LINES);
    i = 0;
    ya = 0xA;
    yb = 0x15;
    for (; i < 6; i++) {
        for (j = 0; j < 4; j++) {
            int32_t xy0 = ((j & 2) ? (MENU_LEFT + MENU_WIDTH) : MENU_LEFT) | ((j & 2) ? yb << 16 : ya << 16);
            int32_t xy1 = ((j & 1) ? (MENU_LEFT + MENU_WIDTH) : MENU_LEFT) | (!(j & 1) ? yb << 16 : ya << 16);
            EGSDisplayBuildLineF(lines[j + i * 4].b, 0xC8826E, xy0, xy1);
        }
        ya += 0x10;
        yb += 0x10;
    }
    DrawSync(0);
    StoreImage(D_80142188, base + (MENU_SPRITES + 0x564));
    plasma = (Plasma *)(base + (MENU_SPRITES + 0x964));
    PlasmaInitPalette(4, movieCdErrorText);
    PlasmaInit((uint8_t *)plasma, 0x10, 0x40, 0x1A);
    poly = (struct Poly *)(base + (MENU_LINES + 0x240));
    ((Plasma *)(base + (MENU_SPRITES + 0x964)))->b4 = 8;
    ((Plasma *)(base + (MENU_SPRITES + 0x964)))->b6 = 4;
    ((Plasma *)(base + (MENU_SPRITES + 0x964)))->b5 = 0x20;
    ((Plasma *)(base + (MENU_SPRITES + 0x964)))->b7 = 0x20;
    plasma->mode |= 2;
    ((Plasma *)(base + (MENU_SPRITES + 0x964)))->speed = 0xFEB;
    func_800C2350((uint8_t *)plasma, (uint8_t *)poly, 1, 1);
    *(uint32_t *)&poly->c0 = 0x2C604040;
    poly->h6 = 1;
    poly->code |= 2;
    poly->h4 = 2;
    EGSDisplayAddPoly((uint8_t *)gTextCamera, (uint8_t *)poly);
}

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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
    for (p = base + MENU_POLYS; p < base + (MENU_POLYS + 0x5a0); p += 0x30)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + (MENU_POLYS + 0x5a0); p < base + (MENU_POLYS + 0xb40); p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + (MENU_POLYS + 0xb40); p < base + (MENU_POLYS + 0xe70); p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + (MENU_POLYS + 0xe70); p < base + MENU_LINES; p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    for (p = base + MENU_LINES; p < base + (MENU_LINES + 0x240); p += 0x18)
        EGSDisplayDeletePoly(cam, p);
    EGSDisplayDeletePoly(cam, base + (MENU_LINES + 0x240));
    for (p = base + (MENU_SPRITES + 0x544); p < base + (MENU_SPRITES + 0x564); p += 0x20)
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
    LoadImage(D_80142188, base + (MENU_SPRITES + 0x564));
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

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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
        plasma = MenuGlobal_80114920 + (MENU_SPRITES + 0x964);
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

/* US counterpart in src/recovered/overlay_sweep_round14.c. */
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
    struct SF2Font16 *font = (struct SF2Font16 *)(MenuGlobal_80114920 + MENU_BODY_FONT);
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
