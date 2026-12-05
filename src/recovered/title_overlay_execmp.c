#include "sf/recovered.h"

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
