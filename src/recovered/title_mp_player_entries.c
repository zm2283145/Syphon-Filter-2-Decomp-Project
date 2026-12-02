#include "sf/recovered.h"

typedef struct TitleMpPlayerEntry {
    int32_t value;
    uint8_t *setting;
    uint8_t *label;
} TitleMpPlayerEntry;

extern uint8_t mMpPlayerHStrings[], mStrings[];
extern int32_t mMpPlayerHandicapPtr[2];

TitleMpPlayerEntry mMpPlayerEntries[12] = {
    {0, mStrings + 0xF0, mMpPlayerHStrings},
    {7, (uint8_t *)&mMpPlayerHandicapPtr[0], mMpPlayerHStrings + 4},
    {2, mStrings + 0xF8, mMpPlayerHStrings + 8},
    {2, mStrings + 0xFC, mMpPlayerHStrings + 0x14},
    {0, mStrings + 0x104, mMpPlayerHStrings + 0x2C},
    {0, mStrings + 0x108, mMpPlayerHStrings + 0x30},
    {0, mStrings + 0xF0, mMpPlayerHStrings + 0x58},
    {7, (uint8_t *)&mMpPlayerHandicapPtr[1], mMpPlayerHStrings + 0x5C},
    {2, mStrings + 0xF8, mMpPlayerHStrings + 0x60},
    {2, mStrings + 0xFC, mMpPlayerHStrings + 0x6C},
    {0, mStrings + 0x104, mMpPlayerHStrings + 0x84},
    {0, mStrings + 0x108, mMpPlayerHStrings + 0x88},
};
