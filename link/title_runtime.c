#include <stdint.h>

uint8_t mFileList[15][40];
uint8_t mFilenameLetters[8][4];
int32_t mNewMenu;
struct { int16_t item, mode; } mTitleModeStack[10];
struct { int16_t x, y, w, h; } mTitleSelection[6];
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
