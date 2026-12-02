#include "sf/recovered.h"

void iStartFirstLevel(int32_t shouldStart)
{
    extern int32_t titleLevelStartState;
    extern void titleBeginLevel(int32_t level);

    if (shouldStart != 0) {
        titleLevelStartState = 0;
        titleBeginLevel(11);
    }
}

void iExecuteLevel(void)
{
    extern int32_t titleModeWord;
    extern int32_t titleLevelStartState;
    extern int32_t titleSelectedLevel;
    extern void titleBeginLevel(int32_t level);
    extern void titleFinishLevelSelection(int32_t mode);

    titleLevelStartState = 0;
    titleSelectedLevel = titleModeWord;
    titleBeginLevel(11);
    titleFinishLevelSelection(0);
}

void iSetupMpPlayer(int32_t index)
{
    extern uint8_t titleMpPlayerEntries[];
    extern void *titleMpPlayerSource;
    extern void titleMpPlayerCopy(void *destination, void *source, int32_t size);

    titleMpPlayerCopy(&titleMpPlayerEntries[index * 20], titleMpPlayerSource, 100);
}
