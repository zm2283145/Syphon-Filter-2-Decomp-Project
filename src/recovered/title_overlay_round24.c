#include "sf/recovered.h"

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
