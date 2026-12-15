#include <stdint.h>
#include "field_view.h"

uint8_t mFileList[15][40];
uint8_t D_80157370, mNumSyphonFiles, mSettingsExist;
uint16_t D_80157372;
uint32_t D_80157378;
#ifdef SF_ENGLISH_PAL
/* iTitleStart clears 1296 bytes per border table in both English builds. */
uint32_t D_80157388[27][12], D_801578F8[54][6];
FIELD_VIEW(D_801575D8, D_80157388, 0x258, 4);
FIELD_VIEW(D_801575E8, D_80157388, 0x250, 4);
FIELD_VIEW(D_801578E0, D_80157388, 0x508, 4);
FIELD_VIEW(D_801578F0, D_80157388, 0x500, 4);
#else
uint32_t D_80157388[29][12], D_801578F8[58][6];
FIELD_VIEW(D_801575D8, D_80157388, 0x250, 4);
FIELD_VIEW(D_801575E8, D_80157388, 0x260, 4);
FIELD_VIEW(D_801578E0, D_80157388, 0x558, 4);
FIELD_VIEW(D_801578F0, D_80157388, 0x568, 4);
#endif
uint32_t D_80157E68[47][6];
FIELD_VIEW(D_801575A8, D_80157388, 0x220, 4);
FIELD_VIEW(D_801575B8, D_80157388, 0x230, 4);
FIELD_VIEW(D_80157738, D_80157388, 0x3b0, 4);
FIELD_VIEW(D_80157740, D_80157388, 0x3b8, 4);
FIELD_VIEW(D_80157A58, D_801578F8, 0x160, 4);
FIELD_VIEW(D_80157A70, D_801578F8, 0x178, 4);
FIELD_VIEW(D_80157A74, D_801578F8, 0x17c, 4);
FIELD_VIEW(D_80157AEC, D_801578F8, 0x1f4, 4);
FIELD_VIEW(D_80157B30, D_801578F8, 0x238, 4);
FIELD_VIEW(D_80157B34, D_801578F8, 0x23c, 4);
uint32_t mMovieInterruptTime;
int32_t mStartLevel;
struct { int32_t type; int32_t *label; uint8_t *text; } mLevelEntries[21];
FIELD_VIEW(D_801582F8, mLevelEntries, 0, 252);
FIELD_VIEW(tallyLabels, mLevelEntries, 0, 252);
uint8_t mFilenameLetters[8][4];
int32_t mNewMenu;
struct { int16_t item, mode; } mTitleModeStack[10];
struct { int16_t x, y, w, h; } mTitleSelection[6];
struct { uint32_t header[4], xy[4]; } mCursorPoly[2];
#define WORD_VIEW(name, table, offset) \
    __asm__(".globl " #name "\n.set " #name ", " #table " + " #offset "\n.size " #name ", 4")
WORD_VIEW(D_801584D8, mCursorPoly, 16);
WORD_VIEW(D_801584DC, mCursorPoly, 20);
WORD_VIEW(D_801584E0, mCursorPoly, 24);
WORD_VIEW(D_801584E4, mCursorPoly, 28);
WORD_VIEW(D_801584F8, mCursorPoly, 48);
WORD_VIEW(D_801584FC, mCursorPoly, 52);
WORD_VIEW(D_80158500, mCursorPoly, 56);
WORD_VIEW(D_80158504, mCursorPoly, 60);
WORD_VIEW(D_80158558, mTitleSelection, 32);
WORD_VIEW(D_8015855C, mTitleSelection, 36);
WORD_VIEW(D_80158560, mTitleSelection, 40);
WORD_VIEW(D_80158564, mTitleSelection, 44);
#undef WORD_VIEW
uint8_t *mData;
char mMpScoreString[32], mMpTimeString[32], mMpSfxString[32];
char mMpMusicString[32], mMpVoiceString[32], mMpPlayerHandicapString[2][20];
char *mMpPlayerHStrings[44], *mMpMainHStrings[20], *mStrings[126];
FIELD_VIEW(mMpOffString, mStrings, 0x10, 4);
FIELD_VIEW(D_80158684, mStrings, 0x14, 4);
FIELD_VIEW(D_8015868C, mStrings, 0x1c, 4);
FIELD_VIEW(D_80158690, mStrings, 0x20, 4);
FIELD_VIEW(D_80158694, mStrings, 0x24, 4);
FIELD_VIEW(D_80158698, mStrings, 0x28, 4);
FIELD_VIEW(mMpLockedString, mStrings, 0x2c, 4);
FIELD_VIEW(D_8015873C, mStrings, 0xcc, 4);
FIELD_VIEW(D_80158758, mStrings, 0xe8, 4);
FIELD_VIEW(titleMpPlayerSource, mStrings, 0xf4, 4);
FIELD_VIEW(D_80158780, mStrings, 0x110, 4);
FIELD_VIEW(D_801587AC, mStrings, 0x13c, 8);
FIELD_VIEW(D_801587D4, mStrings, 0x164, 4);
FIELD_VIEW(D_801587D8, mStrings, 0x168, 4);
FIELD_VIEW(D_801587DC, mStrings, 0x16c, 4);
FIELD_VIEW(D_801587EC, mStrings, 0x17c, 4);
FIELD_VIEW(D_801587F0, mStrings, 0x180, 4);
FIELD_VIEW(D_801587F4, mStrings, 0x184, 4);
FIELD_VIEW(D_80158804, mStrings, 0x194, 4);
FIELD_VIEW(D_80158808, mStrings, 0x198, 4);
FIELD_VIEW(D_8015880C, mStrings, 0x19c, 4);
/* iSetupTally copies the five four-byte slots at indices 117 through 121. */
FIELD_VIEW(tallyShortLabels, mStrings, 0x1d4, 20);
/* Two chooser prompts and one save string. The final suffix word is unclaimed. */
char *D_80158868, *D_8015886C, *D_80158870;
FIELD_VIEW(tallyStatsHeading, mStrings, 0x1e8, 8);
FIELD_VIEW(mSettingsFile, mStrings, 0x1f4, 4);
__asm__(".globl playerNameString\n.set playerNameString, mStrings + 0x108\n"
        ".size playerNameString, 4");
__asm__(".globl mCardErrorArray\n.set mCardErrorArray, mStrings + 0x144\n.size mCardErrorArray, 4\n"
        ".globl mSavePromptString\n.set mSavePromptString, mStrings + 0x178\n.size mSavePromptString, 4\n"
        ".globl mNamerPromptString\n.set mNamerPromptString, mStrings + 0x1a0\n.size mNamerPromptString, 4\n"
        ".globl mMpModelNamesSource\n.set mMpModelNamesSource, mStrings + 0x30\n.size mMpModelNamesSource, 4");
