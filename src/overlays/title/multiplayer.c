#include "sf/recovered.h"

void iChangeMpGeneric(int player, int item, int setting)
{
    typedef struct TitleMpEntry {
        int32_t value;
        void *text;
        SfAddress *rectangles;
    } TitleMpEntry;
    typedef struct TitleMpMode {
        int32_t count;
        TitleMpEntry *entries;
        uint8_t unknown[24];
    } TitleMpMode;
    extern int32_t mMpPositions[2];
    extern int32_t mTitleMpMode[7];
    extern int32_t mCurItem[2];
    extern TitleMpMode mMpModes[6];
    extern void iSetTextRect(int, SfAddress *, int);
    extern void iSetSelection(int, int, int, int, int);
    int mode;
    TitleMpMode *modeEntry;

    if (mMpPositions[player] == 0)
        mode = mTitleMpMode[0];
    else
        mode = mTitleMpMode[player + 1];
    mCurItem[player] = item;
    modeEntry = &mMpModes[mode];
    if (item != 1000)
        iSetTextRect(player, modeEntry->entries[item].rectangles, setting);
    else
        iSetSelection(player, 0, 0, 0, 0);
}

/* TITLE.OVL routines recovered by agent ovl-a (round 2, several ported from the SF3 TITLE/TITLE2 matches); names from SYPHON.MAP unless marked AUTHORED. */
void iChangeMpMain(int32_t player, int32_t item)
{
    extern int32_t mCurItem[2];
    extern int32_t mMpArenasUnlocked;
    extern uint8_t gMpGameInfo;
    extern void SysPlaySong(int32_t song, int32_t a, int32_t b, int32_t c);
    extern void iChangeMpGeneric(int, int, int);
    SfAddress bits;
    int32_t bit;
    uint32_t tag;
    int32_t word_index;
    uint32_t mask;
    uint32_t word;
    if (mCurItem[player] == 0) {
        bits = (SfAddress)(uintptr_t)&mMpArenasUnlocked;
        bit = (&gMpGameInfo)[136];
        tag = bits & 3;
        if (tag != 0) {
            bit += tag << 3;
            bits &= ~3u;
        }
        word_index = bit >> 5;
        mask = 1u << (bit & 31);
        word = ((const uint32_t *)(uintptr_t)bits)[word_index];
        if (!(word & mask)) {
            SysPlaySong(5, 0, 0, 0);
            return;
        }
    }
    iChangeMpGeneric(player, item, 0);
}

void iChangeMpOptions(int player, int option)
{
    extern uint8_t mpOptionIndex_8012A544;
    extern uint8_t gSplitVertical;
    extern void iChangeMpGeneric(int, int, int);
    switch (option) {
    case 0:
        iChangeMpGeneric(player, 0, (mpOptionIndex_8012A544 & 1) + 1);
        break;
    case 1:
        iChangeMpGeneric(player, 1, gSplitVertical != 0);
        break;
    case 5:
        iChangeMpGeneric(player, 5, (uint8_t)SysSoundGetStereoFlag());
        break;
    default:
        iChangeMpGeneric(player, option, 0);
        break;
    }
}

void iChangeMpPlayer(int player, int option)
{
    typedef struct MpGameInfoView {
        uint8_t unknown_00[8];
        uint32_t flags;
        uint8_t unknown_0c[56];
    } MpGameInfoView;
    typedef struct MpPlayerEntriesView {
        uint8_t unknown_00[28];
        SfAddress *name_setting;
        uint8_t unknown_20[40];
    } MpPlayerEntriesView;
    extern MpGameInfoView gMpGameInfo[2];
    extern MpPlayerEntriesView mMpPlayerEntries[2];
    extern uint8_t *mMpPlayerHStrings[];
    extern SfAddress TextReplaceString(SfAddress, uint8_t *);
    extern void iChangeMpGeneric(int, int, int);
    MpGameInfoView *info = &gMpGameInfo[player];

    if (info->flags & 0x100) {
        SfAddress *slot = mMpPlayerEntries[player].name_setting;
        *slot = TextReplaceString(*slot, mMpPlayerHStrings[0]);
        info->flags &= ~0x100;
    }
    switch (option) {
    case 2:
        iChangeMpGeneric(player, 2, ((info->flags >> 9) & 1) + 1);
        break;
    case 3:
        iChangeMpGeneric(player, 3, ((info->flags >> 10) & 1) + 1);
        break;
    default:
        iChangeMpGeneric(player, option, 0);
        break;
    }
}

void iChangeMpControl(int player, int option)
{
    typedef struct TitleMpEntriesView {
        uint8_t unknown[0x68];
        SfAddress *strings;
    } TitleMpEntriesView;
    typedef struct TitleMpMode {
        int32_t count;
        TitleMpEntriesView *entries;
        uint8_t unknown[24];
    } TitleMpMode;
    extern int32_t mTitleMpMode[7];
    extern TitleMpMode mMpModes[6];
    extern void TextSetStringIntensity(SfAddress, int, int, int);
    extern void iChangeMpGeneric(int, int, int);
    extern void iProgramMpController(int, int);
    TitleMpEntriesView *entries = mMpModes[mTitleMpMode[player + 1]].entries;

    TextSetStringIntensity(entries->strings[1], 110, 130, 200);
    TextSetStringIntensity(entries->strings[2], 110, 130, 200);
    iChangeMpGeneric(player, option, 0);
    iProgramMpController(player, 0);
}

void iModifyMpBool(int32_t *entries, int32_t enabled)
{
    extern void TextSetStringIntensity(int32_t string, int32_t red,
                                       int32_t green, int32_t blue);
    if (enabled) {
        TextSetStringIntensity(entries[0], 0x37, 0x41, 0x64);
        TextSetStringIntensity(entries[1], 0xB4, 0xB4, 0xF0);
    } else {
        TextSetStringIntensity(entries[0], 0xB4, 0xB4, 0xF0);
        TextSetStringIntensity(entries[1], 0x37, 0x41, 0x64);
    }
}

/* iModifyMpMain: January SYPHON.MAP name. Steps the multiplayer arena (wrapping at 20) or the second main option (wrapping at 100), then redraws. */
void iModifyMpMain(int32_t player, int32_t dir)
{


    extern int32_t mCurItem[2];
    extern uint8_t gMpGameInfo[];
    extern void Title2InitializeMpMain_B144(int32_t player);
    extern void iChangeMpGeneric(int, int, int);
    uint8_t *arena;
    int32_t delta;

    delta = -1;
    arena = &gMpGameInfo[136];
    if (dir == 1)
        delta = 1;
    switch (mCurItem[player]) {
    case 0:
        if (*arena + delta < 0) {
            *arena = delta + 20;
        } else {
            *arena += delta;
            if (*arena >= 20)
                *arena = 0;
        }
        break;
    case 1:
        if (gMpGameInfo[137] + delta < 0) {
            gMpGameInfo[137] = 99;
        } else {
            gMpGameInfo[137] += delta;
            if (gMpGameInfo[137] >= 100)
                gMpGameInfo[137] = 0;
        }
        break;
    case 2:
        break;
    }
    Title2InitializeMpMain_B144(player);
    iChangeMpGeneric(player, mCurItem[player], 0);
}

/* iModifyMpOptions: January SYPHON.MAP name. Changes the selected multiplayer option (flags, split direction, three volumes, stereo), then redraws. */
void iModifyMpOptions(int32_t player, int32_t dir)
{


    extern int32_t mCurItem[2];
    extern uint8_t gMpGameInfo[];
    extern uint8_t gSplitVertical;
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void SysSoundSetStereoFlag(int32_t flag);
    extern void iInitializeMpOptions(int32_t player);
    extern void iChangeMpOptions(int32_t player, int32_t option);
    uint8_t *info;
    int32_t delta;

    delta = -1;
    info = &gMpGameInfo[136];
    if (dir == 1)
        delta = 1;
    switch (mCurItem[player]) {
    case 0:
        if (dir == 1)
            info[4] |= 1;
        else
            info[4] &= ~1;
        break;
    case 1:
        if (dir == 1)
            gSplitVertical = 1;
        else
            gSplitVertical = 0;
        break;
    case 2:
        if (info[5] + delta > 0 && info[5] + delta < 128)
            info[5] += delta;
        SysSoundSetMasterVolume(0, info[5]);
        break;
    case 3:
        if (info[6] + delta > 0 && info[6] + delta < 128)
            info[6] += delta;
        SysSoundSetMasterVolume(1, info[6]);
        break;
    case 4:
        if (info[7] + delta > 0 && info[7] + delta < 128)
            info[7] += delta;
        SysSoundSetMasterVolume(2, info[7]);
        break;
    case 5:
        SysSoundSetStereoFlag(dir == 1);
        break;
    }
    iInitializeMpOptions(player);
    iChangeMpOptions(player, mCurItem[player]);
}

/* iModifyMpPlayer: Multiplayer player setup change: steps the selected field of a player left or right - the character model (wrapping 0..27 and skipping models not loaded, then copying the model name), the handicap (in steps of 5 within 1..200) or the two on/off flags - then rebuilds the player and redraws the changed item. */
void iModifyMpPlayer(int32_t player, int32_t dir)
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
    struct MpPlayer { char name[8]; uint32_t model : 8; uint32_t b8 : 1; uint32_t b9 : 1; uint32_t b10 : 1; uint32_t b11 : 5; uint32_t handicap : 8; uint32_t b24 : 8; uint8_t pad0c[0x38]; };
    extern struct MpPlayer gMpGameInfo[];
    extern int32_t D_80156BE4[];
    extern uint32_t D_801565E0[];
    extern char *D_8015655C[];
    extern void iInitializeMpPlayer(int32_t player);
    extern void iChangeMpPlayer(int32_t player, int32_t item);
    struct MpPlayer *p;
    int32_t step, v;

    p = &gMpGameInfo[player];
    step = -1;
    if (dir == 1)
        step = 1;
    switch (D_80156BE4[player]) {
    case 0:
        do {
            if ((int32_t)(p->model + step) < 0) {
                p->model = step + 28;
            } else {
                p->model += step;
                if (p->model >= 28)
                    p->model = 0;
            }
        } while (!BitArrayTest(D_801565E0, p->model));
        strcpy(p->name, D_8015655C[p->model]);
        break;
    case 1:
        step *= 5;
        v = p->handicap + step;
        if (v >= 1 && v <= 200)
            p->handicap += step;
        break;
    case 2:
        if (dir == 1)
            p->b9 = 1;
        else
            p->b9 = 0;
        break;
    case 3:
        if (dir == 1)
            p->b10 = 1;
        else
            p->b10 = 0;
        break;
    }
    iInitializeMpPlayer(player);
    iChangeMpPlayer(player, D_80156BE4[player]);
}

void iModifyMpController(int32_t player, int32_t choice)
{
    extern int32_t mCurItem[2];
    extern void iProgramMpController(int32_t player, int32_t mask);

    if (mCurItem[player] == 8) {
        if (choice == 1) {
            choice = 0x2000;
        } else {
            choice = 0x8000;
        }
        iProgramMpController(player, choice);
    }
}

void iSetupMpMain(void)
{
    typedef struct TitleDataView {
        uint8_t unknown[0x8004];
        int32_t mp_window;
    } TitleDataView;
    extern char *mStrings[];
    extern char mMpScoreString[32], mMpTimeString[32];
    extern TitleDataView *mData;
    char buffer[32];
    int window;

    sprintf(buffer, mStrings[45], 100);
    sprintf(mMpScoreString, mStrings[41], buffer);
    sprintf(buffer, mStrings[46], 100);
    sprintf(mMpTimeString, mStrings[42], buffer);
    window = TextAddWindow(-72, -27, 144, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mData->mp_window = window;
}

void iSetupMpOptions(void)
{
    extern uint8_t *mData;
    extern uint8_t gMpGameInfo;
    extern SfAddress mStrings;
    extern uint8_t mMpSfxString[], mMpMusicString[], mMpVoiceString[];
    extern int32_t sprintf(char *destination, const char *format, ...);
    int32_t window = TextAddWindow(-72, -60, 144, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    (&gMpGameInfo)[141] = SysSoundGetMasterVolume(0);
    (&gMpGameInfo)[142] = SysSoundGetMasterVolume(1);
    (&gMpGameInfo)[143] = SysSoundGetMasterVolume(2);
    sprintf((char *)mMpSfxString, (char *)(uintptr_t)(&mStrings)[54], 100);
    sprintf((char *)mMpMusicString, (char *)(uintptr_t)(&mStrings)[55], 100);
    sprintf((char *)mMpVoiceString, (char *)(uintptr_t)(&mStrings)[56], 100);
}

void iSetupMpPlayer(int32_t index)
{
    extern uint8_t titleMpPlayerEntries[];
    extern void *titleMpPlayerSource;
    extern void titleMpPlayerCopy(void *destination, void *source, int32_t size);

    titleMpPlayerCopy(&titleMpPlayerEntries[index * 20], titleMpPlayerSource, 100);
}

/* TITLE.OVL iInitializeMpMain (SYPHON.MAP), ported from the SF3 TITLE2 match;
 * SF2 relocations decoded from the retail TITLE.OVL bytes. */
void iInitializeMpMain(void)
{
    typedef struct { int32_t value; void *text; int32_t *rectangles; } SfTitleMpEntry;
    extern SfTitleMpEntry mMpMainEntries[];
    extern uint8_t gMpGameInfo[];
    extern uint32_t mMpArenasUnlocked;
    extern char **mMpArenaNames;
    extern char *mMpLockedString;
    extern char *mMpOffString;
    extern char *mStrings[];
    extern char mMpScoreString[32];
    extern char mMpTimeString[32];
    extern int32_t TextReplaceString(int32_t string, char *text);
    uint8_t *info = &gMpGameInfo[136];
    SfTitleMpEntry *entries = mMpMainEntries;
    int32_t arena = info[0];
    SfAddress bits = (SfAddress)(uintptr_t)&mMpArenasUnlocked;
    int32_t bit = arena;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    uint32_t word;
    char *name;
    int32_t *text;
    char buffer[32];

    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    word = ((const uint32_t *)(uintptr_t)bits)[word_index];
    if (word & mask) {
        name = mMpArenaNames[arena];
    } else {
        name = mMpLockedString;
    }
    text = entries[0].rectangles;
    *text = TextReplaceString(*text, name);
    if (info[1] != 0) {
        sprintf(buffer, mStrings[45], info[1]);
        sprintf(mMpScoreString, mStrings[41], buffer);
    } else {
        sprintf(mMpScoreString, mStrings[41], mMpOffString);
    }
    text = entries[1].rectangles;
    *text = TextReplaceString(*text, mMpScoreString);
    if (info[2] != 0) {
        sprintf(buffer, mStrings[46], info[2]);
        sprintf(mMpTimeString, mStrings[42], buffer);
    } else {
        sprintf(mMpTimeString, mStrings[42], mMpOffString);
    }
}

void iInitializeMpOptions(void)
{
    typedef struct { int32_t value; SfAddress *setting; int32_t *label; } SfTitleMpOptionEntry;
    extern SfTitleMpOptionEntry mMpOptionsEntries[7];
    extern uint8_t gMpGameInfo;
    extern uint8_t gSplitVertical;
    extern SfAddress mStrings;
    extern uint8_t mMpSfxString[], mMpMusicString[], mMpVoiceString[];
    extern int32_t TextReplaceString(int32_t string, uint8_t *text);
    extern void iModifyMpBool(int32_t *entries, int32_t enabled);
    int32_t *label;

    sprintf((char *)mMpSfxString, (char *)(uintptr_t)(&mStrings)[54], (&gMpGameInfo)[141]);
    label = mMpOptionsEntries[2].label;
    *label = TextReplaceString(*label, mMpSfxString);
    sprintf((char *)mMpMusicString, (char *)(uintptr_t)(&mStrings)[55], (&gMpGameInfo)[142]);
    label = mMpOptionsEntries[3].label;
    *label = TextReplaceString(*label, mMpMusicString);
    sprintf((char *)mMpVoiceString, (char *)(uintptr_t)(&mStrings)[56], (&gMpGameInfo)[143]);
    label = mMpOptionsEntries[4].label;
    *label = TextReplaceString(*label, mMpVoiceString);
    iModifyMpBool(mMpOptionsEntries[0].label + 1, (&gMpGameInfo)[140] & 1);
    iModifyMpBool(mMpOptionsEntries[1].label, gSplitVertical);
    iModifyMpBool(mMpOptionsEntries[5].label, (uint8_t)SysSoundGetStereoFlag());
}

void iInitializeMpPlayer(int32_t player)
{
    typedef struct { int32_t value; void *text; int32_t *rectangles; } SfTitleMpEntry;
    typedef struct { int32_t count; SfTitleMpEntry *entries; uint8_t unknown[24]; } SfTitleMpMode;
    typedef struct { uint8_t unknown_00[8]; uint32_t flags; uint8_t unknown_0c[56]; } SfMpGameInfo68;
    extern int32_t mTitleMpMode[7];
    extern SfTitleMpMode mMpModes[6];
    extern SfMpGameInfo68 gMpGameInfo[];
    extern uint8_t **mMpModelNames;
    extern uint8_t mMpPlayerHandicapString[][20];
    extern SfAddress mStrings;
    extern int32_t TextReplaceString(int32_t string, uint8_t *text);
    extern void iModifyMpBool(int32_t *entries, int32_t enabled);
    SfTitleMpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    SfMpGameInfo68 *info = &gMpGameInfo[player];
    int32_t *text;

    text = entries[0].rectangles;
    *text = TextReplaceString(*text, mMpModelNames[((uint8_t *)info)[8]]);
    sprintf((char *)mMpPlayerHandicapString[player], (char *)(uintptr_t)(&mStrings)[61], ((uint8_t *)info)[10]);
    text = entries[1].rectangles;
    *text = TextReplaceString(*text, mMpPlayerHandicapString[player]);
    iModifyMpBool(entries[2].rectangles + 1, (info->flags >> 9) & 1);
    iModifyMpBool(entries[3].rectangles + 1, (info->flags >> 10) & 1);
}

void iInitializeMpControl(int32_t player)
{
    typedef struct { int32_t value; void *text; int32_t *rectangles; } SfTitleMpEntry;
    typedef struct { int32_t count; SfTitleMpEntry *entries; uint8_t unknown[24]; } SfTitleMpMode;
    extern int32_t mTitleMpMode[7];
    extern SfTitleMpMode mMpModes[6];
    extern uint8_t controllerAssignments[2][8];
    extern int32_t gJoyMap[][9];
    extern uint8_t *gButtonStrings[];
    extern int32_t TextReplaceString(int32_t string, uint8_t *text);
    extern void TextSetStringJustification(int32_t string, int32_t justification);
    SfTitleMpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    int32_t i;
    int32_t string;

    for (i = 0; i < 8; i++) {
        controllerAssignments[player][i] = gJoyMap[player][i];
    }
    for (i = 0; i < 8; i++) {
        int32_t index = controllerAssignments[player][i];
        if (index >= 0) {
            string = TextReplaceString(entries[index].rectangles[1], gButtonStrings[i]);
            TextSetStringJustification(string, 0);
            entries[index].rectangles[1] = string;
        }
    }
}

/* TITLE.OVL routines recovered by agent ovl-a.  Function and global names are
 * the prototype SYPHON.MAP names. */
void iLeaveMpMain(void)
{
    extern uint8_t *mData;
    uint8_t *rows = mData + 0x1E4C4;
    int32_t index;
    for (index = 0; index < 20; index++) {
        uint8_t *row = rows + index * 44;
        row[22] = 0;
        row[21] = 0;
        row[20] = 0;
        if (*(SfAddress *)(row + 40)) {
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, row);
        }
    }
}

void iLeaveMpOptions(void)
{
}

void iLeaveMpPlayer(int32_t player)
{
    extern uint8_t *mData;
    uint8_t *rows = mData + (player * 1232 + 0x1E834);
    uint32_t index;
    for (index = 0; index < 28; index++) {
        uint8_t *row = rows + index * 44;
        row[22] = 0;
        row[21] = 0;
        row[20] = 0;
        if (*(SfAddress *)(row + 40)) {
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, row);
        }
    }
}

/* iProgramMpController: Multiplayer controller programming: on the button rows assigns each pressed button to the current action (clearing its old label and any other button with that action) and relabels it; on the accept row either restores the default map, checks that all eight buttons are assigned and copies them to gJoyMap (or jumps to the first unassigned one), and advances the player's menu; left/right cycle the default/custom/reset state with row highlighting; finally redraws the option. */
void iProgramMpController(int32_t player, uint32_t pressed)
{
    struct MpEntry { int32_t type; char **text; int32_t *strings; };
    struct MpMode { int32_t count; struct MpEntry *entries; int32_t unk8; void (*change)(); void (*enter)(); void (*leave)(); void (*after)(); int32_t unk1C; };
    extern int32_t mTitleMpMode[];
    extern int32_t TitleCurItem[] __asm__("D_80156BE4");
    extern struct MpMode mMpModes[];
    extern uint32_t D_80157100[];
    extern uint8_t D_80157108[];
    extern uint8_t controllerAssignments[][8];
    extern int32_t gJoyMap[][9];
    extern uint32_t mNewMenu;
    extern char D_8014C0E8[];
    extern char *D_8011412C[];
    extern int32_t TextReplaceString(int32_t string, char *text);
    extern void TextSetStringIntensity(int32_t string, int32_t r, int32_t g, int32_t b);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iInitializeMpControl(int32_t player);
    extern void iChangeMpControl(int32_t player, int32_t option);
    extern void iChangeMpGeneric(int32_t player, int32_t count, int32_t value);
    auto inline void BitArraySet(uint32_t *bitarray, int32_t index);
    auto inline uint32_t BitArrayTest(uint32_t *bitarray, int32_t index);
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
    int32_t item = TitleCurItem[player];
    struct MpEntry *entries = mMpModes[mTitleMpMode[player + 1]].entries;
    int32_t i;
    int32_t done;

    if (item < 8) {
        D_80157100[player] = 0;
        for (i = 0; i < 8; i++) {
            if (BitArrayTest((uint32_t *)&pressed, i)) {
                int32_t j;
                uint8_t old = controllerAssignments[player][i];
                if (old != item && old != 0xFF)
                    entries[old].strings[1] = TextReplaceString(entries[old].strings[1], D_8014C0E8);
                for (j = 0; j < 8; j++)
                    if (controllerAssignments[player][j] == item)
                        controllerAssignments[player][j] = 0xFF;
                controllerAssignments[player][i] = item;
                entries[item].strings[1] = TextReplaceString(entries[item].strings[1], D_8011412C[i]);
                SysPlaySong(5, 2, 0, 0);
            }
        }
        return;
    }
    entries += 8;
    if (BitArrayTest((uint32_t *)&pressed, 6)) {
        done = 0;
        switch (D_80157100[player]) {
        case 2:
            for (i = 0; i < 9; i++)
                gJoyMap[player][i] = D_80157108[i];
            iInitializeMpControl(player);
            break;
        case 1: {
            uint32_t bits = 0;
            for (i = 0; i < 8; i++)
                if (controllerAssignments[player][i] != 0xFF)
                    BitArraySet(&bits, controllerAssignments[player][i]);
            for (i = 0; i < 8; i++)
                if (!BitArrayTest(&bits, i))
                    break;
            if (i == 8) {
                for (i = 0; i < 8; i++)
                    gJoyMap[player][i] = controllerAssignments[player][i];
                done = 1;
            } else {
                iChangeMpControl(player, i);
            }
            break;
        }
        case 0:
            iInitializeMpControl(player);
            done = 1;
            break;
        }
        if (done) {
            mTitleMpMode[player + 1] = player + 2;
            TitleCurItem[player] = 4;
            mNewMenu |= 1 << (player + 1);
        }
        return;
    }
    if (BitArrayTest((uint32_t *)&pressed, 13)) {
        switch (D_80157100[player]) {
        case 0:
            D_80157100[player] = 1;
            TextSetStringIntensity(entries->strings[1], 0x8C, 0xF0, 0x8C);
            SysPlaySong(5, 2, 0, 0);
            break;
        case 1:
            D_80157100[player] = 2;
            TextSetStringIntensity(entries->strings[1], 0x6E, 0x82, 0xC8);
            TextSetStringIntensity(entries->strings[2], 0xF0, 0x8C, 0x8C);
            SysPlaySong(5, 2, 0, 0);
            break;
        }
    } else if (BitArrayTest((uint32_t *)&pressed, 15)) {
        switch (D_80157100[player]) {
        case 1:
            D_80157100[player] = 0;
            TextSetStringIntensity(entries->strings[1], 0x6E, 0x82, 0xC8);
            SysPlaySong(5, 2, 0, 0);
            break;
        case 2:
            D_80157100[player] = 1;
            TextSetStringIntensity(entries->strings[1], 0x8C, 0xF0, 0x8C);
            TextSetStringIntensity(entries->strings[2], 0x6E, 0x82, 0xC8);
            SysPlaySong(5, 2, 0, 0);
            break;
        }
    }
    iChangeMpGeneric(player, 8, D_80157100[player]);
}
