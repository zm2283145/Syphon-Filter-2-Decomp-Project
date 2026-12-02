#include "sf/recovered.h"

typedef struct TitleMpOptionEntry {
    int32_t value;
    uint8_t *setting;
    uint8_t *label;
} TitleMpOptionEntry;

extern uint8_t mMpMainHStrings[], mStrings[];
extern int32_t mMpSfxPtr, mMpMusicPtr, mMpVoicePtr;

TitleMpOptionEntry mMpOptionsEntries[7] = {
    {2, mStrings + 0xBC, mMpMainHStrings},
    {8, mStrings + 0xC8, mMpMainHStrings + 0x18},
    {7, (uint8_t *)&mMpSfxPtr, mMpMainHStrings + 0x30},
    {7, (uint8_t *)&mMpMusicPtr, mMpMainHStrings + 0x34},
    {7, (uint8_t *)&mMpVoicePtr, mMpMainHStrings + 0x38},
    {3, mStrings + 0xE4, mMpMainHStrings + 0x3C},
    {0, mStrings + 0xEC, mMpMainHStrings + 0x48},
};
