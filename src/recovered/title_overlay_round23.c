#include "sf/recovered.h"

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
