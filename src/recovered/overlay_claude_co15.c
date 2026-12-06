#include "sf/recovered.h"

/* Claude overlay matcher round co15: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_01AC0: Title mode switch: runs the current mode's exit callback from the 32-byte mode table, stores the new mode, then for the multiplayer mode (8) resets the multiplayer setup (clears flag 0x100 of both player records, zeroes both current items, positions 1, mode counters 2/3) and otherwise sets the new-menu flag and clears the current item; mode 0 also clears the selection state, before removing the windows. */
void title_01AC0(int32_t mode)
{
    struct TitleModeDef { void (*exit)(void); uint8_t pad[28]; };
    struct MpGame { uint8_t pad00[8]; uint32_t flags; uint8_t pad0c[0x38]; };
    struct Selection { int32_t a; int32_t b; };
    extern int32_t mTitleMode;
    extern struct TitleModeDef D_80156C10[];
    extern int32_t mNewMenu;
    extern int32_t D_80156BE4[];
    extern int32_t mMpPositions[];
    extern struct MpGame gMpGameInfo[];
    extern int32_t D_80157004;
    extern int32_t mTitleMpMode;
    extern int32_t D_80157008;
    extern struct Selection mTitleSelection[];
    extern int32_t D_801584D8, D_801584DC, D_801584E0, D_801584E4;
    extern int32_t D_801584F8, D_801584FC, D_80158500, D_80158504;
    extern void iRemoveWindows(void);
    auto inline void clearMp(struct MpGame *g);
    auto inline void clearMp(struct MpGame *g) { g->flags &= ~0x100; }
    auto inline void clear2(int32_t *a, int32_t *b);
    auto inline void clear2(int32_t *a, int32_t *b) { *b = 0; *a = 0; }
    int32_t i;
    int32_t j;

    if (D_80156C10[mTitleMode].exit)
        D_80156C10[mTitleMode].exit();
    mTitleMode = mode;
    if (mode != 8) {
        mNewMenu = 1;
        D_80156BE4[0] = 0;
    } else {
        D_80157004 = 2;
        mTitleMpMode = 0;
        D_80157008 = 3;
        for (i = 0; i < 2; i++) {
            clearMp(&gMpGameInfo[i]);
            D_80156BE4[i] = 0;
            mMpPositions[i] = 1;
        }
        mNewMenu = 7;
    }
    if (mode == 0) {
        D_801584E4 = 0;
        D_801584E0 = 0;
        D_801584DC = 0;
        D_801584D8 = 0;
        D_80158504 = 0;
        D_80158500 = 0;
        D_801584FC = 0;
        D_801584F8 = 0;
        for (j = 0; j < 6; j++) {
            clear2(&mTitleSelection[j].a, &mTitleSelection[j].b);
        }
    }
    iRemoveWindows();
}

/* title_052D8: Namer letter change: reads pad 0; with the up/down buttons (bits 14/12) steps the current filename letter through the 37-character set by the requested distance (wrapping) and replaces its text, otherwise wraps the requested item to 0..7 and makes it current; then re-places the text rectangle on the current item. */
void title_052D8(int32_t item)
{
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
    struct Pad { uint8_t pad[4]; uint16_t buttons; };
    extern int32_t D_80156BE4[];
    extern int32_t *D_80156B68;
    extern char mFilenameLetters[][4];
    extern char D_8014BFE4[];
    extern void EGSDeviceControllerRead(struct Pad **pad, int32_t port);
    extern int32_t TextReplaceString(int32_t text, char *s);
    extern void iSetTextRect(int32_t a, int32_t *text, int32_t b);
    struct Pad *pad;
    uint32_t pressed;
    int32_t delta, i, c;

    EGSDeviceControllerRead(&pad, 0);
    pressed = pad->buttons;
    if (BitArrayTest(&pressed, 14) || BitArrayTest(&pressed, 12)) {
        delta = item - D_80156BE4[0];
        c = mFilenameLetters[D_80156BE4[0]][1];
        for (i = 0; i < 37; i++) {
            if (c == D_8014BFE4[i]) {
                c = i;
                break;
            }
        }
        if (i >= 37)
            c = 37;
        c -= delta;
        while (c < 0)
            c += 37;
        while (c >= 37)
            c -= 37;
        mFilenameLetters[D_80156BE4[0]][1] = D_8014BFE4[c];
        D_80156B68[D_80156BE4[0]] = TextReplaceString(D_80156B68[D_80156BE4[0]], mFilenameLetters[D_80156BE4[0]]);
    } else {
        while (item >= 8)
            item -= 8;
        while (item < 0)
            item += 8;
        D_80156BE4[0] = item;
    }
    iSetTextRect(0, D_80156B68, D_80156BE4[0]);
}

/* title_0555C: Chooser setup: unless the card state or file count is set, rereads the card directory; for operations 2..4 builds the title item list - the header text (load vs save), one item per used file slot (bit array) with its name and text slot, a 'new file' item when saving and enough blocks are free, and the exit item - and stores the item count; otherwise clears the count and pops the title mode. */
void title_0555C(void)
{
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
    struct TitleItem { int32_t type; char **str; int32_t *text; };
    extern uint8_t *mData;
    extern uint32_t D_80157378;
    extern uint8_t D_80157372;
    extern uint8_t mSettingsExist;
    extern uint8_t D_80157370;
    struct TitleMenu { struct TitleItem item[22]; int32_t count; };
    extern struct TitleMenu D_80156B6C;
    extern char *D_801587EC[];
    extern char *D_801587F0[];
    extern char *D_801587F4[];
    extern char *D_80158684[];
    extern char *D_801566BC[];
    extern void func_8014F5EC(void);
    extern uint32_t iOperationNext(void);
    extern void iTitlePopMode(void);
    uint32_t op;
    uint32_t i;
    int32_t n;
    int32_t reserve;

    if (*(int32_t *)(mData + 0x9A7C) == 0 && D_80157378 == 0)
        func_8014F5EC();
    op = iOperationNext();
    switch (op) {
    case 2:
    case 3:
    case 4:
        if (op == 2)
            D_80156B6C.item[0].str = D_801587EC;
        else
            D_80156B6C.item[0].str = D_801587F0;
        n = 1;
        for (i = 0; i < D_80157378; i++) {
            if (BitArrayTest((uint32_t *)&D_80157372, i)) {
                D_80156B6C.item[n].type = 0;
                D_80156B6C.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
                D_80156B6C.item[n].str = &D_801566BC[i];
                n++;
            }
        }
        reserve = 2;
        if (!mSettingsExist)
            reserve = 3;
        if (op != 2 && D_80157370 <= 15 - reserve) {
            D_80156B6C.item[n].str = D_801587F4;
            D_80156B6C.item[n].type = 0;
            D_80156B6C.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
            n++;
        }
        D_80156B6C.item[n].str = D_80158684;
        D_80156B6C.item[n].type = 0;
        D_80156B6C.item[n].text = (int32_t *)(mData + 0x8020 + n * 4);
        D_80156B6C.count = n + 1;
        break;
    default:
        D_80156B6C.count = 0;
        iTitlePopMode();
        break;
    }
}

/* title_03E84: Memory-card completion handler: polls MemCardSync; on an error result pops back (title_03AB0) depending on the title mode and operation depth; on completion pops the title mode for a finished query, then per card command handles the directory read (state 6 / restart / error), the file read (reloading the file list and settings), the write (failure callback) and the remaining commands through iCardCheckError. */
void title_03E84(void)
{
    extern uint8_t *mData;
    extern int32_t mTitleMode;
    extern int32_t mQueryType;
    extern uint8_t mSettingsExist;
    extern void (*mCardFailedCallback)(void);
    extern int32_t MemCardSync(int32_t mode, uint32_t *cmd, int32_t *result);
    extern uint32_t iOperationPop(void);
    extern void title_03AB0(uint32_t op);
    extern void iTitleRestart(void);
    extern int32_t iCardCheckError(int32_t err);
    extern void iTitlePopMode(void);
    extern void func_8014F5EC(void);
    extern void iLoadSettings(int32_t a);
    extern void func_801430A8(void);
    extern void iOperationFlush(void);
    uint32_t cmd;
    int32_t result;
    int32_t state;

    switch (MemCardSync(1, &cmd, &result)) {
    case 0:
        break;
    case -1:
        if (mTitleMode == 1 && mQueryType != 4)
            break;
        if (mTitleMode != 4 && mTitleMode != 7
            && *(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)) {
            *(int32_t *)(mData + 0x9A80) = 0;
            title_03AB0(iOperationPop());
        } else
            title_03AB0(0);
        break;
    case 1:
        if (mTitleMode == 1 && mQueryType == 4
            && !(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52)))
            iTitlePopMode();
        switch (cmd) {
        case 1:
            if (result == 3) {
                *(int32_t *)(mData + 0x9A7C) = 6;
                title_03AB0(1);
            } else if (result == 1) {
                if (*(int32_t *)(mData + 0x9A7C) != 1) {
                    *(int32_t *)(mData + 0x9A7C) = 1;
                    iTitleRestart();
                }
            } else {
                state = *(int32_t *)(mData + 0x9A7C);
                if (state == 0)
                    iCardCheckError(result);
                else if (state == 6)
                    title_03AB0(1);
            }
            break;
        case 2:
            if (result == 3 || iCardCheckError(result)) {
                if (*(int32_t *)(mData + 0x9A7C) == 6) {
                    func_8014F5EC();
                    if (mSettingsExist && mTitleMode == 0)
                        iLoadSettings(1);
                    func_801430A8();
                }
            }
            break;
        case 3:
            if (*(int32_t *)(mData + 0x9A7C) == 6)
                mCardFailedCallback = iOperationFlush;
        case 4:
            iCardCheckError(result);
            break;
        }
        break;
    }
}
