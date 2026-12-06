#include "sf/recovered.h"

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
