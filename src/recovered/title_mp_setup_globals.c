#include "sf/recovered.h"

#define TITLE_DATA __attribute__((section(".data")))
extern uint8_t mMpArenaNamesSource[];
extern uint8_t mMpModelNamesSource[];
uint8_t *mMpArenaNames TITLE_DATA = mMpArenaNamesSource;
uint8_t *mMpModelNames TITLE_DATA = mMpModelNamesSource;
int32_t mMpArenasLoaded TITLE_DATA = 0;
int32_t mMpArenasUnlocked TITLE_DATA = 0;
int32_t mMpPlayersLoaded TITLE_DATA = 0;
int32_t mMpPlayersUnlocked TITLE_DATA = 0;
