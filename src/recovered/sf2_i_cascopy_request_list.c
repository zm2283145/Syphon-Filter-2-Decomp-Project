#include "sf/recovered.h"

void iCASCopyRequestList(uint8_t *req)
{
    extern struct { uint8_t count; int *list; } mCASRtBuf;
    extern uint8_t mActFlagList[];
    int i;
    mCASRtBuf.count = req[0];
    for (i = 0; i < req[0]; i++) {
        if (!mActFlagList[(*(int **)(req + 4))[i]]) {
            mActFlagList[(*(int **)(req + 4))[i]] = 1;
            mCASRtBuf.list[i] = (*(int **)(req + 4))[i];
        } else {
            mCASRtBuf.list[i] = 0;
        }
        (*(int **)(req + 4))[i] = 0;
    }
    req[0] = 0;
}
