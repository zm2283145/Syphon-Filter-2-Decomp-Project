#include "sf/recovered.h"

typedef struct TitleMpControllerEntry {
    int32_t choice_count;
    uint8_t *setting;
    uint8_t *label;
} TitleMpControllerEntry;

extern uint8_t mMpPlayerHStrings[], mStrings[];

TitleMpControllerEntry mMpControllerEntries[18] = {
    {6, mStrings + 0x114, mMpPlayerHStrings},
    {6, mStrings + 0x118, mMpPlayerHStrings + 0x08},
    {6, mStrings + 0x11C, mMpPlayerHStrings + 0x10},
    {6, mStrings + 0x120, mMpPlayerHStrings + 0x18},
    {6, mStrings + 0x124, mMpPlayerHStrings + 0x20},
    {6, mStrings + 0x128, mMpPlayerHStrings + 0x28},
    {6, mStrings + 0x12C, mMpPlayerHStrings + 0x30},
    {6, mStrings + 0x130, mMpPlayerHStrings + 0x38},
    {4, mStrings + 0x138, mMpPlayerHStrings + 0x48},
    {6, mStrings + 0x114, mMpPlayerHStrings + 0x58},
    {6, mStrings + 0x118, mMpPlayerHStrings + 0x60},
    {6, mStrings + 0x11C, mMpPlayerHStrings + 0x68},
    {6, mStrings + 0x120, mMpPlayerHStrings + 0x70},
    {6, mStrings + 0x124, mMpPlayerHStrings + 0x78},
    {6, mStrings + 0x128, mMpPlayerHStrings + 0x80},
    {6, mStrings + 0x12C, mMpPlayerHStrings + 0x88},
    {6, mStrings + 0x130, mMpPlayerHStrings + 0x90},
    {4, mStrings + 0x138, mMpPlayerHStrings + 0xA0},
};
