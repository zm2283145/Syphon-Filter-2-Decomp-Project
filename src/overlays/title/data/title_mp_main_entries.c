#include "sf/recovered.h"

typedef struct TitleMpMainEntry {
    int32_t state;
    uint8_t *value;
    uint8_t *label;
} TitleMpMainEntry;

extern uint8_t mMpMainHStrings[], mStrings[];
extern int32_t mMpScorePtr;

TitleMpMainEntry mMpMainEntries[3] = {
    {0, mStrings + 0xA0, mMpMainHStrings},
    {0, (uint8_t *)&mMpScorePtr, mMpMainHStrings + 4},
    {0, mStrings + 0xAC, mMpMainHStrings + 12},
};
