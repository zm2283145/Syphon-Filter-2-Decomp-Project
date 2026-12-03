#include "sf/recovered.h"

/* TITLE.OVL routines recovered by agent ovl-a (round 2, several ported from the SF3 TITLE/TITLE2 matches); names from SYPHON.MAP unless marked AUTHORED. */

void iTitlePushMode(int32_t mode)
{
    typedef struct { int16_t item; int16_t mode; } SfTitleModeStackEntry;
    extern int32_t mTitleMode;
    extern int32_t mTitleModeStackDepth;
    extern int32_t mCurItem;
    extern SfTitleModeStackEntry mTitleModeStack[];
    extern void iTitleSetMode(int32_t mode);
    if (mTitleMode != 3) {
        mTitleModeStack[mTitleModeStackDepth].mode = mTitleMode;
        mTitleModeStack[mTitleModeStackDepth++].item = mCurItem;
    }
    iTitleSetMode(mode);
}

/* AUTHORED name (retail-only routine, no SYPHON.MAP counterpart): opens query text mStrings[106]. */
void iTitleQueryString106(void)
{
    extern SfAddress mStrings;
    extern void iQuery(void *, int, int, int);
    iQuery((void *)(uintptr_t)(&mStrings)[106], 1, 0, 0);
}

/* AUTHORED name (retail-only routine, no SYPHON.MAP counterpart): opens query text mStrings[107]. */
void iTitleQueryString107(void)
{
    extern SfAddress mStrings;
    extern void iQuery(void *, int, int, int);
    iQuery((void *)(uintptr_t)(&mStrings)[107], 1, 0, 0);
}

void iSaveComplete(void)
{
    extern SfAddress mStrings;
    extern void iTitlePushMode(int32_t mode);
    extern void iQuery(void *, int, int, void (*)(void));
    extern void iSaveReallyComplete(void);
    iTitlePushMode(5);
    if (iVerifyFileBuffers()) {
        iQuery((void *)(uintptr_t)(&mStrings)[93], 1, 1, iSaveReallyComplete);
    }
}

/* AUTHORED name (retail-only routine, no SYPHON.MAP counterpart): pushes title mode 7 when enabled. */
void iTitlePushModeIfSet(int32_t enabled)
{
    extern void iTitlePushMode(int32_t mode);
    if (enabled) {
        iTitlePushMode(7);
    }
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

/* AUTHORED name (retail-only routine, no SYPHON.MAP counterpart): pops the title mode once the counter reaches its limit. */
void iTitlePopWhenCountReached(void)
{
    extern uint8_t *mData;
    if (!(*(int16_t *)(mData + 0x9A50) < *(int16_t *)(mData + 0x9A52))) {
        iTitlePopMode();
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

void iLoadSettings(int32_t start)
{
    extern uint8_t *mData;
    extern int32_t titleCardFileTemplate[];
    extern void *mCardSuccessCallback;
    extern void *mCardFailedCallback;
    extern void iOperationPush(int32_t operation);
    extern void iLoadSettingsComplete(void);
    extern void iTitleQueryString106(void);
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, titleCardFileTemplate, 21);
        *(int32_t *)(mData + 0x9A84) = 256;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = iLoadSettings;
        iOperationPush(2);
        mCardSuccessCallback = iLoadSettingsComplete;
        mCardFailedCallback = iTitleQueryString106;
    }
}

void iLoadGameComplete(void)
{
    extern uint8_t *mData;
    extern int32_t mStartLevel;
    extern int32_t mContinueToNextLevel;
    extern SfAddress mStrings;
    extern int32_t SaveMemoryCardLoaded(uint8_t *save);
    extern void iTitlePushMode(int32_t mode);
    extern void iTitleRestart(void);
    extern void iQuery(void *text, int32_t a, int32_t b, void (*callback)(void));
    if (((uint8_t (*)(uint8_t *))SaveVerifyData)(mData + 4)) {
        int32_t level = SaveMemoryCardLoaded(mData + 4);
        mStartLevel = level;
        mContinueToNextLevel = 1;
        if (level < 21) {
            iTitlePushMode(11);
        } else {
            InterfaceForceOff(0, 0);
            iTitlePopMode();
            iTitlePushMode(9);
        }
    } else {
        iQuery((void *)(uintptr_t)(&mStrings)[106], 1, 0, iTitleRestart);
    }
}

void iLoadGame(int32_t start)
{
    extern uint8_t *mData;
    extern int32_t titleCardFileTemplate[];
    extern int32_t gSaveBufferSize;
    extern void *mCardSuccessCallback;
    extern void *mCardFailedCallback;
    extern void iOperationPush(int32_t operation);
    extern void iLoadGameComplete(void);
    extern void iTitleQueryString106(void);
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, titleCardFileTemplate, 21);
        *(int32_t *)(mData + 0x9A84) = gSaveBufferSize;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = iLoadGame;
        iOperationPush(2);
        mCardSuccessCallback = iLoadGameComplete;
        mCardFailedCallback = iTitleQueryString106;
    }
}

void iInitializeQuery(void)
{
    typedef struct { int32_t kind; int32_t unknown4; SfAddress *sprite; } SfTitleRow;
    typedef struct { int32_t count; SfTitleRow *rows; uint8_t unknown8[24]; } SfTitleModeEntry;
    extern int32_t mTitleMode;
    extern SfTitleModeEntry mModes[];
    extern int32_t mCurItem;
    extern uint8_t *mData;
    extern void TextSetStringIntensity(SfAddress text, int32_t r, int32_t g, int32_t b);
    SfTitleModeEntry *mode = &mModes[mTitleMode];
    SfTitleRow *row = mode->rows;
    int32_t window;
    int32_t i;

    InterfaceSetMode(0, 9);
    window = TextAddWindow(-114, -38, 220, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    TextSetStringIntensity(*row->sprite, 180, 180, 240);
    if (mode->count >= 2) {
        row++;
        if (row->kind == 1) {
            for (i = 0; i < 2; i++) {
                if (i == mCurItem)
                    TextSetStringIntensity(row->sprite[i], 180, 180, 240);
                else
                    TextSetStringIntensity(row->sprite[i], 110, 130, 200);
            }
        }
    }
}

void iSetSelection(int32_t index, int32_t x, int32_t y, int32_t w, int32_t h)
{
    typedef struct { int16_t x, y, w, h; } SfRect16;
    extern SfRect16 mTitleSelection[6];
    SfRect16 *current = &mTitleSelection[index];
    SfRect16 *target = &mTitleSelection[index + 2];
    SfRect16 *step = &mTitleSelection[index + 4];
    ((int32_t *)target)[0] = ((x << 6) & 0xFFFF) | (y << 22);
    ((int32_t *)target)[1] = ((w << 6) & 0xFFFF) | (h << 22);
    step->x = (target->x - current->x) / 8;
    step->y = (target->y - current->y) / 8;
    step->w = (target->w - current->w) / 8;
    step->h = (target->h - current->h) / 8;
}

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

void iSaveGame(int32_t start)
{
    extern uint8_t *mData;
    extern int32_t titleCardGameFileTemplate[];
    extern int32_t gSaveBufferSize;
    extern void *mCardSuccessCallback;
    extern void SavePrepareMemoryCardSave(uint8_t *save);
    extern void iOperationPush(int32_t operation);
    extern void iSaveGameComplete(void);
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    if (start) {
        int32_t *name = (int32_t *)(mData + 0x9A38);
        memcpy(name, titleCardGameFileTemplate, 13);
        *(int32_t *)(mData + 0x9A84) = gSaveBufferSize;
        *(int32_t *)(mData + 0x9A88) = 512;
        *(void (**)(int32_t))(mData + 0x9A8C) = iSaveGame;
        SavePrepareMemoryCardSave(mData + 4);
        iOperationPush(4);
        mCardSuccessCallback = iSaveGameComplete;
    }
}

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
