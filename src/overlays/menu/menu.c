#include "sf/recovered.h"

void MenuFunction_00458(void)
{
    extern void MenuCallee_8008D7A0(uint32_t mode);
    extern void MenuCallee_8008D4B8(uint32_t mode, uint32_t value);
    extern uint8_t MenuCallee_8008D804(void);
    extern void MenuCallee_8008DF60(void);
    MenuCallee_8008D7A0(1);
    MenuCallee_8008D4B8(1, 23);
    if (MenuCallee_8008D804())
        MenuCallee_8008DF60();
}

uint32_t sf_func_801425F0(void) {
    extern uint32_t *gObjectives;
    uint32_t shown;

    shown = gObjectives[4];
    shown &= ~(gObjectives[1] | gObjectives[2]);
    return shown;
}

int32_t MenuFunction_004C8(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 177 - 62;
    int32_t y = input[2] / -193 - 25;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_0052C(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 59 + 24;
    int32_t y = input[2] / -60 - 43;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_00590(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 365 + 11;
    int32_t y = input[2] / -443 - 9;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_005F4(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 324 + 9;
    int32_t y = input[2] / -376 - 9;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t iAirbasexGetMapPosition(const int32_t *input, uint32_t *output)
{
    int32_t x;
    int32_t y;
    if (input[0] >= 2201 && input[0] < 5600
        && (uint32_t)(input[2] + 3599) < 3599) {
        x = input[0] / 107 - 88;
        y = input[2] / -147 + 56;
    } else {
        x = input[0] / 105 - 3;
        y = input[2] / -126 - 16;
    }
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_00738(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 93 + 8;
    int32_t y = input[2] / -112 - 39;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_0079C(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 88 + 103;
    int32_t y = input[2] / -107 - 45;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_007FC(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 413 + 7;
    int32_t y = input[2] / -374 - 44;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_00860(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 277 + 52;
    int32_t y = input[2] / -331 - 54;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_008C0(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 265 + 4;
    int32_t y = input[2] / -318 + 4;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_00920(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 564 - 55;
    int32_t y = input[2] / -332 + 8;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_00980(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 87 - 47;
    int32_t y = input[2] / -113 + 1;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_009E0(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 90 - 44;
    int32_t y = input[2] / -102;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_00A44(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 56 - 63;
    int32_t y = input[2] / -68 - 80;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_00AA8(const int32_t *input, uint32_t *output)
{
    int32_t x = input[0] / 84 - 26;
    int32_t y = input[2] / -102 - 32;
    *output = ((uint32_t)x & 0xFFFF) | ((uint32_t)y << 16);
    return 1;
}

int32_t MenuFunction_00B0C(void)
{
    extern SfAddress menuState_8012A574;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012A574;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    if ((uint32_t)(values.word[0] - 0x899) < 0xD47 &&
        (uint32_t)(values.word[2] + 0xE0F) < 0xE0F) {
        return 2;
    }
    return 1;
}

int32_t MenuFunction_00B80(void)
{
    extern SfAddress menuState_8012A574;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012A574;
    SfAddress bits = state[4];
    int32_t bit = 0x24;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    uint32_t word;
    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    word = ((const uint32_t *)(uintptr_t)bits)[word_index];
    return (word & mask) ? 2 : 1;
}

int32_t MenuFunction_00BE4(void)
{
    extern SfAddress menuContext_8012A654;
    extern int32_t MenuFunction_00B80(void);
    SfAddress context = menuContext_8012A654;
    int32_t mode = *(int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)context + 0x1A0);
    if (mode < 6) {
        return MenuFunction_00B80();
    }
    if (mode < 9) {
        return 2;
    }
    if (mode >= 19) {
        return MenuFunction_00B80();
    }
    if (mode >= 17) {
        return 2;
    }
    return MenuFunction_00B80();
}

int32_t MenuFunction_00C44(void)
{
    extern SfAddress menuState_8011F570;
    extern int32_t MenuCallee_80142CD0(void);
    SfAddress state = menuState_8011F570;
    if (state != 0 && (*(uint32_t *)(uintptr_t)(state + 4) & 1) != 0) {
        return MenuCallee_80142CD0();
    }
    return 0;
}

/* iDrawInstructions: Instruction line: when the requested pair differs from the one shown, records it, removes the instruction window's string (slowly for 10 = none, else at once), and unless 10 builds the line (text[which] or text[which] / text[detail] through D_801423F0), sets justification and colour, adds it with noise and moves line 9 to (0x60, 0x58). The constant 10 in the window-removal test takes $v1 in retail; a local register hint (register ... __asm__("$3")) reproduces that allocation and emits no extra code (same documented technique as SF3's iDrawInstructions, da2116a). */
void iDrawInstructions(int32_t which, int32_t detail)
{
    extern int32_t MenuGlobal_8014B0D8[];
    extern int32_t MenuGlobal_8014B0DC;
    extern int32_t MenuGlobal_8014AC38;
    extern uint8_t *MenuGlobal_80114920;
    extern char *D_8014B5CC[];
    extern char D_801423F0[];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, void *font);
    extern void TextStringMakeNoise(int32_t string, int32_t noise);
    extern int32_t TextStringLength(int32_t string, int32_t mode);
    extern void TextMoveString(int32_t string, int32_t x, int32_t y);
    int32_t *last = MenuGlobal_8014B0D8;
    char text[40];
    int32_t string;
    void *font;
    char *name;

    if (*last == which && MenuGlobal_8014B0DC == detail)
        return;
    *last = which;
    MenuGlobal_8014B0DC = detail;
    if (MenuGlobal_8014AC38 != -1) {
        register int32_t none __asm__("$3") = 10;
        if (which == none)
            TextRemoveWindow(MenuGlobal_8014AC38);
        else
            TextRemoveWindowNow(MenuGlobal_8014AC38);
    }
    if (which == 10)
        return;
    name = D_8014B5CC[which];
    if (detail != 10)
        sprintf(text, D_801423F0, name, D_8014B5CC[detail]);
    else
        strcpy(text, name);
    font = MenuGlobal_80114920 + 0x4b48;
    TextSetWindowJustification(MenuGlobal_8014AC38, 0);
    TextSetWindowColor(MenuGlobal_8014AC38, 130, 160, 200);
    string = TextAddString(MenuGlobal_8014AC38, text, -1, font);
    TextStringMakeNoise(string, 1);
    TextStringLength(string, 1);
    if (which == 9)
        TextMoveString(string, 0x60, 0x58);
}

/* MENU overlay routines (agent ovl-b), round 4. Names are SYPHON.MAP names;
 * the rectangle view type and field names are authored. */
void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h)
{
    extern struct SF2SelectionRect {
        int16_t target[4];
        int16_t current[4];
        int16_t step[4];
    } mSelectionRect;
    int32_t dx, dy, dw, dh;
    *(int32_t *)&mSelectionRect.target[0] = ((x << 6) & 0xffff) | (y << 22);
    *(int32_t *)&mSelectionRect.target[2] = ((w << 6) & 0xffff) | (h << 22);
    dx = mSelectionRect.target[0] - mSelectionRect.current[0];
    dy = mSelectionRect.target[1] - mSelectionRect.current[1];
    dw = mSelectionRect.target[2] - mSelectionRect.current[2];
    dh = mSelectionRect.target[3] - mSelectionRect.current[3];
    mSelectionRect.step[0] = dx / 4;
    mSelectionRect.step[1] = dy / 4;
    mSelectionRect.step[2] = dw / 4;
    mSelectionRect.step[3] = dh / 4;
}

void MenuFunction_00EEC(const int16_t *rect)
{
    extern void MenuCallee_80142F4C(int32_t left, int32_t top,
                                    int32_t right, int32_t bottom);
    MenuCallee_80142F4C(rect[0] - 3, rect[1] - 4,
                        rect[2] + 6, rect[3] + 8);
}

void iMenuSetupTextPointers(int32_t count, char **entries, char *cursor) {
    while (count-- > 0) {
        *entries = cursor;
        if (cursor[2] != '*') {
            char ch; int32_t marker = '*';
            cursor++;
            do { ch = cursor[2]; cursor++; } while (ch != marker);
            cursor--;
        }
        *cursor = 0;
        cursor += 5;
        entries++;
    }
}

/* Bulk sweep round 10: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iMenuSetMenu: Switches the active menu: calls the leave and enter hooks, rebuilds the menu text window and strings, and updates the interface mode and menu music. */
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
    MenuGlobal_80114920[0x1D958] = 0x96;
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

void iMenuPushMenu(int32_t mode)
{
    extern uint8_t mPrevMenuDepth;
    extern struct SF2MenuModeEntry {
        uint8_t mode;
        uint8_t item;
    } mPrevMenuModes[];
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern void iMenuSetMenu(int32_t mode);
    int32_t i;
    while (mPrevMenuDepth >= 10) {
        for (i = 0; i < 10; i++) {
            mPrevMenuModes[i].mode = mPrevMenuModes[i + 1].mode;
            mPrevMenuModes[i].item = mPrevMenuModes[i + 1].item;
        }
        mPrevMenuDepth--;
    }
    mPrevMenuModes[mPrevMenuDepth].mode = mMenuMode;
    mPrevMenuModes[mPrevMenuDepth].item = mCurItem;
    mPrevMenuDepth++;
    iMenuSetMenu(mode);
}

/* iMenuPopMenu: Pops the menu stack: if not empty, restores the previous menu and its current item and, outside menu mode, calls the menu's change handler with that item. */
void iMenuPopMenu(void)
{
    struct MenuStack { uint8_t menu; uint8_t item; };
    extern uint8_t D_8014AEF8;
    extern struct MenuStack D_8014B388[];
    extern int32_t mCurItem;
    extern int32_t mMenuMode;
    extern void (*D_8014AF14)(int32_t item);
    extern void func_801425A8(void);
    extern void iMenuSetMenu(int32_t menu);

    func_801425A8();
    if (D_8014AEF8 != 0) {
        D_8014AEF8--;
        iMenuSetMenu(D_8014B388[D_8014AEF8].menu);
        mCurItem = D_8014B388[D_8014AEF8].item;
        if (mMenuMode == 0)
            D_8014AF14(mCurItem);
    }
}
