#include "sf/recovered.h"

/* iSetupMpPlayer reserves 50 bytes per player's string in PAL. */
extern uint8_t mMpPlayerHandicapString[];
uint8_t *mMpPlayerHandicapPtr[2] = {
    mMpPlayerHandicapString,
    mMpPlayerHandicapString + 50,
};
