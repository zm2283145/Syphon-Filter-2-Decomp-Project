#include "sf/recovered.h"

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
