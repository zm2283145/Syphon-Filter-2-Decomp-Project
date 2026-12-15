#include "sf/recovered.h"

void MenuFunction_01418(int32_t enabled)
{
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_8008DF60(void);
    extern void MenuCallee_800609A8(int32_t first, int32_t second);
    extern void MenuCallee_8002BDC0(int32_t option);
    extern uint16_t MenuGlobal_80120906;
    extern uint8_t MenuGlobal_8011F624;
    if (enabled) {
        MenuCallee_8014A1AC();
        MenuCallee_8008DF60();
        MenuCallee_800609A8(0, 0);
        MenuGlobal_80120906 &= ~1;
        MenuCallee_8002BDC0(5);
    } else if (MenuGlobal_8011F624) {
        MenuCallee_8014A1AC();
    }
}

void MenuFunction_01494(int32_t enabled)
{
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_8008DF60(void);
    extern void MenuCallee_800609A8(uint32_t a, uint32_t b);
    extern void MenuCallee_8002D8D0(void);
    if (enabled) {
        MenuCallee_8014A1AC();
        MenuCallee_8008DF60();
        MenuCallee_800609A8(0, 0);
        MenuCallee_8002D8D0();
    }
}

void MenuFunction_014D4(int32_t enabled)
{
    extern void MenuCallee_800ACF74(void);
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_800609A8(uint32_t a, uint32_t b);
    extern void MenuCallee_8002C8A0(void);
    extern void MenuCallee_8008DF60(void);
    extern void MenuCallee_8002A338(int32_t id, uint32_t a, uint32_t b);
    extern int16_t menuId_8012B02C;
    if (enabled) {
        MenuCallee_800ACF74();
        MenuCallee_8014A1AC();
        MenuCallee_800609A8(0, 0);
        MenuCallee_8002C8A0();
        MenuCallee_8008DF60();
        MenuCallee_8002A338(menuId_8012B02C, 1, 1);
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

void MenuFunction_01634(int32_t index)
{
    extern SfAddress menuPointerTable_8014B4D8[];
    extern void MenuCallee_80143680(SfAddress value);
    MenuCallee_80143680(menuPointerTable_8014B4D8[index]);
}

void iMenuSetOnOffItem(void *item, int32_t on, int32_t selected)
{
    struct SF2MenuEntry12 {
        int32_t value;
        SfAddress text;
        SfAddress *strings;
    } *entry = item;
    extern void TextSetStringIntensity(SfAddress string, int32_t r, int32_t g, int32_t b);
    extern SfAddress TextStringRect(SfAddress string, int32_t flags);
    extern void iSetStandardTargetRect(SfAddress rect);
    if (selected) {
        if (on) {
            TextSetStringIntensity(entry->strings[1], 160, 90, 90);
            TextSetStringIntensity(entry->strings[2], 140, 240, 140);
            iSetStandardTargetRect(TextStringRect(entry->strings[2], 0));
        } else {
            TextSetStringIntensity(entry->strings[1], 240, 140, 140);
            TextSetStringIntensity(entry->strings[2], 90, 160, 90);
            iSetStandardTargetRect(TextStringRect(entry->strings[1], 0));
        }
    } else {
        if (on) {
            TextSetStringIntensity(entry->strings[1], 100, 60, 60);
            TextSetStringIntensity(entry->strings[2], 90, 160, 90);
        } else {
            TextSetStringIntensity(entry->strings[1], 160, 90, 90);
            TextSetStringIntensity(entry->strings[2], 60, 100, 60);
        }
    }
}

/* SF2 retail BIN/MENU.OVL +0x1790 (416 bytes). The January prototype MAP
 * names this iMenuBuildSlider. Its next entry, iMenuSelectSlider, is 416 bytes
 * later; the same boundary is present in SF2 retail. SF1 and SF3 share the
 * slider builder, with small version-specific layout differences. */
void iMenuBuildSlider(void *object, int32_t y, int32_t width, int32_t value)
{
    struct SfMenuLine { uint32_t tag; int16_t z; uint8_t pad06[9]; uint8_t code; uint8_t pad10[8]; };
    struct SfMenuQuad { uint32_t tag; int16_t z; uint8_t pad06[9]; uint8_t code; uint8_t pad10[16]; };
    struct SfMenuBox { struct SfMenuLine lines[2]; struct SfMenuQuad quads[2]; };
    extern void InterfacePlaceQuad(void *quad, void *display, int32_t pos, int32_t w, int32_t h);
    struct SfMenuBox *box = object;
    struct SfMenuQuad *quad = box->quads;
    struct SfMenuLine *line = box->lines;
    void *display = (void *)(uintptr_t)gTextCamera;
    int32_t i = 0;
    int32_t top = y << 16;
    int32_t half = width;
    int32_t xy0;
    int32_t x1;
    int32_t left;
    int32_t bottom;
    int32_t right;

    half /= 2;
    left = (-half - 0x39) & 0xFFFF;
    for (; i < 2; i++, line++) {
        xy0 = ((half - 0x39) & 0xFFFF) | top;
        if (i == 0)
            xy0 = left | top;
        x1 = value - half - 0x39;
        EGSDisplayBuildLineF(line, 0xC8826E, xy0, (x1 & 0xFFFF) | top);
        line->code |= 2;
        line->z = 2;
        EGSDisplayAddPoly(display, line);
    }
    for (i = 0; i < 2; i++, quad++) {
        right = x1 & 0xFFFF;
        bottom = y << 16;
        EGSDisplayBuildPoly4F(quad, 0xC8826E, 0, 0, 0, 0);
        quad->z = i;
        quad->code |= 2;
        EGSDisplayAddPoly(display, quad);
        InterfacePlaceQuad(quad, (void *)(uintptr_t)gTextCamera, right | bottom, i * 2 + 3, i + 1);
    }
}

void iMenuSelectSlider(uint8_t *widget, int32_t selected)
{
    uint32_t color = 0xC8826E;
    uint8_t *primitive;
    if (selected) {
        color = 0xF0B4B4;
    }
    primitive = widget;
    *(uint32_t *)(widget + 0xC) = color | 0x40000000u;
    selected = (selected == 0);
    if (selected) {
        widget[0xF] |= 2;
    } else {
        widget[0xF] &= 0xFD;
    }
    primitive += 0x18;
    *(uint32_t *)(primitive + 0xC) = color | 0x40000000u;
    primitive[0xF] |= 2;
    *(uint32_t *)(widget + 0x5C) = color | 0x28000000u;
    widget[0x3F] |= 2;
    if (selected) {
        widget[0x5F] |= 2;
    } else {
        widget[0x5F] &= 0xFD;
    }
}

void iMenuChangeSlider(uint8_t *widget, int32_t amount)
{
    extern void MenuCallee_80057A98(uint8_t *item, int32_t x, uint32_t value,
                                     int32_t mode, int32_t option);
    int32_t position = *(int16_t *)(widget + 0x10) + amount;
    uint32_t packed = (position & 0xFFFF) | (*(int16_t *)(widget + 0x12) << 16);
    *(int16_t *)(widget + 0x14) = position;
    *(int16_t *)(widget + 0x2C) = position;
    MenuCallee_80057A98(widget + 0x30, 0, packed, 3, 1);
    MenuCallee_80057A98(widget + 0x50, 0, packed, 5, 2);
}

void iMenuDeleteSlider(uint8_t *widget)
{
    extern SfAddress menuDisplay_8011F9C4;
    extern void MenuCallee_800128D8(SfAddress display, uint8_t *item);
    SfAddress display = menuDisplay_8011F9C4;
    uint8_t *item;
    if (*(SfAddress *)(widget + 0)) {
        MenuCallee_800128D8(display, widget);
    }
    item = widget + 0x18;
    if (*(SfAddress *)item) {
        MenuCallee_800128D8(display, item);
    }
    item = widget + 0x30;
    if (*(SfAddress *)item) {
        MenuCallee_800128D8(display, item);
    }
    item = widget + 0x50;
    if (*(SfAddress *)item) {
        MenuCallee_800128D8(display, item);
    }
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

/* The original function and storage names are not yet established. */
void MenuFunction_01BCC(void)
{
    extern uint32_t menuWord_8014AC40;
    extern void MenuCallee_80144890(uint32_t value);
    MenuCallee_80144890(menuWord_8014AC40 + 1);
}

void MenuFunction_01BF4(void)
{
    extern uint32_t menuWord_8011F63C;
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_80013610(void *callback, uint32_t a, uint32_t b);
    extern void MenuCallback_8002D6D8(void);
    menuWord_8011F63C = 1;
    MenuCallee_8014A1AC();
    MenuCallee_80013610((void *)MenuCallback_8002D6D8, 1, 1);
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

void MenuFunction_01D20(void)
{
    extern void MenuCallee_801433C4(uint32_t value);
    extern void MenuCallee_80142F4C(uint32_t a, uint32_t b,
                                    uint32_t c, uint32_t d);
    MenuCallee_801433C4(13);
    MenuCallee_80142F4C(0, 0, 0, 0);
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
