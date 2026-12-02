#include "sf/recovered.h"

void iSetupNamer(void)
{
    typedef struct FilenameLetter {
        uint8_t bytes[4];
    } FilenameLetter;
    extern const FilenameLetter mFilenameLettersDefault[1];
    extern FilenameLetter mFilenameLetters[8];
    extern int32_t mTitleModeStackDepth;
    int i = 0;
    const FilenameLetter *source = mFilenameLettersDefault;
    FilenameLetter *target = mFilenameLetters;

    for (; i < 8; i++)
        *target++ = *source;
    mTitleModeStackDepth = 0;
}
