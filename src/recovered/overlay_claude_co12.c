#include "sf/recovered.h"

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

/* title_06BB0: Fades a row of title sprites: the selected sprite brightens towards 0x40 (0x80 when highlighted, with transparency mode 4) and is added to the display, the others dim by 10 and are removed when they reach 0. */
void title_06BB0(struct TitleSprite { uint8_t pad00[0x14]; uint8_t r; uint8_t g; uint8_t b; uint8_t pad17[0x11]; int32_t f28; } *s, int32_t n, int32_t sel, int32_t big)
{
    extern int32_t EGSDisplayAddSprite(uint8_t *display, uint8_t *object);
    extern void EGSTextureSetSpriteTransparency(struct TitleSprite *s, int32_t mode);
    uint8_t c[3];
    int32_t i, max;

    for (i = 0; i < n; i++) {
        struct TitleSprite *p = &s[i];
        c[0] = p->r;
        c[1] = p->g;
        c[2] = p->b;
        if (i != sel) {
            if (c[0] != 0) {
                if (c[0] > 10) {
                    c[0] -= 10;
                } else {
                    c[0] = 0;
                    if (p->f28 != 0)
                        EGSDisplayDeleteSprite((uint8_t *)gTextCamera, (uint8_t *)p);
                }
                c[2] = c[0];
                c[1] = c[0];
                EGSTextureSetSpriteTransparency(p, 1);
            }
        } else {
            max = big ? 0x80 : 0x40;
            if (c[0] != max) {
                if (c[0] < max - 10) {
                    c[0] += 10;
                } else {
                    if (big)
                        EGSTextureSetSpriteTransparency(p, 4);
                    c[0] = max;
                }
                c[2] = c[0];
                c[1] = c[0];
                if (p->f28 == 0)
                    EGSDisplayAddSprite((uint8_t *)gTextCamera, (uint8_t *)p);
            }
        }
        p->r = c[0];
        p->g = c[1];
        p->b = c[2];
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
