#include "sf/recovered.h"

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
