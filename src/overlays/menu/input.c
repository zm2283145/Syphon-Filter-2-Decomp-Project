#include "sf/recovered.h"

#include <stdint.h>

/* MENU.OVL +0x63D0: choose the available/unavailable map-menu state for
 * the current game level. This view contains only the four fields read by
 * this routine; the full table record layout is not established here. */
void menu_063D0(void)
{
    typedef struct {
        int32_t unknown0;
        int32_t unknown4;
        int32_t enabled;
        int32_t (*check)(void);
    } MenuMapEntry;
    extern int16_t gSysInfo;
    extern const MenuMapEntry D_80142280[];
    extern int32_t *D_8014AE04;
    extern int32_t D_8014B624;
    extern int32_t D_8014B628;

    const MenuMapEntry *entry = &D_80142280[gSysInfo];
    int32_t available;

    if (entry->enabled) {
        if (entry->check)
            available = entry->check();
        else
            available = 1;
    } else {
        available = 0;
    }
    if (available)
        D_8014AE04 = &D_8014B624;
    else
        D_8014AE04 = &D_8014B628;
}

/* Bulk sweep round 12: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* menu_0645C: Counts the enabled cheat menu rows from gCheatInfo, adjusts the current item, sets the on/off item and dims the row on hard difficulty. */
void menu_0645C(void)
{
    typedef struct { int32_t **text; uint8_t item[8]; } MenuRow;
    extern int32_t gCheatInfo;
    extern uint8_t gDifficultyHard;
    extern int32_t mCurItem;
    extern int32_t D_8014AF1C;
    extern uint8_t menuEnabled_8011F694;
    extern uint8_t menuItems_8014B1F8[];
    extern MenuRow menuRows_8014B1F4[];
    uint8_t *item = menuItems_8014B1F8;
    int32_t n = 0;

    if (gCheatInfo & 1) {
        n = 1;
        if (mCurItem == 0x15)
            mCurItem = 0;
        item += 12;
    }
    if (gCheatInfo & 2) {
        if (mCurItem == 0x16)
            mCurItem = n;
        n++;
        item += 12;
    }
    if (gCheatInfo & 4) {
        n++;
        iMenuSetOnOffItem(item, menuEnabled_8011F694, 0);
    }
    if (gCheatInfo & 8)
        n++;
    if (gCheatInfo & 0x10)
        n++;
    if (gDifficultyHard)
        TextSetStringIntensity(*menuRows_8014B1F4[D_8014AF1C].text, 0xA0, 0x5A, 0x5A);
    D_8014AF1C = n;
    if (n == 0)
        iSetTargetRect(0, 0, 0, 0);
}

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
    int32_t id = -0x2A;
    int32_t offset = 0;
    MenuGlobal_8014AC44 &= ~0x40;
    do {
        uint8_t *base = (uint8_t *)(uintptr_t)(MenuGlobal_80114920 + 0x5F9C);
        int32_t value = MenuCallee_8008CCB8(index++);
        MenuCallee_801438E0(base + offset, id, 0x80, value);
        id += 0x10;
        offset += 0x70;
    } while (index < 3);
    MenuCallee_801437B4(&MenuGlobal_8014ADA8, MenuCallee_8008CC64(), 0);
}

void iInitializeLevel(void)
{
    typedef struct MenuLevelEntry { SfAddress flag, first, second; } MenuLevelEntry;
    extern MenuLevelEntry MenuTable_8014B288;
    extern uint32_t MenuSource_8014B128;
    extern uint32_t MenuSource_801385D4;
    extern int16_t MenuShort_8012B02C;
    extern int32_t MenuGlobal_8014AC40;
    MenuLevelEntry *entry;
    uint32_t *first;
    uint32_t *second;
    int32_t index;
    entry = &MenuTable_8014B288;
    index = 0;
    second = &MenuSource_8014B128;
    first = &MenuSource_801385D4;
    do {
        entry->flag = 0;
        entry->first = (SfAddress)(uintptr_t)first;
        entry->second = (SfAddress)(uintptr_t)second;
        entry++;
        second++;
        index++;
        first++;
    } while (index < 21);
    MenuGlobal_8014AC40 = MenuShort_8012B02C;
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

void MenuFunction_06848(void)
{
    typedef struct MenuBytePair { uint8_t first, second; } MenuBytePair;
    extern uint8_t MenuGlobal_8014AEF8;
    extern MenuBytePair MenuTable_8014B388[];
    extern uint32_t MenuGlobal_8014AC30;
    extern uint32_t MenuGlobal_80114714;
    extern void MenuCallee_800A4450(int32_t option, int32_t extra);
    extern void MenuCallee_80142DE0(int32_t mode, int32_t count);
    int32_t value = MenuTable_8014B388[MenuGlobal_8014AEF8 - 1].second;
    int32_t option = 0;
    if (value >= 8 && value != 21) {
        option = value < 23;
    }
    MenuGlobal_80114714 = MenuGlobal_8014AC30;
    MenuCallee_800A4450(option, 0);
    MenuCallee_80142DE0(4, 10);
}

void iFlashMapMarkers(void)
{
    struct MapList { int32_t count; uint32_t *items; int32_t pad[2]; };
    extern struct MapList MenuMapLists_80142280[];
    extern uint8_t *MenuGlobal_80114920;
    extern int16_t MenuShort_8012B02C;
    extern int32_t mCurItem;
    extern volatile uint32_t MapMarkerTick_8011F668;
    extern void MenuCallee_80057A98(uint8_t *, int32_t, uint32_t, int32_t, int32_t);
    struct {
        uint32_t colorA;
        uint32_t colorB;
        uint32_t unused[2];
        uint32_t color;
        uint32_t padding;
    } scratch;
    uint8_t *quad = MenuGlobal_80114920 + 0x1d2b4;
    uint32_t *entry;

#define BLEND_MAP_COLOR(sine) do { \
    register int32_t weight __asm__("$7") = ((sine) + 0x1000) >> 5; \
    register int32_t scale __asm__("$2") = 0x100; \
    register int32_t other __asm__("$9"); \
    register uint8_t *colorPtr __asm__("$2"); \
    register uint8_t *out __asm__("$3"); \
    register const uint8_t *right __asm__("$6"); \
    register const uint8_t *left __asm__("$5"); \
    register uint8_t *end __asm__("$8"); \
    __asm__ ("" : "=r"(scale) : "0"(scale)); \
    other = scale - weight; \
    __asm__ ("" : "=r"(weight), "=r"(other) : "0"(weight), "1"(other)); \
    colorPtr = (uint8_t *)&scratch.color; \
    __asm__ ("" : "=r"(colorPtr) : "0"(colorPtr)); \
    out = colorPtr; \
    __asm__ ("" : "=r"(out) : "0"(out)); \
    right = (const uint8_t *)&scratch.colorB; \
    left = (const uint8_t *)&scratch.colorA; \
    end = (uint8_t *)&scratch.color + 3; \
    __asm__ ("" : "=r"(out), "=r"(right), "=r"(left), "=r"(end) \
                : "0"(out), "1"(right), "2"(left), "3"(end)); \
    *((volatile uint8_t *)&scratch.color + 3) = 0; \
    do { \
        register int32_t channel __asm__("$2") = *(const volatile uint8_t *)left; \
        register int32_t product __asm__("$4"); \
        register int32_t otherProduct __asm__("$11"); \
        register int32_t blended __asm__("$2"); \
        __asm__ ("" : "=r"(channel) : "0"(channel)); \
        product = weight * channel; \
        __asm__ ("" : "=r"(product), "=r"(right) : "0"(product), "1"(right) : "memory"); \
        channel = *(const volatile uint8_t *)right; \
        __asm__ ("" : "=r"(channel) : "0"(channel)); \
        otherProduct = other * channel; \
        ++left; \
        blended = (product + otherProduct) >> 8; \
        __asm__ ("" : "=r"(blended) : "0"(blended), "r"(product)); \
        *out++ = (uint8_t)blended; \
        __asm__ ("" : "=r"(right) : "0"(right) : "memory"); \
        ++right; \
    } while ((int32_t)out < (int32_t)end); \
} while (0)

    if (mCurItem >= 0) {
        register uint32_t tick __asm__("$4");
        register int32_t item __asm__("$6");
        register uint32_t opcode __asm__("$3");
        register uint32_t entryMask __asm__("$5");
        scratch.colorA = 0x00a4a45c;
        tick = MapMarkerTick_8011F668;
        scratch.colorB = 0x00c05c00;
        BLEND_MAP_COLOR(rsin((int32_t)(tick << 8)));
        entryMask = 0x3ffff0;
        __asm__ ("" : "=r"(entryMask) : "0"(entryMask));
        opcode = 0x28000000;
        __asm__ ("" : "=r"(opcode) : "0"(opcode) : "memory");
        *(uint32_t *)(quad + 12) = scratch.color | opcode;
        item = mCurItem;
        entry = &MenuMapLists_80142280[MenuShort_8012B02C].items[item];
        if ((*entry & entryMask) != 0x1509c0) {
            register int32_t markerBase __asm__("$5") = 0x1d2f4;
            register int32_t quadOffset __asm__("$2");
            register uint32_t angle __asm__("$4");
            register uint8_t *heap __asm__("$3");
            register uint32_t rgb __asm__("$2");
            __asm__ ("" : "=r"(markerBase) : "0"(markerBase));
            rgb = 0x005c5cff;
            __asm__ ("" : "=r"(rgb) : "0"(rgb));
            scratch.colorA = rgb;
            rgb = 0x0000ffff;
            __asm__ ("" : "=r"(rgb) : "0"(rgb) : "memory");
            scratch.colorB = rgb;
            __asm__ ("" : "=r"(item) : "0"(item) : "memory");
            quadOffset = item * 64 + markerBase;
            __asm__ ("" : "=r"(quadOffset) : "0"(quadOffset));
            angle = MapMarkerTick_8011F668;
            heap = MenuGlobal_80114920;
            angle <<= 8;
            __asm__ ("" : "=r"(angle), "=r"(heap) : "0"(angle), "1"(heap));
            quad = heap + quadOffset;
            BLEND_MAP_COLOR(rsin((int32_t)angle));
            *(uint32_t *)(quad + 12) = scratch.color | 0x28000000;
            if (*(uint32_t *)quad != 0) {
                register uint32_t ticks __asm__("$3") = MapMarkerTick_8011F668;
                register uint32_t encoded __asm__("$2") = *(volatile uint32_t *)entry;
                register int32_t frame __asm__("$7") = (ticks >> 1) & 3;
                register uint32_t x __asm__("$3");
                register uint32_t position __asm__("$6");
                __asm__ ("" : "=r"(encoded), "=r"(frame) : "0"(encoded), "1"(frame));
                x = (uint16_t)((int32_t)(encoded << 18) >> 22);
                __asm__ ("" : "=r"(x) : "0"(x));
                position = x | ((uint32_t)((int32_t)(encoded << 10) >> 24) << 16);
                __asm__ ("" : "=r"(position) : "0"(position));
                if (frame >= 2) {
                    frame = 5 - frame;
                } else {
                    ++frame;
                }
                __asm__ ("" : "=r"(frame) : "0"(frame));
                MenuCallee_80057A98(quad, 0, position, frame, frame);
            }
        }
    } else {
        register uint32_t tick __asm__("$4") = MapMarkerTick_8011F668;
        scratch.colorA = 0x005cffff;
        scratch.colorB = 0x00005cff;
        BLEND_MAP_COLOR(rsin((int32_t)(tick << 8)));
        *(uint32_t *)(quad + 12) = scratch.color | 0x28000000;
    }
#undef BLEND_MAP_COLOR
}

void iCheckForSwappedCD(void)
{
    typedef struct MenuBytePair { uint8_t first, second; } MenuBytePair;
    extern uint8_t MenuGlobal_8014AEF8;
    extern MenuBytePair MenuTable_8014B388[];
    extern int8_t MenuGlobal_8011F608;
    extern void MenuCallee_800A41AC(void);
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_8002C8A0(void);
    extern void MenuCallee_8002A338(int32_t disc, int32_t first, int32_t second);
    int32_t disc = MenuTable_8014B388[MenuGlobal_8014AEF8 - 1].second;
    int32_t selected = 0;
    if (disc >= 8 && disc != 21) {
        selected = disc < 23;
    }
    MenuCallee_800A41AC();
    if (MenuGlobal_8011F608 == selected) {
        MenuCallee_8014A1AC();
        MenuCallee_8002C8A0();
        MenuCallee_8002A338(disc, 1, 1);
    }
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

void MenuFunction_06F4C(uint8_t *object)
{
    extern void MenuCallee_80143784(void *field, uint32_t a,
                                    uint32_t b, uint32_t c);
    MenuCallee_80143784(object + 0x48, 0, 0, 0);
}

/* Claude overlay matcher round co1: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iMenuJoystickHandle: Menu joystick handler: polls pad 0 (and pad 4 in multiplayer) through EGSDeviceControllerRead, handling unplug/replug, edge-detects new presses against the previous buttons, maps START/SELECT to the menu exit, turns d-pad presses into a direction (1 left, 2 right, 3 up, 4 down), dispatches them to the current menu mode's change callback and per-mode handlers (options, query, screen centering, controller page), confirms through the mode's select callback, runs the key-repeat timers and checks the three cheat key sequences. */
void iMenuJoystickHandle(void)
{
    #define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *p_ = (uint32_t *)(ptr); \
        uint32_t *b_ = p_; \
        uint32_t t_ = (uint32_t)p_ & 3; \
        int32_t i_ = (idx); \
        int32_t w_; \
        uint32_t m_; \
        if (t_) { \
            i_ += t_ << 3; \
            b_ = (uint32_t *)((uint32_t)p_ & ~3u); \
        } \
        w_ = i_ >> 5; \
        m_ = 1 << (i_ & 0x1f); \
        (b_[w_] & m_); \
    })
    struct Pad { uint8_t status; uint8_t pad1[3]; uint16_t buttons; };
    struct MenuMode { int32_t unk0; int32_t unk4; void (*select)(void); int32_t unkC; int32_t unk10; int32_t unk14; void (*change)(int32_t item); int32_t unk1C; };
    struct Cheat { uint8_t mode; uint8_t item; uint16_t buttons; };
    extern uint32_t mMenuChangeTime;
    extern uint8_t gMultiPlayerFlag;
    extern int32_t D_8014B114;
    extern uint16_t D_8014B118;
    extern uint16_t D_8014B11A;
    extern uint16_t D_8014B11C;
    extern uint16_t D_8014B11E;
    extern uint16_t D_8014B120;
    extern int32_t D_8014B110;
    extern uint8_t MenuGlobal_8014AEF8;
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern struct MenuMode mMenuModes[];
    extern int16_t gScreenOffset[];
    extern uint16_t POSITION[];
    extern struct Cheat D_8014B0BC[];
    extern uint32_t D_8014B0C8[];
    extern uint32_t gCheatInfo;
    extern void EGSDeviceControllerRead(struct Pad **pad, int32_t port);
    extern void MenuFunction_06F4C(int32_t port);
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_801434C8(void);
    extern int32_t MenuFunction_03648(void);
    extern int32_t MenuFunction_036E4(void);
    extern int32_t iMenuOptionChange(int32_t delta);
    extern void iChangeQuery_menu(int32_t item);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iExecuteMain(void);
    extern void iMenuSetMenu(int32_t menu);
    extern void func_801461A8(uint16_t pressed);
    extern void iChangeBriefing(int32_t item);
    struct Pad *pad;
    uint16_t pressed;
    int32_t dir = 0;
    uint16_t buttons = 0;
    int32_t handled;
    struct MenuMode *mode;
    uint32_t i;
    struct Cheat *cheat;

    if (gSystemTick[0] < mMenuChangeTime)
        return;
    if (gMultiPlayerFlag) {
        EGSDeviceControllerRead(&pad, 4);
        if (pad->status == 0xff) {
            if (D_8014B114 == 0)
                MenuFunction_06F4C(1);
            D_8014B114 |= 2;
        } else if (D_8014B114 & 2) {
            if (pad->buttons != 0) {
                D_8014B114 &= ~2;
                if (D_8014B114 == 0)
                    goto restart;
                MenuFunction_06F4C(0);
            }
        } else
            buttons = pad->buttons;
    }
    EGSDeviceControllerRead(&pad, 0);
    if (pad->status == 0xff) {
        if (D_8014B114 == 0)
            MenuFunction_06F4C(0);
        D_8014B114 |= 1;
    } else if (D_8014B114 & 1) {
        if (pad->buttons != 0) {
            D_8014B114 &= ~1;
            if (D_8014B114 == 0)
                goto restart;
            MenuFunction_06F4C(1);
        }
    }
    if (D_8014B114 != 0)
        return;
    buttons |= pad->buttons;
    if (gSystemTick[0] == mMenuChangeTime) {
        D_8014B118 = buttons;
        return;
    }
    if (!(D_8014B118 & buttons))
        pressed = buttons & ~D_8014B118;
    else
        pressed = 0;
    if (BIT_ARRAY_TEST(&pressed, 11) || (BIT_ARRAY_TEST(&pressed, 4) && !MenuGlobal_8014AEF8)) {
restart:
        MenuCallee_8014A1AC();
        return;
    }
    if (BIT_ARRAY_TEST(&pressed, 14))
        dir = 4;
    if (BIT_ARRAY_TEST(&pressed, 12)) {
        if (dir == 4)
            dir = 0;
        else
            dir = 3;
    }
    if (dir == 0) {
        if (BIT_ARRAY_TEST(&pressed, 15))
            dir = 1;
        if (BIT_ARRAY_TEST(&pressed, 13)) {
            if (dir == 1)
                dir = 0;
            else
                dir = 2;
        }
    }
    if (pressed != 0) {
        handled = 0;
        if (mMenuMode == 10 && (dir == 3 || dir == 4))
            MenuCallee_801434C8();
        mode = &mMenuModes[mMenuMode];
        if (mode->change) {
            if (dir == 4)
                mode->change(mCurItem + 1);
            if (dir == 3)
                mode->change(mCurItem - 1);
        }
        switch (mMenuMode) {
        case 1:
            if (dir == 2)
                handled = MenuFunction_03648();
            if (dir == 1)
                handled = MenuFunction_036E4();
            break;
        case 3:
            if (dir == 2)
                handled = iMenuOptionChange(D_8014B120);
            if (dir == 1)
                handled = iMenuOptionChange(-D_8014B120);
            break;
        case 5:
            if (dir == 2)
                iChangeQuery_menu(mCurItem + 1);
            if (dir == 1)
                iChangeQuery_menu(mCurItem - 1);
            handled = 1;
            break;
        case 11:
            switch (dir) {
            case 0:
                break;
            case 3:
                if (gScreenOffset[1] >= -15) {
                    gScreenOffset[1]--;
                    POSITION[1]--;
                }
                break;
            case 4:
                if (gScreenOffset[1] < 16) {
                    gScreenOffset[1]++;
                    POSITION[1]++;
                }
                break;
            case 1:
                if (gScreenOffset[0] >= -15) {
                    gScreenOffset[0]--;
                    POSITION[0]--;
                }
                break;
            case 2:
                if (gScreenOffset[0] < 16) {
                    gScreenOffset[0]++;
                    POSITION[0]++;
                }
                break;
            }
            if (dir)
                SysPlaySong(5, 2, 0, 0);
        case 4:
        case 7:
        case 10:
        case 13:
            handled = 1;
            break;
        }
        if (!handled) {
            if (mMenuMode == 0) {
                if (dir == 1)
                    iExecuteMain();
            } else if (dir == 2) {
                while (MenuGlobal_8014AEF8)
                    MenuCallee_801434C8();
                if (mMenuMode != 0)
                    iMenuSetMenu(0);
            }
        }
        D_8014B11A = 0;
        if (mMenuMode == 4)
            func_801461A8(pressed);
        else if (dir == 0) {
            if (BIT_ARRAY_TEST(&pressed, 4)) {
                if (mMenuMode == 10)
                    iChangeBriefing(mCurItem - 1);
                else
                    MenuCallee_801434C8();
            } else if (mode->select && BIT_ARRAY_TEST(&pressed, 6)) {
                buttons |= 0x800;
                mode->select();
            }
        }
    }
    if (buttons & 0xf000) {
        if (D_8014B118 != 0 || D_8014B110 == dir) {
            D_8014B118 = buttons;
            if (D_8014B11E < ++D_8014B11A) {
                D_8014B11A = 0;
                if (mMenuMode == 3 && mCurItem >= 4 && mCurItem < 7)
                    D_8014B11C++;
                D_8014B118 &= 0xfff;
            }
            if (D_8014B11C >= 5) {
                if (D_8014B11E != 0) {
                    D_8014B11C = 0;
                    D_8014B11E--;
                } else
                    D_8014B120 = (D_8014B11C >> 4) + 2;
            }
        } else {
            D_8014B118 = buttons;
            D_8014B11A = 0;
            D_8014B11C = 0;
            D_8014B120 = 1;
            D_8014B110 = dir;
            if (mMenuMode == 11)
                D_8014B11E = 1;
            else if (dir == 1 || dir == 2) {
                if (mMenuMode == 3 && mCurItem >= 4 && mCurItem < 7)
                    D_8014B11E = 1;
                else
                    D_8014B11E = 0xffff;
            } else
                D_8014B11E = 6;
        }
    } else {
        D_8014B118 = buttons;
        D_8014B110 = 0;
        D_8014B11C = 0;
    }
    for (i = 0; i < 3; i++) {
        cheat = &D_8014B0BC[i];
        if (mMenuMode == cheat->mode && mCurItem == cheat->item && buttons == cheat->buttons) {
            SysPlaySong(5, 0, 0, 0);
            SysPlaySong(5, 1, 0, 0);
            gCheatInfo |= D_8014B0C8[i];
        }
    }
}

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
    struct SF2Font16 *font = (struct SF2Font16 *)(base + 0x3288);
    struct SF2MenuEntry12 *entry;
    uint32_t i;
    EGSMiscMemcpy(base, base + 0x5f9c, 700);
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
        mSelectionRect.current[0] = 4160;
        mSelectionRect.current[1] = 640;
        mSelectionRect.current[2] = 0;
        mSelectionRect.current[3] = 704;
        iChangeMain(0);
    }
    mMenuChangeTime = gSystemTick[0] + 1;
}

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

void iMenuStart(void)
{
    extern uint16_t MenuGlobal_80120906;
    extern SfAddress MenuGlobal_8011F668;
    extern int32_t MenuGlobal_8014AC30;
    extern int32_t MenuGlobal_8014AC34;
    extern int32_t MenuGlobal_8014AC38;
    extern int32_t MenuGlobal_8014AC3C;
    extern int32_t MenuGlobal_8014B0D8;
    extern int32_t MenuGlobal_8014B0DC;
    extern int32_t MenuGlobal_8014B1B4;
    extern int32_t MenuGlobal_8014AEF4;
    extern int32_t MenuGlobal_8014AC40;
    extern uint8_t MenuGlobal_8014AEF8;
    extern SfAddress MenuGlobal_8014AEE4;
    extern void MenuCallee_80022428(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void MenuCallee_8008D7A0(int32_t value);
    int32_t minus_one;
    int32_t ten;
    SfAddress value;
    MenuGlobal_80120906 = (MenuGlobal_80120906 & ~1) | 0x80;
    MenuCallee_80022428(2, 0, 0, 0);
    MenuCallee_80022428(2, 4, 0, 0);
    MenuCallee_8008D7A0(1);
    minus_one = -1;
    value = MenuGlobal_8011F668;
    ten = 10;
    MenuGlobal_8014AC30 = minus_one;
    MenuGlobal_8014AC34 = minus_one;
    MenuGlobal_8014AC38 = minus_one;
    MenuGlobal_8014AC3C = minus_one;
    MenuGlobal_8014B0D8 = ten;
    MenuGlobal_8014B0DC = ten;
    MenuGlobal_8014B1B4 = minus_one;
    MenuGlobal_8014AEF4 = 0;
    MenuGlobal_8014AC40 = 0;
    MenuGlobal_8014AEF8 = 0;
    MenuGlobal_8014AEE4 = value;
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

void iCreateMultiString(int32_t count, char *buffer, char **locations, ...)
{
    extern char MenuFormat_80142578[];
    extern int32_t MenuCallee_800F045C(char *destination, const char *format, ...);
    SfAddress *args = (SfAddress *)(&locations + 1);
    while (count-- > 0) {
        args++;
        *locations = buffer;
        buffer += MenuCallee_800F045C(buffer, MenuFormat_80142578, (char *)(uintptr_t)args[-1]) + 1;
        locations++;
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
