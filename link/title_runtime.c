#include <stdint.h>

uint8_t mFileList[15][40];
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
__asm__(".globl playerNameString\n.set playerNameString, mStrings + 0x108\n"
        ".size playerNameString, 4");
__asm__(".globl mCardErrorArray\n.set mCardErrorArray, mStrings + 0x144\n.size mCardErrorArray, 4\n"
        ".globl mSavePromptString\n.set mSavePromptString, mStrings + 0x178\n.size mSavePromptString, 4\n"
        ".globl mNamerPromptString\n.set mNamerPromptString, mStrings + 0x1a0\n.size mNamerPromptString, 4\n"
        ".globl mMpModelNamesSource\n.set mMpModelNamesSource, mStrings + 0x30\n.size mMpModelNamesSource, 4");
