#include <stdint.h>

uint8_t mFileList[15][40];
int32_t mNewMenu;
struct { int16_t item, mode; } mTitleModeStack[10];
struct { int16_t x, y, w, h; } mTitleSelection[6];
uint8_t *mData;
char mMpScoreString[32], mMpTimeString[32], mMpSfxString[32];
char mMpMusicString[32], mMpVoiceString[32], mMpPlayerHandicapString[2][20];
char *mMpPlayerHStrings[44], *mMpMainHStrings[20], *mStrings[126];
__asm__(".globl playerNameString\n.set playerNameString, mStrings + 0x108\n"
        ".size playerNameString, 4");
