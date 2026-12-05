#include "sf/recovered.h"

/* TITLE.OVL iExecuteNamer (SYPHON.MAP order); globals decoded from the retail
 * TITLE.OVL bytes. */

void iExecuteNamer(void)
{
    extern void SysPlaySong(int32_t song, int32_t a, int32_t b, int32_t c);
    extern void iQuery(void *, int, int, int);
    extern void iTitlePopMode(void);
    extern int32_t iCardFileExist(void);
    extern void iCardCheckError(int32_t error);
    extern void titleBeginLevel(int32_t level);
    extern uint8_t mFilenameLetters[][4];
    extern uint8_t *mData;
    extern SfAddress mStrings;
    int32_t last = -1;
    int32_t i;

    SysPlaySong(5, 1, 0, 0);
    for (i = 0; i < 8; i++) {
        uint8_t c = mFilenameLetters[i][1];

        if (c == '_') {
            mData[i + 0x9A44] = ' ';
        } else {
            mData[i + 0x9A44] = c;
            last = i;
        }
    }
    if (last >= 0) {
        last++;
        if (last < 8)
            mData[last + 0x9A44] = 0;
        iTitlePopMode();
        if (iCardFileExist())
            iCardCheckError(6);
        else
            titleBeginLevel(5);
    } else {
        iQuery((void *)(uintptr_t)(&mStrings)[105], 1, 0, 0);
    }
}
