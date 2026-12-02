#include "sf/recovered.h"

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
