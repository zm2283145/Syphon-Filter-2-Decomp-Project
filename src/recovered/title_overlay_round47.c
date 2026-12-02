#include "sf/recovered.h"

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
