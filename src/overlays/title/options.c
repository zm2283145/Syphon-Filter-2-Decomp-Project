#include "sf/recovered.h"

void TitleScreenDone(void)
{
    extern uint8_t *mData;
    int32_t index;
    int32_t offset;

    SysStopMovie();
    for (index = 0, offset = 0x9BD8; index < 5; index++, offset += 44) {
        uint8_t *row = mData + offset;
        uint32_t sprite = *(uint32_t *)(row + 0x28);
        *(uint32_t *)(row + 0x14) = 0;
        if (sprite)
            EGSDisplayDeleteSprite((uint8_t *)gTextCamera, row);
    }
}

void iTitleMovieDone(void)
{
    extern void TitleScreenDone(void);
    extern void iTitlePushMode(int32_t mode);
    TitleScreenDone();
    iTitlePushMode(12);
}

void iSetTextRect(int selection, SfAddress *table, int index)
{
    extern uint16_t *titleGetTextRectangle(SfAddress, int);
    extern int32_t mNewMenu;
    extern void SysPlaySong(int, int, int, int);
    extern void iSetSelection(int, int, int, int, int);
    uint16_t *rect = titleGetTextRectangle(table[index], 0);

    rect[0] -= 3;
    rect[1] -= 2;
    rect[2] += 6;
    rect[3] += 4;
    if (!mNewMenu)
        SysPlaySong(5, 2, 0, 0);
    iSetSelection(selection, (int16_t)rect[0], (int16_t)rect[1],
                  (int16_t)rect[2], (int16_t)rect[3]);
}

void iStartFirstLevel(int32_t shouldStart)
{
    extern int32_t titleLevelStartState;
    extern void titleBeginLevel(int32_t level);

    if (shouldStart != 0) {
        titleLevelStartState = 0;
        titleBeginLevel(11);
    }
}

void iExecuteTitle(void)
{
    extern uint8_t *mData;
    extern int32_t mCurItem;
    extern void SysPlaySong(int32_t song, int32_t a, int32_t b, int32_t c);
    extern void iTitlePushMode(int32_t mode);
    extern void TitleScreenDone(void);
    extern void iOperationPush(int32_t operation);
    extern void iLoadGame(int32_t value);
    int32_t window;

    if (*(int32_t *)(mData + 0x9A7C) == 6) {
        SysPlaySong(5, 0, 0, 0);
        return;
    }
    SysPlaySong(5, 1, 0, 0);
    switch (mCurItem) {
    case 0:
        iTitlePushMode(10);
        break;
    case 1:
        TitleScreenDone();
        TextSpriteInitialize(mData + 0x8098, 410);
        window = TextAddWindow(-114, -38, 220, 99);
        TextSetWindowColor(window, 110, 130, 200);
        TextSetWindowJustification(window, 0);
        *(int32_t *)(mData + 0x8004) = window;
        iOperationPush(6);
        iLoadGame(1);
        iTitlePushMode(5);
        InterfaceSetMode(0, 9);
        break;
    }
}

void iExecuteQuery(void)
{
    extern int32_t mQueryType;
    extern int32_t mCurItem;
    extern void (*mQueryCallback)(int32_t choice);
    extern void SysPlaySong(int32_t song, int32_t enabled, int32_t arg2,
                            int32_t arg3);
    extern void iTitlePopMode(void);
    int32_t choice;
    void (*callback)(int32_t);

    if (mQueryType != 4) {
        SysPlaySong(5, 1, 0, 0);
        choice = mCurItem;
        iTitlePopMode();
        callback = mQueryCallback;
        mQueryType = 0;
        if (callback) {
            mQueryCallback = 0;
            callback(choice);
        }
    }
}

/* title_04714: Save menu confirm: plays the select sound, then for the save entry reports a pending card error (states 1, 2, 4) or, below level 21, asks the card-space query or queues the save; other entries close the save menu. */
void title_04714(void)
{
    extern uint8_t *mData;
    extern int32_t D_80156BE4;
    extern int16_t gSysInfo;
    extern uint8_t mSettingsExist;
    extern uint8_t mNumSyphonFiles;
    extern uint8_t D_80157370;
    extern char *D_80158804;
    extern char *D_80158808;
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iKillCursor(int32_t a);
    extern void iSaveReallyComplete(int32_t a);
    extern void iTitlePushMode(int32_t mode);
    extern int32_t iCardCheckError(int32_t err);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    extern void iOperationPush(int32_t op);
    extern void iSaveGame(int32_t a);
    int32_t k;

    SysPlaySong(5, 1, 0, 0);
    switch (D_80156BE4) {
    case 0:
    default:
        iKillCursor(0);
        iSaveReallyComplete(0);
        break;
    case 1:
        switch (*(uint32_t *)(mData + 0x9A7C)) {
        case 1:
            iTitlePushMode(5);
            iCardCheckError(1);
            break;
        case 4:
            iTitlePushMode(5);
            iCardCheckError(4);
            break;
        case 2:
            iTitlePushMode(5);
            iCardCheckError(2);
            break;
        case 0:
        default:
            if (gSysInfo < 21) {
                k = 2;
                if (!mSettingsExist)
                    k = 3;
                if (D_80157370 > 15 - k && !mNumSyphonFiles) {
                    iQuery(mSettingsExist ? D_80158808 : D_80158804, 1, 0, 0);
                } else {
                    iOperationPush(6);
                    iSaveGame(1);
                }
            }
            break;
        }
        break;
    }
}

/* title_048A0: Startup movie advance: once the interrupt time has passed and the movie has ended (or the item is past the third entry), stops the movie, resumes terrain streaming, steps to the next startup movie that exists (0xFF = missing) and plays it with a new 40-tick interrupt time, or pushes title mode 0 after the last one. */
void title_048A0(void)
{
    extern uint32_t mMovieInterruptTime;
    extern uint32_t D_80156BE4[];
    extern uint8_t movieOpenFlag;
    extern uint8_t *mStartupMovies[];
    extern void SysStopMovie(void);
    extern void UnpauseTerrainStream(void);
    extern void SysPlayMovie(uint8_t *movie);
    extern void iTitlePushMode(int32_t mode);

    if (gSystemTick[0] >= mMovieInterruptTime) {
        if ((int32_t)D_80156BE4[0] >= 3 || !movieOpenFlag) {
            SysStopMovie();
            UnpauseTerrainStream();
            while (*mStartupMovies[++D_80156BE4[0]] == 0xFF && D_80156BE4[0] < 4)
                ;
            if (D_80156BE4[0] < 4) {
                SysPlayMovie(mStartupMovies[D_80156BE4[0]]);
                mMovieInterruptTime = gSystemTick[0] + 40;
            } else {
                iTitlePushMode(0);
            }
        }
    }
}

/* TITLE.OVL routines recovered by agent ovl-a (round 2, several ported from the SF3 TITLE/TITLE2 matches); names from SYPHON.MAP unless marked AUTHORED. */

/* AUTHORED name (retail-only routine, no SYPHON.MAP counterpart): pushes title mode 7 when enabled. */
void iTitlePushModeIfSet(int32_t enabled)
{
    extern void iTitlePushMode(int32_t mode);
    if (enabled) {
        iTitlePushMode(7);
    }
}

/* title_04A18: Title load/save entry select: for a file entry formats its card file name into the work area and pushes title mode 5; for the new-file entry copies the card game-file template and asks the overwrite/settings query; the last entry restarts the title. */
void title_04A18(void)
{
    struct TitleItem { int32_t f0; char **name; int32_t *text; };
    extern uint8_t *mData;
    extern int32_t D_80156BE4[];
    extern int32_t D_80156C74;
    extern struct TitleItem D_80156B6C[];
    extern uint8_t mNumSyphonFiles;
    extern uint8_t mSettingsExist;
    extern char D_8014BFD4[];
    extern int32_t titleCardGameFileTemplate[];
    extern char *D_80158868;
    extern char *D_8015886C;
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void iTitlePushMode(int32_t mode);
    extern void iTitlePushModeIfSet(void);
    extern void iTitleRestart(void);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(void));
    int32_t idx;
    int32_t *name;

    idx = D_80156BE4[0] - 1;
    if (idx < D_80156C74 - 2) {
        SysPlaySong(5, 1, 0, 0);
        if (idx < mNumSyphonFiles) {
            sprintf((char *)(mData + 0x9A38), D_8014BFD4, *D_80156B6C[D_80156BE4[0]].name);
            iTitlePushMode(5);
        } else {
            name = (int32_t *)(mData + 0x9A38);
            memcpy(name, titleCardGameFileTemplate, 13);
            iQuery(mSettingsExist ? D_80158868 : D_8015886C, 2, 0, iTitlePushModeIfSet);
        }
    } else {
        SysPlaySong(5, 0, 0, 0);
        iTitleRestart();
    }
}

void iExecuteVideo(void)
{
    extern void iTitlePopMode(void);
    iTitlePopMode();
}

/* TITLE.OVL iExecuteNamer (SYPHON.MAP order); globals decoded from the retail
 * TITLE.OVL bytes. */
void iExecuteNamer(void)
{
    extern void SysPlaySong(int32_t song, int32_t a, int32_t b, int32_t c);
    extern void iQuery(void *, int, int, int);
    extern void iTitlePopMode(void);
    extern int32_t iCardFileExist(void);
    extern void iCardCheckError(int32_t error);
    extern void titleBeginLevel(int32_t level);
    extern uint8_t mFilenameLetters[][4];
    extern uint8_t *mData;
    extern SfAddress mStrings;
    int32_t last = -1;
    int32_t i;

    SysPlaySong(5, 1, 0, 0);
    for (i = 0; i < 8; i++) {
        uint8_t c = mFilenameLetters[i][1];

        if (c == '_') {
            mData[i + 0x9A44] = ' ';
        } else {
            mData[i + 0x9A44] = c;
            last = i;
        }
    }
    if (last >= 0) {
        last++;
        if (last < 8)
            mData[last + 0x9A44] = 0;
        iTitlePopMode();
        if (iCardFileExist())
            iCardCheckError(6);
        else
            titleBeginLevel(5);
    } else {
        iQuery((void *)(uintptr_t)(&mStrings)[105], 1, 0, 0);
    }
}

void iExecuteLevel(void)
{
    extern int32_t titleModeWord;
    extern int32_t titleLevelStartState;
    extern int32_t titleSelectedLevel;
    extern void titleBeginLevel(int32_t level);
    extern void titleFinishLevelSelection(int32_t mode);

    titleLevelStartState = 0;
    titleSelectedLevel = titleModeWord;
    titleBeginLevel(11);
    titleFinishLevelSelection(0);
}

/* iExecuteNewGame: Starts a new game from the title menu: clears save data, drains pending memory-card operations, then either asks about overwriting/creating save data or starts the first level; item 1 switches to multiplayer. */
void iExecuteNewGame(void)
{
    extern int32_t mCurItem;
    extern int32_t mStartLevel;
    extern uint8_t *mData;
    extern uint8_t D_80157370;
    extern uint8_t mNumSyphonFiles;
    extern uint8_t mSettingsExist;
    extern uint8_t gDifficultyHard;
    extern SfAddress mStrings;
    extern void SysPlaySong(int32_t, int32_t, int32_t, int32_t);
    extern void TitleScreenDone(void);
    extern void SaveClearData(void);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t iOperationPop(void);
    extern void iCardDo(int32_t);
    extern void iTitlePushMode(int32_t);
    extern void iQuery(void *, int32_t, int32_t, void *);
    extern void iStartFirstLevel(int32_t);
    extern void func_8014C0F0(void);
    auto inline int32_t pending(void)
    {
        uint8_t *state = mData;
        int16_t *current = (int16_t *)(state + 0x9A50);
        return *current < *(int16_t *)(state + 0x9A52);
    }
    int32_t cur = mCurItem;
    int32_t n;
    void *msg;

    SysPlaySong(5, 1, 0, 0);
    TitleScreenDone();
    TextSpriteInitialize(mData + 0x8098, 410);
    EGSDisplayTextOverMovies((uint8_t *)gTextCamera, 0);
    switch (cur) {
    case 0:
        SaveClearData();
        gMultiPlayerFlag = 0;
        mStartLevel = 0;
        if (gDifficultyHard)
            SysPlaySong(5, 6, 0, 0);
        while (pending()) {
            iCardWaitForCompletion();
            iCardDo(iOperationPop());
        }
        iCardWaitForCompletion();
        n = 2;
        if (!mSettingsExist)
            n = 3;
        if (*(int32_t *)(mData + 0x9A7C) == 0 && 15 - n < D_80157370) {
            if (!mNumSyphonFiles) {
                if (mSettingsExist)
                    msg = (void *)(uintptr_t)(&mStrings)[99];
                else
                    msg = (void *)(uintptr_t)(&mStrings)[98];
            } else
                msg = (void *)(uintptr_t)(&mStrings)[100];
            iTitlePushMode(5);
            iQuery(msg, 2, 1, iStartFirstLevel);
        } else {
            iStartFirstLevel(1);
        }
        break;
    case 1:
        gDifficultyHard = 0;
        func_8014C0F0();
        iTitlePushMode(8);
        gMultiPlayerFlag = 1;
        break;
    }
}

void iExecuteTally(void)
{
    extern void iTitlePopMode(void);
    iTitlePopMode();
}

void iChangeTitle(int item)
{
    typedef struct TitleDataView {
        uint8_t unused[0x9A7C];
        int32_t state;
    } TitleDataView;
    typedef struct TitleModeEntry {
        int32_t flags;
        uint8_t unused[28];
    } TitleModeEntry;
    extern TitleDataView *mData;
    extern uint8_t mNumSyphonFiles;
    extern int32_t mCurItem;
    extern TitleModeEntry mModes[15];
    extern int32_t mNewMenu;
    extern void SysPlaySong(int, int, int, int);

    if (item == 1) {
        if (mData->state || !mNumSyphonFiles)
            item = item - mCurItem + 1;
    }
    if (item < mModes[0].flags && item >= 0) {
        if (!mNewMenu)
            SysPlaySong(5, 2, 0, 0);
        mCurItem = item;
    }
}

void iChangeQuery(int32_t item)
{
    typedef struct { uint8_t unknown0[20]; SfAddress *sprites; } SfTitleMenuView;
    typedef struct { int32_t count; SfTitleMenuView *menu; uint8_t unknown8[24]; } SfTitleModeEntry;
    extern int32_t mTitleMode;
    extern int32_t mQueryType;
    extern SfTitleModeEntry mModes[];
    extern int32_t mCurItem[];
    extern void TextSetStringIntensity(SfAddress text, int32_t r, int32_t g, int32_t b);
    extern void iSetTextRect(int32_t which, SfAddress *texts, int32_t item);
    SfAddress *sprites;

    if (mTitleMode == 1 && mQueryType != 2)
        return;
    sprites = mModes[mTitleMode].menu->sprites;
    if (item < mModes[mTitleMode].count && item >= 0) {
        TextSetStringIntensity(sprites[mCurItem[0]], 110, 130, 200);
        {
            int32_t *current = mCurItem;
            *current = item;
            TextSetStringIntensity(sprites[mCurItem[0]], 180, 180, 240);
            iSetTextRect(0, sprites, *current);
        }
    }
}

/* Claude overlay matcher round co27: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_050E4: Chooser item change: wraps the requested item (0 or below -> last, past the end -> 1), resets the header item to full intensity, dims the old current item, makes the requested item current and highlights it, then places the text rectangle on it. */
void title_050E4(int32_t item)
{
    struct TitleItem { int32_t f0; int32_t f4; int32_t *text; };
    extern int32_t D_80156C74;
    extern struct TitleItem D_80156B6C[];
    extern int32_t D_80156BE4[];
    extern void TextSetStringIntensity(int32_t text, int32_t r, int32_t g, int32_t b);
    extern void iSetTextRect(int32_t a, int32_t *text, int32_t b);
    struct TitleItem *p;

    if (D_80156C74 > 0) {
        if (item <= 0)
            item = D_80156C74 - 1;
        else if (item >= D_80156C74)
            item = 1;
        p = D_80156B6C;
        TextSetStringIntensity(*p->text, 180, 180, 240);
        p = &D_80156B6C[D_80156BE4[0]];
        TextSetStringIntensity(*p->text, 110, 130, 200);
        D_80156BE4[0] = item;
        p = &D_80156B6C[item];
        TextSetStringIntensity(*p->text, 180, 180, 240);
        iSetTextRect(0, p->text, 0);
    }
}

void iChangeOther(int32_t item)
{
    typedef struct { int32_t kind; int32_t unknown4; SfAddress *sprite; } SfTitleRow;
    typedef struct { int32_t count; SfTitleRow *rows; uint8_t unknown8[24]; } SfTitleModeEntry;
    extern int32_t mTitleMode;
    extern SfTitleModeEntry mModes[];
    extern int32_t mCurItem[];
    extern void TextSetStringIntensity(SfAddress text, int32_t r, int32_t g, int32_t b);
    extern void iSetTextRect(int32_t which, SfAddress *texts, int32_t item);
    SfTitleModeEntry *mode = &mModes[mTitleMode];
    SfTitleRow *row;

    if (item < 0)
        item = mode->count - 1;
    else if (item >= mode->count)
        item = 0;
    row = &mode->rows[mCurItem[0]];
    TextSetStringIntensity(*row->sprite, 110, 130, 200);
    mCurItem[0] = item;
    row = &mode->rows[item];
    TextSetStringIntensity(*row->sprite, 180, 180, 240);
    iSetTextRect(0, row->sprite, 0);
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

void iChangeNewGame(int32_t item)
{
    typedef struct { int32_t count; uint8_t *entries; SfAddress callbacks[6]; } SfTitleModeEntry;
    extern SfTitleModeEntry mModes[];
    extern int32_t mNewMenu;
    extern int32_t mCurItem;
    extern void SysPlaySong(int32_t song, int32_t a, int32_t b, int32_t c);
    if (item < mModes[10].count && item >= 0) {
        if (!mNewMenu) {
            SysPlaySong(5, 2, 0, 0);
        }
        mCurItem = item;
    }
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

void iSetupNamer(void)
{
    typedef struct FilenameLetter {
        uint8_t bytes[4];
    } FilenameLetter;
    extern const FilenameLetter mFilenameLettersDefault[1];
    extern FilenameLetter mFilenameLetters[8];
    extern int32_t mCurItem;
    int i = 0;
    const FilenameLetter *source = mFilenameLettersDefault;
    FilenameLetter *target = mFilenameLetters;

    for (; i < 8; i++)
        *target++ = *source;
    mCurItem = 0;
}

/* iSetupLevel: Builds the 21-entry level-select menu table, creates and styles its text window and switches the interface to level-select mode. */
void iSetupLevel(void)
{
    extern uint8_t *mData;
    extern int32_t MenuSource_801385D4[];
    extern struct E { int32_t a; int32_t *b; uint8_t *c; } D_801582F8[];
    int32_t win;
    int32_t i;
    struct E *t = D_801582F8;

    for (i = 0; i < 21; i++) {
        t->a = 0;
        t->b = &MenuSource_801385D4[i];
        t->c = mData + 0x8020 + i * 4;
        t++;
    }
    win = TextAddWindow(-70, -88, 170, 179);
    TextSetWindowColor(win, 110, 130, 200);
    TextSetWindowJustification(win, -1);
    *(int32_t *)(mData + 0x8004) = win;
    InterfaceForceOff(0, 0);
    InterfaceSetMode(0, 9);
}
