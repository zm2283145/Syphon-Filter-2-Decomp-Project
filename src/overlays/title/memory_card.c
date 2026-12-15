#include "sf/recovered.h"

int32_t iOperationPop(void)
{
    typedef struct TitleOperationState {
        uint8_t prefix[0x9A52];
        int16_t end;
    } TitleOperationState;
    extern uint8_t *mData;
    uint8_t *state = mData;
    int16_t *current = (int16_t *)(state + 0x9A50);
    TitleOperationState *operation_state = (TitleOperationState *)state;

    if (*current == operation_state->end)
        return 8;
    ++*current;
    if (*current >= 10)
        *current = 0;
    return ((int32_t *)(current + 2))[*current];
}

void iOperationFlush(void)
{
    typedef struct TitleGameState {
        uint8_t previous[0x9A50];
        int16_t operation_a;
        int16_t operation_b;
    } TitleGameState;
    extern uint8_t *mData;
    extern uint32_t mCardSuccessCallback;
    extern uint32_t mCardFailedCallback;

    mCardSuccessCallback = 0;
    mCardFailedCallback = 0;
    ((TitleGameState *)mData)->operation_a = -1;
    ((TitleGameState *)mData)->operation_b = -1;
}

int32_t iOperationNext(void)
{
    extern uint8_t *mData;
    uint8_t *state = mData;
    typedef struct TitleOperationState {
        uint8_t prefix[0x9A52];
        int16_t end;
    } TitleOperationState;
    int16_t *current = (int16_t *)(state + 0x9A50);
    TitleOperationState *operation_state = (TitleOperationState *)state;
    int32_t next;

    if (*current < operation_state->end) {
        next = *current + 1;
        if (next >= 10)
            next = 0;
        return ((int32_t *)(current + 2))[next];
    }
    return 8;
}

void iTitleRestart(void)
{
    extern uint8_t mUsesMemCard[];
    extern int32_t mTitleMode;
    extern uint32_t mCardSuccessCallback;
    extern uint32_t mCardFailedCallback;
    extern void iOperationFlush(void);
    extern void iTitlePopMode(void);
    int32_t bit;
    uint32_t address;
    uint32_t alignment;
    uint32_t mask;
    uint32_t align_mask;
    uint32_t word;
    uint32_t bit_index;
    int32_t word_index;

    iOperationFlush();
    align_mask = ~3u;
    mask = 1;
    while (1) {
        address = (uint32_t)mUsesMemCard;
        bit = mTitleMode;
        alignment = address & 3;
        if (alignment != 0) {
            bit += alignment * 8;
            address &= align_mask;
        }
        word_index = bit >> 5;
        bit_index = bit & 31;
        word = ((uint32_t *)address)[word_index];
        if (!(word & (mask << bit_index)))
            break;
        iTitlePopMode();
    }
    mCardSuccessCallback = 0;
    mCardFailedCallback = 0;
}

/* TITLE.OVL iInitializeMpMain (SYPHON.MAP), ported from the SF3 TITLE2 match;
 * SF2 relocations decoded from the retail TITLE.OVL bytes. */
void iQuery(int32_t query, int32_t type, int32_t unused, void (*callback)(int32_t choice))
{
    extern int32_t mTitleMode;
    extern int32_t mNewMenu;
    extern uint8_t *mData;
    extern int32_t D_80156B18;
    extern int32_t D_80156B28;
    extern uint8_t *D_80156B2C;
    extern int32_t mQueryType;
    extern void (*mQueryCallback)(int32_t choice);
    extern uint32_t D_8014BD10[];
    extern uint8_t D_80158694[];
    extern void iTitlePushMode(int32_t mode);
    extern void iRemoveWindows(void);
    int32_t mode = mTitleMode;
    SfAddress bits = (SfAddress)(uintptr_t)D_8014BD10;
    int32_t bit = mode;
    uint32_t tag = bits & 3;
    int32_t word_index;
    uint32_t mask;
    int32_t window;

    if (tag != 0) {
        bit += tag << 3;
        bits &= ~3u;
    }
    word_index = bit >> 5;
    mask = 1u << (bit & 31);
    if (!(((const uint32_t *)(uintptr_t)bits)[word_index] & mask))
        return;
    if (mode != 1) {
        iTitlePushMode(1);
    } else {
        if (query == D_80156B18)
            return;
        iRemoveWindows();
        mNewMenu = mode;
    }
    InterfaceSetMode(0, 9);
    window = TextAddWindow(-114, -38, 220, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    mQueryCallback = callback;
    D_80156B18 = query;
    mQueryType = type;
    *(int32_t *)(mData + 0x8004) = window;
    switch ((uint32_t)type) {
    case 0:
        break;
    case 1:
        D_80156B28 = 0;
        D_80156B2C = D_80158694;
        break;
    case 4:
        D_80156B28 = 0;
        D_80156B2C = 0;
        break;
    case 2:
        D_80156B28 = 1;
        D_80156B2C = 0;
        break;
    }
}

int32_t iVerifyFileBuffers(void)
{
    extern uint8_t *mData;
    extern int32_t *mCardErrors;
    extern int32_t memcmp(const void *first, const void *second, int32_t size);
    extern void iOperationFlush(void);
    extern void iTitleRestart(void);
    extern void iQuery(void *, int, int, int);
    void (*callback)(int32_t);
    if (memcmp(mData + 4, mData + 0x4004, *(int32_t *)(mData + 0x9A84)) == 0) {
        return 1;
    }
    iOperationFlush();
    if (++*(int32_t *)(mData + 0x9A80) < 10) {
        callback = *(void (**)(int32_t))(mData + 0x9A8C);
        if (callback) {
            callback(1);
            return 0;
        }
    }
    iTitleRestart();
    iQuery((void *)(uintptr_t)mCardErrors[2], 1, 0, 0);
    return 0;
}

/* TITLE.OVL routines recovered by agent ovl-a (round 2, several ported from the SF3 TITLE/TITLE2 matches); names from SYPHON.MAP unless marked AUTHORED. */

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

/* iSaveCheats: Memory card cheat save: when confirmed, either queues a cheat-only update of the existing settings file or (with space left) creates the settings file with default controller/option settings, copies the cheat bits into both save slots and queues the write; installs its own address as the retry callback and iSaveComplete as the success callback. */
void iSaveCheats(int32_t confirm)
{
    struct Settings {
        uint8_t joy[2][3];
        unsigned int f0 : 1;
        unsigned int f1 : 1;
        unsigned int f2 : 1;
        unsigned int f3 : 1;
        uint8_t vol0;
        uint8_t vol1;
        uint8_t vol2;
        uint8_t pad[2];
        uint8_t joyDefault[3];
    };
    extern uint8_t mSettingsExist;
    extern uint8_t *mData;
    extern int32_t titleCardFileTemplate[];
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    extern uint8_t gCheatInfo[];
    extern void iTitleQueryString107(void);
    extern void iSaveComplete(void);
    extern void (*mCardFailedCallback)(void);
    extern void (*mCardSuccessCallback)(void);
    extern uint8_t D_80157370;
    extern char *D_8015880C;

    extern void iOperationPush(int32_t op);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    struct Settings *s;
    int32_t i;
    int32_t *name;

    if (!confirm)
        return;
    if (mSettingsExist) {
        name = (int32_t *)(mData + 0x9a38);
        memcpy(name, titleCardFileTemplate, 21);
        {
            uint8_t *data = mData;

            *(int32_t *)(data + 0x9a84) = 0x80;
            *(int32_t *)(data + 0x9a88) = 0x280;
            *(void (**)(int32_t))(data + 0x9a8c) = iSaveCheats;
            EGSMiscMemcpy(data + 4, gCheatInfo, 1);
            EGSMiscMemcpy(data + 8, gCheatInfo, 1);
        }
        iOperationPush(3);
        iOperationPush(7);
        mCardFailedCallback = iTitleQueryString107;
    } else if (D_80157370 >= 15) {
        iQuery(D_8015880C, 1, 0, 0);
    } else {
        name = (int32_t *)(mData + 0x9a38);
        memcpy(name, titleCardFileTemplate, 21);
        *(int32_t *)(mData + 0x9a84) = 0x100;
        *(int32_t *)(mData + 0x9a88) = 0x200;
        *(void (**)(int32_t))(mData + 0x9a8c) = iSaveCheats;
        EGSMiscMemset((uint32_t *)(mData + 4), 0, 0x100);
        s = (struct Settings *)(mData + 4);
        for (i = 0; i < 2; i++) {
            s->joy[i][0] = 1;
            s->joy[i][1] = 1;
            s->joy[i][2] = 1;
        }
        s->f0 = 1;
        s->f1 = 0;
        s->f2 = 1;
        s->f3 = 1;
        s->vol0 = 0x7f;
        s->vol1 = 0x7f;
        s->vol2 = 0x78;
        EGSMiscMemcpy(s->joyDefault, s, 3);
        {
            uint8_t *data = mData;

            EGSMiscMemcpy(data + 0x84, gCheatInfo, 1);
            EGSMiscMemcpy(data + 0x88, gCheatInfo, 1);
        }
        iOperationPush(4);
    }
    mCardSuccessCallback = iSaveComplete;
}

/* iLoadSettingsComplete: Applies loaded settings when the data and its check copy agree (option flags, split screen, volumes, stereo, cheats); otherwise counts a retry and re-requests the load. */
void iLoadSettingsComplete(void)
{
    typedef struct {
        uint8_t pad[4];
        uint8_t o0, o1, o2, o3;
        unsigned int o4 : 8, o5 : 8, mp0 : 1, mp1 : 1, split : 1, stereo : 1, pad2 : 4, vol0 : 8;
        uint8_t vol1, vol2, pad3[2];
        uint8_t copy[0x74];
        uint8_t cheat[4];
        uint8_t cheatCopy[4];
    } Data;
    typedef struct { unsigned int pad : 9, a : 1, b : 1, c : 1, rest : 20; } Opt;
    typedef struct { unsigned char m0 : 1, m1 : 1, rest : 6; } MpOpt;
    extern uint8_t gCheatInfo[];
    extern Data *mData;
    #define GOPT (*(Opt *)&gGameOptionFlags)
    #define GOPT2 (*(Opt *)&D_8012A504)
    #define MPOPT (*(MpOpt *)&mpOptionIndex_8012A544)
    extern int32_t gGameOptionFlags;
    extern int32_t D_8012A504;
    extern uint8_t mpOptionIndex_8012A544;
    extern int8_t gSplitVertical;
    Data *d = mData;
    uint8_t *cheat = d->cheat;

    if (bcmp(&d->o0, d->copy, 12) == 0 && bcmp(cheat, d->cheatCopy, 4) == 0) {
        GOPT.a = d->o0;
        GOPT.b = d->o1;
        GOPT.c = d->o2;
        GOPT2.a = d->o3;
        GOPT2.b = d->o4;
        GOPT2.c = d->o5;
        MPOPT.m0 = d->mp0;
        MPOPT.m1 = d->mp1;
        gSplitVertical = d->split;
        SysSoundSetMasterVolume(0, d->vol0);
        SysSoundSetMasterVolume(1, d->vol1);
        SysSoundSetMasterVolume(2, d->vol2);
        SysSoundSetStereoFlag(d->stereo);
        EGSMiscMemcpy(gCheatInfo, cheat, 1);
        return;
    }
    if (++*(int32_t *)((uint8_t *)mData + 0x9A80) < 10) {
        (*(void (**)(int32_t))((uint8_t *)mData + 0x9A8C))(1);
    }
    #undef GOPT
    #undef GOPT2
    #undef MPOPT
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

/* iSaveSettings: Memory card settings save: when confirmed (and the card has room or the file exists), fills the settings block from the controller vibration/flight options, multiplayer option bits, split-screen and stereo flags and the three volume bytes, then queues an update of the existing file or a create-and-write with the cheat bits; installs itself as the retry callback and iSaveComplete as the success callback. */
void iSaveSettings(int32_t confirm)
{
    struct Settings {
        uint8_t joy[2][3];
        unsigned int f0 : 1;
        unsigned int f1 : 1;
        unsigned int f2 : 1;
        unsigned int f3 : 1;
        uint8_t vol0;
        uint8_t vol1;
        uint8_t vol2;
        uint8_t pad[2];
        uint8_t joyDefault[3];
    };
    extern uint8_t mSettingsExist;
    extern uint8_t *mData;
    extern int32_t titleCardFileTemplate[];
    extern void *memcpy(void *destination, const void *source, uint32_t size);
    extern uint8_t gCheatInfo[];
    extern void iTitleQueryString107(void);
    extern void iSaveComplete(void);
    extern void (*mCardFailedCallback)(void);
    extern void (*mCardSuccessCallback)(void);
    extern uint8_t D_80157370;
    extern char *D_8015880C;
    extern uint32_t gGameOptionFlags;
    extern uint32_t D_8012A504;
    extern uint8_t mpOptionIndex_8012A544[4];
    extern uint8_t gSplitVertical;
    extern int32_t SysSoundGetStereoFlag(void);
    extern void iOperationPush(int32_t op);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    struct Settings *s;
    int32_t *name;

    if (!confirm)
        return;
    if (D_80157370 >= 15 && !mSettingsExist) {
        iQuery(D_8015880C, 1, 0, 0);
        return;
    }
    name = (int32_t *)(mData + 0x9a38);
    memcpy(name, titleCardFileTemplate, 21);
    *(int32_t *)(mData + 0x9a84) = 0x80;
    *(int32_t *)(mData + 0x9a88) = 0x200;
    *(void (**)(int32_t))(mData + 0x9a8c) = iSaveSettings;
    EGSMiscMemset((uint32_t *)(mData + 4), 0, 0x100);
    s = (struct Settings *)(mData + 4);
    s->joy[0][0] = (gGameOptionFlags >> 9) & 1;
    s->joy[0][1] = (gGameOptionFlags >> 10) & 1;
    s->joy[0][2] = (gGameOptionFlags >> 11) & 1;
    s->joy[1][0] = (D_8012A504 >> 9) & 1;
    s->joy[1][1] = (D_8012A504 >> 10) & 1;
    s->joy[1][2] = (D_8012A504 >> 11) & 1;
    s->f0 = mpOptionIndex_8012A544[0] & 1;
    s->f1 = (mpOptionIndex_8012A544[0] >> 1) & 1;
    s->f2 = gSplitVertical & 1;
    s->vol0 = mpOptionIndex_8012A544[1];
    s->vol1 = mpOptionIndex_8012A544[2];
    s->vol2 = mpOptionIndex_8012A544[3];
    s->f3 = SysSoundGetStereoFlag() & 1;
    EGSMiscMemcpy(s->joyDefault, s, 3);
    if (mSettingsExist) {
        iOperationPush(3);
        iOperationPush(7);
        mCardFailedCallback = iTitleQueryString107;
    } else {
        {
            uint8_t *data = mData;

            EGSMiscMemcpy(data + 0x84, gCheatInfo, 1);
            EGSMiscMemcpy(data + 0x88, gCheatInfo, 1);
        }
        *(int32_t *)(mData + 0x9a84) = 0x100;
        iOperationPush(4);
    }
    mCardSuccessCallback = iSaveComplete;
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

void iSaveGameComplete(void)
{
    extern int32_t iVerifyFileBuffers(void);
    extern void iTitlePopMode(void);
    extern void iSaveCheats(int32_t enabled);

    if (iVerifyFileBuffers()) {
        iTitlePopMode();
        iSaveCheats(1);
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

/* title_0342C: Converts an ASCII card title to Shift-JIS (byte-swapped halfwords): letters and digits to full-width, space and % : ( ) - to their full-width forms, anything else to a space with a failure result; terminates the output. */
int32_t title_0342C(char *s, uint16_t *out)
{
    extern int32_t strlen(const char *s);
    int32_t ok;
    int32_t i, n;
    int32_t w;

    ok = 1;
    n = strlen(s);
    for (i = 0; i < n; i++) {
        switch (s[i]) {
        case 'a' ... 'z':
            w = s[i] - 0x7DE0;
            break;
        case '0' ... '9':
        case 'A' ... 'Z':
            w = s[i] + 0x821F;
            break;
        default:
            ok = 0;
        case ' ':
            w = 0x8140;
            break;
        case '%':
            w = 0x8193;
            break;
        case ':':
            w = 0x8146;
            break;
        case '(':
            w = 0x8169;
            break;
        case ')':
            w = 0x816A;
            break;
        case '-':
            w = 0x817C;
            break;
        }
        out[i] = (w << 8) | ((uint16_t)w >> 8);
    }
    out[i] = 0;
    return ok;
}

int32_t iCardWaitForCompletion(void)
{
    extern int32_t MemCardSync(int32_t, int32_t *, int32_t *);
    extern void iCardCheckError(int32_t);
    int32_t command;
    int32_t result;

    if (MemCardSync(0, &command, &result) > 0) {
        iCardCheckError(result);
        return result == 0;
    }
    return 1;
}

void iCardFormat(int proceed)
{
    extern uint8_t *mData;
    extern uint8_t iCardWaitForCompletion(void);
    extern void iCardDo(int);
    extern int MemCardFormat(int);
    extern int iCardCheckError(int);
    extern void iTitleRestart(void);
    extern uint8_t *mQueryData;
    extern void iQuery(void *, int, int, int);

    if (proceed) {
        iCardWaitForCompletion();
        iCardDo(0);
        if (iCardWaitForCompletion()) {
            if (iCardCheckError(MemCardFormat(0))) {
                *(int32_t *)(mData + 0x9A7C) = 6;
                iCardDo(1);
            }
        } else if (*(int32_t *)(mData + 0x9A7C) == 6) {
            iTitleRestart();
            iQuery(*(void **)(mQueryData + 12), 1, 0, 0);
        }
    }
}

void iCardWriteFile(int ready)
{
    extern void iCardWaitForCompletion(void);
    extern void iTitlePushMode(int);
    extern void iOperationPush(int);
    extern void iSaveComplete(void);
    extern void (*mCardFailedCallback)(void);
    extern void iTitleRestart(void);

    if (ready) {
        iCardWaitForCompletion();
        iTitlePushMode(5);
        iOperationPush(3);
        iOperationPush(7);
        mCardFailedCallback = iSaveComplete;
    } else {
        iTitleRestart();
    }
}

/* title_0369C: Memory-card save: builds the card file title (game file or settings file icon), converts it with title_0342C, creates the card file and, on success, queries, writes the icon block and queues the card operations (failure callback iTitleQueryString107); otherwise flushes the operation queue. */
void title_0369C(int32_t go)
{
    struct CardIcon { int32_t f0; uint16_t title[1]; };
    extern uint8_t *mData;
    extern char titleCardFileTemplate[];
    extern char D_8014BF04[];
    extern char *D_80158870;
    extern char *D_801587DC;
    extern struct CardIcon D_801566F8;
    extern struct CardIcon D_801568F8;
    extern void (*mCardFailedCallback)(void);
    extern int32_t strcmp(const char *a, const char *b);
    extern int32_t func_8014ED7C(char *s, uint16_t *out);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t func_80144DA8(int32_t a, uint8_t *name, int32_t blocks);
    extern int32_t iCardCheckError(int32_t err);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    extern void func_801447C4(int32_t a, uint8_t *name, struct CardIcon *icon, int32_t b, int32_t size);
    extern void iOperationPush(int32_t op);
    extern void iOperationFlush(void);
    extern void iTitleQueryString107(void);
    char buf[40];
    struct CardIcon *icon;
    int32_t blocks;
    int32_t err;

    if (go) {
        if (strcmp((char *)(mData + 0x9A38), titleCardFileTemplate) != 0) {
            sprintf(buf, D_8014BF04, mData + 0x9A44);
            icon = &D_801566F8;
            blocks = 2;
        } else {
            strcpy(buf, D_80158870);
            icon = &D_801568F8;
            blocks = 1;
        }
        func_8014ED7C(buf, icon->title);
        if (iCardWaitForCompletion()) {
            err = func_80144DA8(0, mData + 0x9A38, blocks);
            if (err == 0 || iCardCheckError(err)) {
                *(int32_t *)(mData + 0x9A7C) = 0;
                iQuery(D_801587DC, 4, 0, 0);
                func_801447C4(0, mData + 0x9A38, icon, 0, 0x200);
                iOperationPush(3);
                iOperationPush(7);
                mCardFailedCallback = iTitleQueryString107;
                *(int32_t *)(mData + 0x9A7C) = 6;
                iOperationPush(0);
            }
        }
    } else {
        iOperationFlush();
    }
}

/* Claude overlay matcher round co13: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iCardCheckError: Memory-card result check: on success (unless more blocks are pending) clears the failure callback and runs the success callback once; on an error records the card state (and forgets the settings file for errors 1, 2 and 4), runs the failure callback if one is set, otherwise flushes and requeues on error 3 or shows the error's query (with retry, format or restart handlers). */
int32_t iCardCheckError(int32_t err)
{
    extern uint8_t *mData;
    extern uint8_t mSettingsExist;
    extern uint8_t D_80157370;
    extern void (*mCardSuccessCallback)(void);
    extern void (*mCardFailedCallback)(void);
    extern char **mQueryData;
    extern void iOperationFlush(void);
    extern void iOperationPush(int32_t op);
    extern void iQuery(char *text, int32_t a, int32_t b, void (*cb)(void));
    extern void iTitleRestart(void);
    extern void iCardWriteFile(void);
    extern void iCardFormat(void);
    extern void D_8014EFEC(void);
    void (*cb)(void);

    if (err == 0) {
        if (*(int16_t *)(mData + 0x9A50) >= *(int16_t *)(mData + 0x9A52)) {
        mCardFailedCallback = 0;
        if (mCardSuccessCallback) {
            cb = mCardSuccessCallback;
            mCardSuccessCallback = 0;
            cb();
        }
        }
        return 1;
    }
    switch (err) {
    case 3:
        *(int32_t *)(mData + 0x9A7C) = 6;
        break;
    case 1:
        mSettingsExist = 0;
        D_80157370 = 0;
        *(int32_t *)(mData + 0x9A7C) = 1;
        break;
    case 2:
        mSettingsExist = 0;
        D_80157370 = 0;
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    case 7:
        *(int32_t *)(mData + 0x9A7C) = 5;
        break;
    case 4:
        mSettingsExist = 0;
        D_80157370 = 0;
        *(int32_t *)(mData + 0x9A7C) = 4;
        break;
    case 5:
    case 6:
        break;
    default:
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    }
    if (mCardFailedCallback) {
        cb = mCardFailedCallback;
        mCardFailedCallback = 0;
        cb();
        return 0;
    }
    switch (err) {
    case 3:
        iOperationFlush();
        iOperationPush(1);
        break;
    case 6:
        iQuery(mQueryData[err], 2, 0, iCardWriteFile);
        break;
    case 1:
    case 2:
    case 7:
        iTitleRestart();
        iQuery(mQueryData[err], 1, 0, 0);
        break;
    case 5:
        iQuery(mQueryData[err], 2, 0, D_8014EFEC);
        break;
    case 4:
        iQuery(mQueryData[err], 2, 0, iCardFormat);
        break;
    default:
        *(int32_t *)(mData + 0x9A7C) = 2;
        break;
    }
    return 0;
}

/* title_03AB0: Card operation dispatcher: runs card operation 0-7 (format, read directory, read/write game or settings file, save, push mode 4) and shows the operation's query text; operation 8 does nothing. */
void title_03AB0(uint32_t op)
{
    extern uint8_t *mData;
    extern char *D_801587D4;
    extern char *D_801587D8;
    extern char *D_801587DC;
    extern void func_80143AF0(int32_t a);
    extern void func_80143E74(int32_t a);
    extern void func_8014456C(int32_t a, uint8_t *name, uint8_t *data, int32_t b, int32_t size);
    extern void func_801447C4(int32_t a, uint8_t *name, uint8_t *data, int32_t b, int32_t size);
    extern void func_8014EFEC(int32_t go);
    extern void iTitlePushMode(int32_t mode);
    extern void iQuery(char *text, int32_t a, int32_t b, int32_t c);
    char *msg;
    int32_t size;

    msg = 0;
    if (op == 8)
        return;
    switch (op) {
    case 0:
        func_80143AF0(0);
        break;
    case 1:
        msg = D_801587D4;
        func_80143E74(0);
        break;
    case 2:
        size = *(int32_t *)(mData + 0x9A84);
        if (size > 0x400)
            msg = D_801587D8;
        func_8014456C(0, mData + 0x9A38, mData + 4, *(int32_t *)(mData + 0x9A88), size);
        break;
    case 4:
        func_8014EFEC(1);
        break;
    case 3:
        msg = D_801587DC;
        func_801447C4(0, mData + 0x9A38, mData + 4, *(int32_t *)(mData + 0x9A88), *(int32_t *)(mData + 0x9A84));
        break;
    case 5:
        break;
    case 6:
        iTitlePushMode(4);
        break;
    case 7:
        func_8014456C(0, mData + 0x9A38, mData + 0x4004, *(int32_t *)(mData + 0x9A88), *(int32_t *)(mData + 0x9A84));
        break;
    }
    if (msg)
        iQuery(msg, 4, 0, 0);
}

int32_t iCardFileExist(void)
{
    extern int32_t iCardWaitForCompletion(void);
    extern uint8_t *mData;
    extern int32_t MemCardGetDirentry(int32_t port, uint8_t *name,
                                     void *entries, int32_t *count,
                                     int32_t flags, int32_t limit);
    uint8_t entries[40];
    int32_t count;

    if (!(uint8_t)iCardWaitForCompletion())
        return 0;
    if (!MemCardGetDirentry(0, mData + 0x9A38, entries, &count, 0, 1))
        return 0;
    return count != 0;
}

void sf_func_8014F5EC(void) {
    extern uint8_t D_80157370;
    extern uint8_t mNumSyphonFiles;
    extern int16_t D_80157372;
    extern uint8_t mSettingsExist;
    extern uint32_t D_80157378;
    extern uint8_t *mData;
    extern char D_8014BF80[];
    extern char titleCardGameFileTemplate[];
    extern char titleCardFileTemplate[];
    extern struct { char name[0xC]; char title[0xC]; int32_t size; uint8_t pad[0xC]; } D_80157118[];
    extern char *strstr(const char *, const char *);
    extern int32_t MemCardGetDirentry(int32_t, char *, void *, uint32_t *, int32_t, int32_t);
    extern uint8_t iCardWaitForCompletion(void);
    extern int32_t iCardCheckError(int32_t);
#define BFS(ptr, idx) ({ \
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
        bits_[word_] |= mask_; \
    })
    uint32_t i;
    int32_t n;

    D_80157370 = 0;
    mNumSyphonFiles = 0;
    D_80157372 = 0;
    mSettingsExist = 0;
    if (!iCardWaitForCompletion()) {
        return;
    }
    if (!iCardCheckError(MemCardGetDirentry(0, D_8014BF80, D_80157118, &D_80157378, 0, 0xF))) {
        return;
    }
    for (i = 0; i < D_80157378; i++) {
        if (strstr(D_80157118[i].name, titleCardGameFileTemplate) == D_80157118[i].name) {
            if (!strcmp(D_80157118[i].name, titleCardFileTemplate)) {
                mSettingsExist = 1;
            } else {
                strcpy(D_80157118[i].name, D_80157118[i].title);
                BFS(&D_80157372, i);
                mNumSyphonFiles++;
            }
        }
        n = (D_80157118[i].size + 0x1FFF) / 0x2000;
        D_80157118[i].size = n;
        D_80157370 += n;
    }
    *(int32_t *)(mData + 0x9A7C) = 0;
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

/* Claude overlay matcher round co31: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_04198: Loads the five title menu sprites (NEW/LOAD/SEARCH/ONEPLAY/TWOPLAY.TIM) from the title HOG, creates and loads each texture, creates its sprite at POSITION plus a per-entry offset, colours it black and makes it semi-transparent. */
void title_04198(void)
{
    typedef struct SfTitleTexture { uint32_t word[11]; } SfTitleTexture;
    typedef struct SfTitleColor { uint8_t r, g, b, cd; } SfTitleColor;
    typedef struct SfTitleXY { uint8_t x, y; } SfTitleXY;
    typedef struct SfTitleEntry { uint8_t sprite[20]; SfTitleColor color; uint8_t unknown18[20]; } SfTitleEntry;
    typedef struct SfTitleHog { SfAddress header; uint32_t unknown4; } SfTitleHog;
    typedef struct SfTitleData {
        uint8_t unknown0000[0x9BD8];
        SfTitleEntry entries[5];
        uint8_t hogBuffer[0xE000];
    } SfTitleData;
    extern int16_t POSITION[];
    #define iTitleXY(px, py) ((SfTitleXY){ POSITION[0] + (px), POSITION[1] + (py) })
    extern SfTitleData *mData;
    extern const SfTitleColor D_8014BF84;
    extern char D_8014BF88[], D_8014BF90[], D_8014BF9C[], D_8014BFA8[], D_8014BFB4[];
    extern uint32_t EGSHogGetBlockByName(SfTitleHog *hog, const char *name, uint32_t *output);
    extern uint32_t EGSTextureCreate(SfTitleTexture *texture);
    extern void EGSTextureLoad(SfTitleTexture *texture);
    extern void EGSTextureCreateSprite(SfTitleTexture *texture, SfTitleEntry *sprite, int32_t x, int32_t y, int32_t a, int32_t b);
    extern void EGSTextureSetSpriteTransparency(SfTitleEntry *sprite, int32_t on);
    SfTitleTexture texture;
    SfTitleColor color = D_8014BF84;
    char *names[5] = { D_8014BF88, D_8014BF90, D_8014BF9C, D_8014BFA8, D_8014BFB4 };
    SfTitleXY pos[5] = { iTitleXY(106, 50), iTitleXY(41, 50), iTitleXY(43, 59), iTitleXY(-102, 50), iTitleXY(-2, 50) };
    int32_t i;
    uint8_t r, g, b;

    {
        SfTitleHog hog;
        SfTitleEntry *entry;

        hog.header = (SfAddress)mData->hogBuffer;
        for (i = 0; i < 5; i++) {
            EGSHogGetBlockByName(&hog, names[i], (uint32_t *)&texture);
            EGSTextureCreate(&texture);
            EGSTextureLoad(&texture);
            entry = &mData->entries[i];
            EGSTextureCreateSprite(&texture, entry, pos[i].x, pos[i].y, 0, 0);
            r = color.r;
            g = color.g;
            b = color.b;
            entry->color.r = r;
            entry->color.g = g;
            entry->color.b = b;
            EGSTextureSetSpriteTransparency(entry, 1);
        }
    }
}
