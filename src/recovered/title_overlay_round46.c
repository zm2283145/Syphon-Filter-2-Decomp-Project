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
