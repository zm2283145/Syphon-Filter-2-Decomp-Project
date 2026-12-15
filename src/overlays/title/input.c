#include "sf/recovered.h"

void iLeaveQuery(void)
{
}

void iLeaveMp(void)
{
    extern void iLeaveMpMain(int);
    extern void iLeaveMpPlayer(int);
    extern int32_t mMpArenasLoaded;
    extern int32_t mMpPlayersLoaded;
    extern uint8_t *mData;

    iLeaveMpMain(0);
    iLeaveMpPlayer(0);
    iLeaveMpPlayer(1);
    FlushAllStreamRequests();
    mMpArenasLoaded = 0;
    mMpPlayersLoaded = 0;
    InterfaceForceOff(0, 0);
    *(int32_t *)(mData + 0x19CBC) = 0xFEB;
    EGSFileClose((SfAddress *)(mData + 0x1ACC0));
}

void iLeaveLevel(void)
{
    InterfaceForceOff(0, 0);
}

/* TITLE.OVL routines recovered by agent ovl-a (round 2, several ported from the SF3 TITLE/TITLE2 matches); names from SYPHON.MAP unless marked AUTHORED. */
void iLeaveTally(void)
{
    typedef struct { uint8_t unknown_00[20]; uint8_t r, g, b; uint8_t unknown_17[17]; int32_t handle; } SfTallySprite;
    extern uint8_t *mData;
    extern int32_t mMpArenasLoaded;
    extern int32_t mMpPlayersLoaded;
    SfTallySprite *sprite;
    int32_t i;
    int32_t j;
    uint32_t k;

    mMpArenasLoaded = 0;
    mMpPlayersLoaded = 0;
    sprite = (SfTallySprite *)(mData + 0x1E4C4);
    for (i = 0; i < 20; i++) {
        sprite[i].r = sprite[i].g = sprite[i].b = 0;
        if (sprite[i].handle)
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)&sprite[i]);
    }
    for (j = 0; j < 2; j++) {
        sprite = (SfTallySprite *)(mData + (j * 1232 + 0x1E834));
        for (k = 0; k < 28; k++) {
            sprite[k].r = sprite[k].g = sprite[k].b = 0;
            if (sprite[k].handle)
                EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, (uint8_t *)&sprite[k]);
        }
    }
    FlushAllStreamRequests();
    InterfaceForceOff(0, 0);
    *(int32_t *)(mData + 0x19CBC) = 4075;
}

/* Same routine as MENU.OVL iCreateMultiString (overlay_menu_round108.c); the
 * TITLE.OVL copy carries a Title_ prefix because manifest names are unique. */
void Title_iCreateMultiString(int32_t count, char *buffer, char **locations, ...)
{
    extern char titleIndentedStringFormat[];
    extern int32_t sprintf(char *destination, const char *format, ...);
    SfAddress *args = (SfAddress *)(&locations + 1);
    while (count-- > 0) {
        args++;
        *locations = buffer;
        buffer += sprintf(buffer, titleIndentedStringFormat, (char *)(uintptr_t)args[-1]) + 1;
        locations++;
    }
}

/* Claude overlay matcher round co4: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_071D8: Title menu string builder: picks the string-slot cursor and font buffer for the window (title mode, or one of the three multiplayer windows in mode 8), then for each entry builds one to three strings by entry type (plain, on/off or slider pairs via Title_iCreateMultiString, padded labels via sprintf, fixed labels, an eight-string block), adds them to the window, records their tickets, makes them noisy and advances the font cursor; stops when the window is full. */
void title_071D8(int32_t window, int32_t count, struct TitleEntry { int32_t type; char **text; int32_t *strings; } *entry)
{
    struct SF2Font16 { uint32_t word[4]; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern char *D_80158670[4];
    extern char D_8014C070[];
    extern char *D_8015873C;
    extern char *D_80158758;
    extern char *D_80158780;
    extern char *D_801587AC[2];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, struct SF2Font16 *font);
    extern int32_t TextAddStringMulti(int32_t window, int32_t count, char **texts, int32_t flags, struct SF2Font16 *font, int32_t *tickets);
    extern void TextStringMakeNoise(int32_t ticket, int32_t noise);
    extern int32_t TextStringLength(int32_t ticket, int32_t all);
    char buffer[24];
    char *strs[3];
    int32_t *cursor = (int32_t *)-1;
    struct SF2Font16 *font = (struct SF2Font16 *)-1;
    int32_t i;
    int32_t n;

    if (mTitleMode != 8) {
        cursor = (int32_t *)(mData + 0x8020);
        font = (struct SF2Font16 *)(mData + 0x8098);
    } else if (window == ((int32_t *)(mData + 0x8004))[0]) {
        font = (struct SF2Font16 *)(mData + 0x8098);
    } else if (window == ((int32_t *)(mData + 0x8004))[1]) {
        font = (struct SF2Font16 *)(mData + 0x89F8);
    } else if (window == ((int32_t *)(mData + 0x8004))[2]) {
        font = (struct SF2Font16 *)(mData + 0x9218);
    }
    for (i = 0; i < count; i++, entry++) {
        if (mTitleMode == 8)
            cursor = entry->strings;
        strs[0] = *entry->text;
        n = 0;
        switch (entry->type) {
        case 0:
        case 7:
        default:
            if (entry->text != 0)
                n = 1;
            break;
        case 1:
            if (entry->text != 0) {
                n = 3;
                Title_iCreateMultiString(2, buffer, &strs[1], D_80158670[1], D_80158670[0]);
            } else {
                n = 2;
                Title_iCreateMultiString(2, buffer, &strs[0], D_80158670[1], D_80158670[0]);
            }
            break;
        case 2:
            if (entry->text != 0) {
                n = 3;
                Title_iCreateMultiString(2, buffer, &strs[1], D_80158670[3], D_80158670[2]);
            } else {
                n = 2;
                Title_iCreateMultiString(2, buffer, &strs[0], D_80158670[3], D_80158670[2]);
            }
            break;
        case 8:
            sprintf(buffer, D_8014C070, D_8015873C);
            n = 2;
            strs[1] = buffer;
            break;
        case 5:
            strs[0] = 0;
            n = 8;
            break;
        case 3:
            sprintf(buffer, D_8014C070, D_80158758);
            n = 2;
            strs[1] = buffer;
            break;
        case 6:
            n = 2;
            strs[1] = D_80158780;
            break;
        case 4:
            n = 3;
            strs[1] = D_801587AC[0];
            strs[2] = D_801587AC[1];
            break;
        }
        if (n != 0) {
            if (mTitleMode != 8) {
                entry->strings = cursor;
                cursor += n;
            }
            if (n == 1)
                *entry->strings = TextAddString(window, strs[0], -1, font);
            else if (n >= 4)
                TextAddStringMulti(window, n, entry->text, -1, font, entry->strings);
            else
                TextAddStringMulti(window, n, strs, -1, font, entry->strings);
            if (*entry->strings == -1)
                return;
            TextStringMakeNoise(*entry->strings, 1);
            font += TextStringLength(*entry->strings, 1);
        } else if (mTitleMode != 8) {
            entry->strings = 0;
        }
    }
}

/* Claude overlay matcher round co3: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_07570: Title menu (re)build for a selection: picks the first set bit of the selection mask (clearing it from mNewMenu) and its window; in multiplayer mode 8 runs the per-player mode's leave/after/change callbacks around re-filling the window strings, otherwise resets both selections and the 30 string slots, runs the title mode's enter/leave/change callbacks, refills the strings and rebuilds the query windows. */
void title_07570(int32_t mode)
{
    struct TitleMode { int32_t unk0; int32_t unk4; int32_t unk8; void (*change)(); void (*enter)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern uint8_t *mData;
    extern uint32_t mTitleMode;
    extern uint32_t mNewMenu;
    extern int32_t D_80157000[];
    extern struct TitleMode mMpModes[];
    extern struct TitleMode mModes[];
    extern int32_t D_80156BE4[];
    extern int32_t mMpPositions[];
    extern void title_01718(void);
    extern void func_80151228(void);
    extern void func_80152B28(int32_t window, int32_t a, int32_t b);
    extern void iSetSelection(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    struct TitleMode *m;
    struct TitleMode *md;
    int32_t window;
    int32_t text;
    int32_t i;
    int32_t player;

    window = ((int32_t *)(mData + 0x8004))[0];
    if (mTitleMode == 8 && mode == 7) {
        title_01718();
        func_80151228();
    }
    for (i = 0; i < 7; i++) {
        if ((mode >> i) & 1) {
            mode = i;
            window = ((int32_t *)(mData + 0x8004))[mode];
            mNewMenu &= ~(1 << mode);
            break;
        }
    }
    if (mTitleMode == 8) {
        m = &mMpModes[D_80157000[mode]];
        text = m->unk4;
        TextRemoveWindowNow(window);
        player = mode - 1;
        if (m->leave)
            m->leave(player);
        func_80152B28(window, m->unk0, text);
        if (m->after)
            m->after(player);
        if (mode == 0) {
            for (i = 0; i < 2; i++)
                if (mMpPositions[i] == 0)
                    m->change(i, D_80156BE4[i]);
        } else
            m->change(player, D_80156BE4[player]);
        return;
    }
    md = &mModes[mTitleMode];
    iSetSelection(0, 0, 0, 0, 0);
    iSetSelection(1, 0, 0, 0, 0);
    for (i = 0; i < 30; i++)
        ((int32_t *)(mData + 0x8020))[i] = -1;
    if (md->enter)
        md->enter();
    window = ((int32_t *)(mData + 0x8004))[mode];
    if (window != -1 && md->unk4)
        func_80152B28(window, md->unk0, md->unk4);
    if (md->leave)
        md->leave();
    if (md->change)
        md->change(D_80156BE4[0]);
    title_01718();
}

void iTitleCheat(int32_t mode)
{
    extern uint8_t gDifficultyHard;
    extern volatile uint8_t gCheatAvailableFlag;
    extern uint32_t gCheatModeFlags;
    extern void EGSMenuSetItem(int32_t menu, int32_t item, int32_t a, int32_t b);
    extern void TitleScreenDone(void);
    extern void iTitlePushMode(int32_t mode);

    switch (mode) {
    case 0:
        gDifficultyHard = 1;
        EGSMenuSetItem(5, 6, 0, 0);
        break;
    case 1:
        if (gCheatAvailableFlag) {
            gCheatModeFlags |= 0x18;
            TitleScreenDone();
            iTitlePushMode(9);
        }
        break;
    default:
        break;
    }
}

/* title_078FC: Multiplayer title controller handler for one player: picks the player's mode (shared mode 0 until the player moves to his own column), moves the cursor up/down with wrap-around and column hand-over (mode 0 to the player's own mode when the arena list allows it, modes 2-3 back to the shared column when the other player is there), sends left/right to the mode's adjust handler, passes modes 4-5 to iProgramMpController, and handles the back button (leave or pop the title mode) and the select / last-item buttons. */
void title_078FC(int32_t player, uint32_t pressed)
{
    struct MpMode { int32_t count; void *entries; void (*execute)(); void (*change)(); void (*adjust)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern int32_t mTitleMpMode[];
    extern int32_t TitleCurItem[] __asm__("D_80156BE4");
    extern int32_t mMpPositions[];
    extern struct MpMode mMpModes[];
    extern uint32_t mMpArenasUnlocked[];
    extern uint8_t sf_elevator_door_info_npc;
    extern uint32_t mNewMenu;
    extern uint8_t *mData;
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iProgramMpController(int32_t player, uint32_t pressed);
    extern void iChangeMpGeneric(int32_t player, int32_t count, int32_t value);
    extern void iLeaveMpOptions(int32_t player);
    extern void iTitlePopMode(void);
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    int32_t pos = mMpPositions[player];
    uint32_t mode;
    struct MpMode *m;
    int32_t item;

    if (pos == 0)
        mode = mTitleMpMode[0];
    else
        mode = mTitleMpMode[player + 1];
    m = &mMpModes[mode];
    if (pressed & 0xF000) {
        item = 1000;
        if (BitArrayTest(&pressed, 12))
            item = TitleCurItem[player] - 1;
        else if (BitArrayTest(&pressed, 14))
            item = TitleCurItem[player] + 1;
        if (item != 1000) {
        if (item < 0) {
            switch (mode) {
            case 0:
                m->change(player, 1000);
                if (TitleCurItem[player] == 0 && !BitArrayTest(mMpArenasUnlocked, sf_elevator_door_info_npc))
                    return;
                mMpPositions[player] = 1;
                m = &mMpModes[mTitleMpMode[player + 1]];
                break;
            case 2:
            case 3:
                if (mMpPositions[1 - player]) {
                    mMpPositions[player] = 0;
                    m->change(player, 1000);
                    m = &mMpModes[0];
                }
                break;
            }
            item = m->count - 1;
        } else if (item >= m->count) {
            if (mode == 0) {
                mMpPositions[player] = 1;
                m->change(player, 1000);
                m = &mMpModes[mTitleMpMode[player + 1]];
            } else switch (mode) {
            case 2:
            case 3:
                if (mMpPositions[1 - player]) {
                    mMpPositions[player] = 0;
                    m->change(player, 1000);
                    m = &mMpModes[0];
                }
                break;
            }
            item = 0;
        }
        m->change(player, item);
        } else if (m->adjust) {
            if (BitArrayTest(&pressed, 15))
                m->adjust(player, -1);
            else if (BitArrayTest(&pressed, 13))
                m->adjust(player, 1);
        }
        return;
    }
    if (mode - 4 < 2) {
        iProgramMpController(player, pressed);
        return;
    }
    if (BitArrayTest(&pressed, 4)) {
        SysPlaySong(5, 0, 0, 0);
        if (BitArrayTest(mMpArenasUnlocked, sf_elevator_door_info_npc)) {
            if (pos == 0) {
                if (mode == 0) {
                    mMpPositions[player] = 1;
                    iChangeMpGeneric(player, 0, 0);
                } else {
                    iLeaveMpOptions(player);
                    mTitleMpMode[0] = 0;
                    TitleCurItem[player] = 2;
                    mNewMenu |= 1;
                }
            } else if (mode - 2 < 2) {
                iTitlePopMode();
                EGSFileClose((SfAddress *)(mData + 0x1ACC0));
            } else {
                mTitleMpMode[player + 1] = player + 2;
                TitleCurItem[player] = 4;
                mNewMenu |= 1 << (player + 1);
            }
        }
        return;
    }
    if (BitArrayTest(&pressed, 6)) {
        m->execute(player);
    } else if (BitArrayTest(&pressed, 11)) {
        if (mode - 2 < 2) {
            m->change(player, m->count - 1);
            m->execute(player);
        }
    }
}

void iTitleJoystick(uint32_t titleMode)
{
    typedef struct {
        int32_t count;
        const void *items;
        void (*select)(void);
        void (*change)(int32_t);
        uint32_t other[4];
    } TitleMode;
    typedef struct {
        uint8_t mode;
        uint8_t item;
        uint16_t buttons;
    } TitleCheat;
    typedef struct {
        uint8_t state;
        uint8_t pad0[3];
        uint16_t buttons;
    } TitleController;
    extern int32_t EGSDeviceControllerRead(void *, uint32_t);
    extern void iTitleCheat(int32_t);
    extern void title_078FC(int32_t, uint32_t);
    extern void SysPlaySong(int32_t, int32_t, int32_t, void *);
    extern void iTitlePopMode(void);
    extern volatile TitleMode mModes[];
    extern volatile int32_t mCurItem;
    extern const TitleCheat titleCheats[];
    extern int32_t titlePreviousButtons[];
    extern int32_t titleButtonRepeat[];
    extern const uint32_t titleBackModes[];
    register uint32_t mode __asm__("$19") = titleMode;
    register uint32_t modeOffset __asm__("$3");
    register volatile TitleMode *modes __asm__("$2");
    register volatile TitleMode *active __asm__("$22");
    register int32_t port __asm__("$20");
    const TitleCheat *cheats;
    register uint32_t one __asm__("$21");
    register int32_t *previous __asm__("$18");
    register int32_t repeatOffset __asm__("$23");
    TitleController *controller;
    uint32_t pressed;

#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
#define STACK_BITS(addr) __asm__ ("addiu %0,$sp,20" : "=r"(addr) : "m"(pressed))
#define TITLE_TEST(address_, bit_) ({ \
    register uint32_t word_ __asm__("$2"); \
    word_ = bit_ >> 5; \
    bit_ &= 31; \
    __asm__ ("" : "=r"(word_), "=r"(bit_) : "0"(word_), "1"(bit_)); \
    ((uint32_t *)address_)[word_] & (one << bit_); \
})
#define TITLE_ALIGN(address_, tag_, bit_, index, original) \
    __asm__ (".set\tnoreorder\n\tbeq %3,$0,1f\n\taddiu %1,$0,%5\n\t" \
             "sll %2,%3,3\n\taddiu %1,%2,%5\n\taddiu %2,$0,-4\n\t" \
             "and %0,%4,%2\n1:\n\t.set\treorder" \
             : "=r"(address_), "=&r"(bit_), "=&r"(tmp_) \
             : "r"(tag_), "r"(original), "i"(index), "0"(address_))
#define TITLE_BIT(address_, index) ({ \
    register uint32_t tag_ __asm__("$2"); \
    register int32_t bit_ __asm__("$3"); \
    tag_ = address_ & 3; \
    __asm__ (".set\tnoreorder\n\tbeq %2,$0,1f\n\taddiu %1,$0,%3\n\t" \
             "sll %2,%2,3\n\taddiu %1,%2,%3\n\taddiu %2,$0,-4\n\t" \
             "and %0,%0,%2\n1:\n\t.set\treorder" \
             : "=r"(address_), "=&r"(bit_), "=r"(tag_) \
             : "i"(index), "0"(address_), "2"(tag_)); \
    TITLE_TEST(address_, bit_); \
})
#define TITLE_PAIR(addr_, index, second) ({ \
    register uint32_t address_ __asm__("$6"); \
    register uint32_t tmp_ __asm__("$2"); \
    register uint32_t tag_ __asm__("$5"); \
    register int32_t bit_ __asm__("$3"); \
    uint32_t result_; \
    __asm__ ("move %0,%1\n\tandi %2,%1,3" \
             : "=r"(address_), "=r"(addr_), "=r"(tag_) : "1"(addr_)); \
    TITLE_ALIGN(address_, tag_, bit_, index, addr_); \
    result_ = TITLE_TEST(address_, bit_); \
    if (!result_) { \
        TITLE_ALIGN(addr_, tag_, bit_, second, addr_); \
        result_ = TITLE_TEST(addr_, bit_); \
    } \
    result_; \
})
    BIND(mode);
    modeOffset = mode * sizeof(TitleMode);
    BIND(modeOffset);
    modes = mModes;
    BIND(modes);
    __asm__ ("addu %0,%1,%2" : "=r"(active) : "r"(modeOffset), "r"(modes));
    port = 0;
    BIND(port);
    cheats = titleCheats;
    BIND(cheats);
    one = 1;
    BIND(one);
    previous = titlePreviousButtons;
    BIND(previous);
    repeatOffset = 0;
    BIND(repeatOffset);
    do {
        register int32_t cheat __asm__("$16");
        register uint32_t down __asm__("$17");
        register const TitleCheat *entry __asm__("$4");
        register int32_t *cheatPrevious __asm__("$5");
        register volatile int32_t *cheatItem __asm__("$6");
        register uint32_t edges __asm__("$5");
        register uint32_t last __asm__("$2");
        register uint32_t bitAddress __asm__("$4");
        register uint32_t smallCheat __asm__("$2");
        register int32_t item __asm__("$2");
        EGSDeviceControllerRead(&controller, (port != 0) * 4);
        if (controller->state == 255)
            return;
        cheat = 0;
        down = controller->buttons;
        BIND(cheat);
        BIND(down);
        cheatItem = &mCurItem;
        BIND(cheatItem);
        cheatPrevious = previous;
        BIND(cheatPrevious);
        entry = cheats;
        BIND(entry);
        do {
            if (mode == entry->mode && *cheatItem == entry->item &&
                down == entry->buttons && (uint32_t)*cheatPrevious != down)
                goto foundCheat;
            ++cheat;
            ++entry;
        } while ((uint32_t)cheat < 2);
        BIND(cheat);
        smallCheat = (uint32_t)cheat < 2;
checkCheat:
        BIND(smallCheat);
        if (smallCheat)
            return;
        {
            register uint32_t previousButtons __asm__("$2") = *previous;
            register int32_t *counters __asm__("$2");
            register int32_t *repeat __asm__("$3");
            register int32_t count __asm__("$2");
            BIND(previousButtons);
            if (down != previousButtons)
                goto resetRepeat;
            counters = titleButtonRepeat;
            BIND(counters);
            __asm__ ("addu %0,%1,%2" : "=r"(repeat) : "r"(repeatOffset), "r"(counters));
            count = *repeat;
            BIND(count);
            if ((*repeat = count - 1) == 0) {
                *repeat = 3;
                *previous = 0;
            }
        }
        goto processButtons;
foundCheat:
        *cheatPrevious = down;
        iTitleCheat(cheat);
        smallCheat = (uint32_t)cheat < 2;
        goto checkCheat;
resetRepeat:
        *(int32_t *)((uint8_t *)titleButtonRepeat + repeatOffset) = 10;
processButtons:
        last = *previous;
        __asm__ ("sw %2,0(%1)\n\tnor %0,$0,%0" : "=r"(last)
                 : "r"(previous), "r"(down), "0"(last) : "memory");
        edges = down & last;
        pressed = edges;
        if (!edges)
            goto next;
        if (mode == 8)
            goto multiplayer;
        bitAddress = (uint32_t)&pressed;
        if (active->select && TITLE_BIT(bitAddress, 6)) {
            if (!port || (mode == 0 && !mCurItem))
                goto select;
            if (mode == 10) {
                item = mCurItem;
                BIND(item);
                if (item == (int32_t)one)
                    goto select;
            }
            if (mode == 13) {
select:
                active->select();
                return;
            }
        }
        bitAddress = (uint32_t)&pressed;
        if (active->change) {
            if (TITLE_PAIR(bitAddress, 14, 13))
                active->change(mCurItem + 1);
            STACK_BITS(bitAddress);
            if (TITLE_PAIR(bitAddress, 12, 15))
                active->change(mCurItem - 1);
        }
        {
            register uint32_t address_ __asm__("$4") = (uint32_t)titleBackModes;
            register uint32_t tag_ __asm__("$2");
            register int32_t bit_ __asm__("$3");
            BIND(address_);
            tag_ = address_ & 3;
            __asm__ (".set\tnoreorder\n\tbeq %2,$0,1f\n\tmove %1,%3\n\t"
                     "sll %2,%2,3\n\taddu %1,%1,%2\n\taddiu %2,$0,-4\n\t"
                     "and %0,%0,%2\n1:\n\t.set\treorder"
                     : "=r"(address_), "=&r"(bit_), "=r"(tag_)
                     : "r"(mode), "0"(address_), "2"(tag_));
            if (!TITLE_TEST(address_, bit_))
                goto next;
        }
        STACK_BITS(bitAddress);
        if (!TITLE_BIT(bitAddress, 4))
            goto next;
        SysPlaySong(5, 0, 0, 0);
        ++previous;
        iTitlePopMode();
        goto nextPort;
multiplayer:
        title_078FC(port, edges);
next:
        ++previous;
nextPort:
        ++port;
        repeatOffset += 4;
    } while (port < 2);
#undef TITLE_BIT
#undef TITLE_PAIR
#undef TITLE_ALIGN
#undef TITLE_TEST
#undef STACK_BITS
#undef BIND
}

/* Claude overlay matcher round co12: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_083E0: Title exit: deletes the five title sprites, pops the system state and, for title mode 16 (new game) or 17/18 (continue/load), changes to the start level. */
void title_083E0(void)
{
    struct TitleSprite { uint8_t pad00[0x28]; uint8_t name[4]; };
    extern uint8_t *mData;
    extern int32_t mTitleMode;
    extern int32_t mStartLevel;
    extern int32_t gSaveTimer;
    int32_t i;

    for (i = 0; i < 5; i++) {
        struct TitleSprite *s = (struct TitleSprite *)(mData + 0x9BD8) + i;
        if (s->name)
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, (uint8_t *)s);
    }
    SysStatePop();
    switch (mTitleMode) {
    case 16:
        gSaveTimer = 0;
        SysChangeLevel(mStartLevel, 1, !gMultiPlayerFlag);
        break;
    case 17:
        SysChangeLevel(mStartLevel, !gContinueLevel[0], !gContinueLevel[0]);
        break;
    case 18:
        SysChangeLevel(mStartLevel, !gContinueLevel[0], !gContinueLevel[0]);
        break;
    }
}

void sf_func_80153E24(void) {
    extern int32_t D_80158558;
    extern int32_t D_8015855C;
    extern int32_t D_80158560;
    extern int32_t D_80158564;
    extern int32_t mData;
    extern int32_t mNewMenu;
    extern uint32_t mTitleMode;
    extern void (*D_80156C0C[][8])(void);
    extern void InterfaceAnimate(int32_t);
    extern void TextUpdate(void);
    extern void func_8014CDB8(int32_t);
    extern void func_80153D30(void);
    extern void iTitleStart(void);
    extern void iTitlePushMode(int32_t);
    extern void func_80152EC0(int32_t);
    extern void func_801538C4(uint32_t);
    extern void func_800C26D4(int32_t);
    extern void func_8014F7D4(void);
    extern uint32_t D_8014BD18[];
#define BFT(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; \
    })
    extern uint32_t sysTick __asm__("gSystemTick");
    uint32_t mode;

    mode = mTitleMode;
    InterfaceAnimate(0);
    TextUpdate();
    if (D_80158558 != 0 || D_8015855C != 0) {
        func_8014CDB8(0);
    }
    if (D_80158560 != 0 || D_80158564 != 0) {
        func_8014CDB8(1);
    }
    if (mode >= 0x10) {
        func_80153D30();
        return;
    }
    if (mode == 0xF) {
        if (sysTick < 0x28) {
            iTitleStart();
            iTitlePushMode(3);
            return;
        }
        if (gMultiPlayerFlag == 0) {
            TitleSaveScreen(0);
            return;
        }
        iTitleStart();
        iTitlePushMode(0);
        if (gMultiPlayerFlag != 0) {
            iTitlePushMode(8);
            iTitlePushMode(0xD);
        }
        return;
    }
    if (mNewMenu != 0) {
        func_80152EC0(mNewMenu);
    } else {
        if (D_80156C0C[mode][0] != 0) {
            D_80156C0C[mode][0]();
        }
        if (mode == mTitleMode) {
            func_801538C4(mode);
        }
        if (BFT(D_8014BD18, mode)) {
            func_800C26D4(mData + 0x19CB4);
        }
    }
    if (mTitleMode != 3 && mTitleMode < 0xF) {
        func_8014F7D4();
    }
}

void TitleSaveScreen(uint32_t nextLevel)
{
    extern int32_t mTitleMode;
    extern int32_t mContinueToNextLevel;
    extern void iTitleStart(void);
    extern void iTitlePushMode(int);
    mContinueToNextLevel = nextLevel;
    if (mTitleMode == 15) {
        iTitleStart();
        iTitlePushMode(0);
    }
    iTitlePushMode(2);
    iTitlePushMode(5);
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 9);
}

/* Adapted under MIT from SF3 src/recovered/title2_i_mp_sprite_loader.c at
 * 67cf9aa64707d57b3bf95d2cad9131e72439d966, with independent SF2 retail bindings. */
void iMpSpriteLoader(uint32_t index)
{
    typedef struct { uint32_t *loaded; char *format; char **names; uint32_t base; int32_t count; } SfMpLoad;
    typedef struct { uint8_t id; uint8_t unknown1[0x43]; } SfMpSelect;
    typedef struct { uint8_t r, g, b, cd; } SfTallyColor;
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    inline void BitArraySet(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        bitarray[word] |= mask;
    }
    extern SfMpLoad tallyLoadTable[2];
    extern SfTallyColor tallyTint;
    extern uint8_t *mData;
    extern int16_t POSITION[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t tallyArena;
    extern SfMpSelect tallyPlayer[2];
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureLoad(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureSetSpriteTransparency(uint8_t *sprite, int32_t on);
    char name[32];
    uint8_t *texture[12];
    SfTallyColor color;
    SfMpLoad *load;
    int32_t which;
    int32_t id;
    int32_t count;
    int32_t n;
    int32_t ok;
    int32_t x;
    int32_t y;
    uint8_t *sprite;

    for (which = 0; which != 2; which++) {
        uint32_t base, end;

        load = &tallyLoadTable[which];
        base = load->base;
        end = base + load->count;
        if (index >= base && index < end)
            break;
    }
    if (which != 2) {
        color = tallyTint;
        id = index - load->base;
        BitArraySet(load->loaded, id);
        switch (which) {
        case 0:
            sprite = mData + 0x1e4c4 + id * 44;
            count = 1;
            x = POSITION[0] - 0x35;
            y = POSITION[1] - 0x56;
            break;
        case 1:
            sprite = mData + 0x1e834 + id * 44;
            count = 2;
            x = POSITION[0] - 0x9b;
            y = POSITION[1] - 0x37;
            break;
        }
        texture[0] = mData + 0x1acc4;
        DrawSync(0);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        for (n = 0; n < count; n++) {
            EGSTextureCreateSprite(texture, sprite, x, y, 0, 0);
            sprite[0x14] = color.r;
            sprite[0x15] = color.g;
            sprite[0x16] = color.b;
            EGSTextureSetSpriteTransparency(sprite, 1);
            sprite += 0x4d0;
            x = POSITION[0] + 0x5c;
        }
    } else {
        which = 0;
        id = 0;
        load = &tallyLoadTable[0];
    }
    n = gSystemTick[0] & 1;
    if (!BitArrayTest(mMpArenasLoaded, tallyArena)) {
        which = 0;
        id = tallyArena;
    } else if (!BitArrayTest(mMpPlayersLoaded, tallyPlayer[n].id)) {
        which = 1;
        id = tallyPlayer[n].id;
    } else if (!BitArrayTest(mMpPlayersLoaded, tallyPlayer[1 - n].id)) {
        which = 1;
        id = tallyPlayer[1 - n].id;
    } else if (++id >= load->count) {
        id = 0;
        if (++which == 2)
            which = 0;
    }
    load = &tallyLoadTable[which];
    for (;;) {
        while (id + load->base != index) {
            if (!BitArrayTest(load->loaded, id))
                break;
            if (++id >= load->count) {
                id = 0;
                if (++which == 2)
                    which = 0;
                load = &tallyLoadTable[which];
            }
        }
        if (BitArrayTest(load->loaded, id))
            ok = 0;
        else {
            sprintf(name, load->format, load->names[id]);
            ok = StreamHogBlock(name, (SfAddress)(mData + 0x1acc4), 0x3800, id + load->base, (SfAddress)iMpSpriteLoader);
        }
        if (ok == 0)
            return;
        BitArraySet(load->loaded, id);
    }
}

/* Adapted under MIT from SF3 src/recovered/title2_i_tally_sprite_loader.c at
 * 67cf9aa64707d57b3bf95d2cad9131e72439d966, with independent SF2 retail bindings. */
void iTallySpriteLoader(uint32_t index)
{
    typedef struct { uint32_t *loaded; char *format; char **names; uint32_t base; int32_t count; } SfMpLoad;
    typedef struct { uint8_t id; uint8_t unknown1[0x43]; } SfMpSelect;
    typedef struct { uint8_t r, g, b, cd; } SfTallyColor;
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
    inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bitarray[word] & mask;
    }
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    inline void BitArraySet(uint32_t *bitarray, int32_t index)
    {
        uint32_t tag = (uint32_t)bitarray & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index += tag << 3;
            bitarray = (uint32_t *)((uint32_t)bitarray & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        bitarray[word] |= mask;
    }
    extern SfMpLoad tallyLoadTable[2];
    extern SfTallyColor tallyTint;
    extern uint8_t *mData;
    extern int16_t POSITION[];
    extern uint32_t mMpArenasLoaded[];
    extern uint32_t mMpPlayersLoaded[];
    extern uint8_t tallyArena;
    extern SfMpSelect tallyPlayer[2];
    extern void EGSTextureCreate(void *texture);
    extern void EGSTextureLoad(void *texture);
    extern void EGSTextureCreateSprite(void *texture, uint8_t *sprite, int16_t x, int16_t y, int32_t u, int32_t v);
    extern void EGSTextureSetSpriteTransparency(uint8_t *sprite, int32_t on);
    char name[32];
    uint8_t *texture[12];
    SfTallyColor color;
    SfMpLoad *load;
    int32_t which;
    int32_t id;
    int32_t count;
    int32_t ok;
    int32_t n;
    int32_t x;
    int32_t y;
    uint8_t *sprite;

    for (which = 0; which != 2; which++) {
        uint32_t base, end;

        load = &tallyLoadTable[which];
        base = load->base;
        end = base + load->count;
        if (index >= base && index < end)
            break;
    }
    if (which != 2) {
        color = tallyTint;
        id = index - load->base;
        BitArraySet(load->loaded, id);
        switch (which) {
        case 0:
            sprite = mData + 0x1e4c4 + id * 44;
            count = 1;
            x = POSITION[0] - 0x35;
            y = POSITION[1] - 0x5c;
            break;
        case 1:
            sprite = mData + 0x1e834 + id * 44;
            count = 2;
            x = POSITION[0] - 0x96;
            y = POSITION[1] - 0x41;
            break;
        }
        texture[0] = mData + 0x1acc4;
        DrawSync(0);
        EGSTextureCreate(texture);
        EGSTextureLoad(texture);
        for (n = 0; n < count; n++) {
            EGSTextureCreateSprite(texture, sprite, x, y, 0, 0);
            sprite[0x14] = color.r;
            sprite[0x15] = color.g;
            sprite[0x16] = color.b;
            EGSTextureSetSpriteTransparency(sprite, 1);
            sprite += 0x4d0;
            x = POSITION[0] + 0x57;
        }
    }
    n = gSystemTick[0] & 1;
    if (!BitArrayTest(mMpArenasLoaded, tallyArena)) {
        which = 0;
        id = tallyArena;
    } else if (!BitArrayTest(mMpPlayersLoaded, tallyPlayer[n].id)) {
        which = 1;
        id = tallyPlayer[n].id;
    } else if (!BitArrayTest(mMpPlayersLoaded, tallyPlayer[1 - n].id)) {
        which = 1;
        id = tallyPlayer[1 - n].id;
    } else {
        EGSFileClose((SfAddress *)(mData + 0x1acc0));
        return;
    }
    load = &tallyLoadTable[which];
    for (;;) {
        while (id + load->base != index) {
            if (!BitArrayTest(load->loaded, id))
                break;
            if (++id >= load->count) {
                id = 0;
                if (++which == 2)
                    which = 0;
                load = &tallyLoadTable[which];
            }
        }
        if (BitArrayTest(load->loaded, id))
            ok = 0;
        else {
            sprintf(name, load->format, load->names[id]);
            ok = StreamHogBlock(name, (SfAddress)(mData + 0x1acc4), 0x3800, id + load->base, (SfAddress)iTallySpriteLoader);
        }
        if (ok == 0)
            return;
        BitArraySet(load->loaded, id);
    }
}

/* Claude overlay matcher round co6: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_09278: Multiplayer main-menu back handler for one player: on item 2 sets the shared multiplayer mode to 1, leaves the multiplayer main menu, resets the player's item and flags menu 0 for rebuild. The two local register hints (the item-array base in $3 and the scaled index in $2) reproduce the retail prologue allocation and emit no code. */
void title_09278(int32_t player)
{
    extern int32_t TitleCurItem[] __asm__("D_80156BE4");
    extern int32_t mTitleMpMode[7];
    extern int32_t mNewMenu;
    extern void iLeaveMpMain(void);
    register int32_t *base __asm__("$3") = TitleCurItem;
    register int32_t off __asm__("$2") = player << 2;
    struct Item { int32_t v; } *cur = (struct Item *)((uint8_t *)base + off);

    if (cur->v == 2) {
        mTitleMpMode[0] = 1;
        iLeaveMpMain();
        cur->v = 0;
        mNewMenu |= 1;
    }
}

void iExecuteMpOptions(int player)
{
    extern int32_t mCurItem[];
    extern void iKillCursor(int);
    extern void iTitlePushMode(int);
    extern uint8_t *mData;
    extern int iCardCheckError(int);
    extern uint8_t mSettingsExist;
    extern void *mSettingsFile;
    extern void iQuery(void *, int, int, void (*)(int));
    extern void iSaveSettings(int);

    if (mCurItem[player] == 6) {
        int32_t state;
        iKillCursor(0);
        iKillCursor(1);
        iTitlePushMode(14);
        state = *(int32_t *)(mData + 0x9A7C);
        if (state == 1)
            goto one;
        if (state == 0)
            goto zero;
        if (state == 2)
            goto two;
        goto zero;
one:
        iCardCheckError(1);
        goto done;
two:
        iCardCheckError(2);
        goto done;
zero:
        if (mSettingsExist)
            goto settings;
        iQuery(mSettingsFile, 2, 0, iSaveSettings);
        goto done;
settings:
        iSaveSettings(1);
done:
        ;
    }
}

/* TITLE.OVL iExecuteMpPlayer and iExecuteMpControl (names from the mMpModes
 * table; gMpGameInfo layout as in sf2_main.c). TitleCallee_8014D068 has no
 * SYPHON.MAP name; iStartFirstLevel is ordered by the prototype map. */
void iExecuteMpPlayer(int32_t player)
{
    typedef struct { int32_t value; void *text; int32_t *rectangles; } SfTitleMpEntry;
    typedef struct {
        uint8_t name[5];
        uint8_t pad05[3];
        uint32_t flags0 : 8;
        uint32_t ready : 1;
        uint32_t options : 3;
        uint32_t flags12 : 4;
        uint32_t value : 8;
        uint32_t flags24 : 8;
        uint8_t rest[56];
    } SfMpPlayer;
    typedef struct {
        SfMpPlayer player[2];
        uint8_t arena;
    } SfMpGameInfo;
    extern int32_t mCurItem[2];
    extern int32_t mTitleMpMode[7];
    extern int32_t mNewMenu;
    extern int32_t mStartLevel;
    extern SfMpGameInfo gMpGameInfo;
    extern SfTitleMpEntry mMpPlayerEntries[2][6];
    extern SfAddress mStrings;
    extern void iKillCursor(int32_t cursor);
    extern void iStartFirstLevel(int32_t a);
    extern void TitleCallee_8014D068(void);
    extern int32_t TextReplaceString(int32_t string, uint8_t *text);
    extern void iChangeMpGeneric(int, int, int);
    int32_t cur = mCurItem[player];
    SfMpPlayer *info = &gMpGameInfo.player[player];
    int32_t *text;

    switch (cur) {
    case 4:
        mTitleMpMode[player + 1] = player + 4;
        mCurItem[player] = 0;
        mNewMenu |= 1 << (player + 1);
        break;
    case 5:
        info->ready = 1;
        if (gMpGameInfo.player[1 - player].ready) {
            iKillCursor(0);
            iKillCursor(1);
            mStartLevel = gMpGameInfo.arena + 23;
            iStartFirstLevel(1);
            TitleCallee_8014D068();
        } else {
            text = mMpPlayerEntries[player][5].rectangles;
            *text = TextReplaceString(*text, (uint8_t *)(uintptr_t)(&mStrings)[67]);
            iChangeMpGeneric(player, 5, 0);
        }
        break;
    }
}

void iExecuteMpControl(void)
{
}
