#include "sf/recovered.h"

/* TITLE.OVL routines recovered by agent ovl-a.  Function and global names are
 * the prototype SYPHON.MAP names. */

void iReinitMpInfo(void)
{
    typedef struct { uint8_t unknown_00[40]; int32_t word[7]; } SfMpGameInfo68;
    extern SfMpGameInfo68 gMpGameInfo[];
    SfMpGameInfo68 *info;
    int32_t i;
    for (i = 0; i < 2; i++) {
        info = &gMpGameInfo[i];
        info->word[0] = 0;
        info->word[1] = 0;
        info->word[2] = 0;
        info->word[3] = 0;
        info->word[4] = 0;
        info->word[5] = 0;
        info->word[6] = 0;
    }
}


void iLeaveMpMain(void)
{
    extern uint8_t *mData;
    uint8_t *rows = mData + 0x1E4C4;
    int32_t index;
    for (index = 0; index < 20; index++) {
        uint8_t *row = rows + index * 44;
        row[22] = 0;
        row[21] = 0;
        row[20] = 0;
        if (*(SfAddress *)(row + 40)) {
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, row);
        }
    }
}

void iLeaveMpPlayer(int32_t player)
{
    extern uint8_t *mData;
    uint8_t *rows = mData + (player * 1232 + 0x1E834);
    uint32_t index;
    for (index = 0; index < 28; index++) {
        uint8_t *row = rows + index * 44;
        row[22] = 0;
        row[21] = 0;
        row[20] = 0;
        if (*(SfAddress *)(row + 40)) {
            EGSDisplayDeleteSprite((uint8_t *)(uintptr_t)gTextCamera, row);
        }
    }
}

/* Same routine as MENU.OVL iCreateMultiString (overlay_menu_round108.c); the
 * TITLE.OVL copy carries a Title_ prefix because manifest names are unique. */
void Title_iCreateMultiString(int32_t count, char *buffer, char **locations, ...)
{
    extern char titleIndentedStringFormat[];
    extern int32_t sprintf(char *destination, const char *format, ...);
    SfAddress *args = (SfAddress *)(&locations + 1);
    while (count-- > 0) {
        args++;
        *locations = buffer;
        buffer += sprintf(buffer, titleIndentedStringFormat, (char *)(uintptr_t)args[-1]) + 1;
        locations++;
    }
}

void iInitializeNamer(void)
{
    extern uint8_t *mData;
    extern uint8_t mFilenameLetters[8][4];
    extern SfAddress mNamerEntries;
    extern SfAddress TextReplaceString(SfAddress text, uint8_t *replacement);
    int32_t i;
    for (i = 0; i < 8; i++) {
        uint8_t letter = mData[i + 0x9A44];
        if (letter == 0) {
            break;
        }
        if (letter == ' ') {
            mFilenameLetters[i][1] = '_';
        } else {
            mFilenameLetters[i][1] = letter;
        }
        ((SfAddress *)(uintptr_t)(&mNamerEntries)[5])[i] =
            TextReplaceString(((SfAddress *)(uintptr_t)(&mNamerEntries)[5])[i],
                              mFilenameLetters[i]);
    }
}

int32_t iVerifyFileBuffers(void)
{
    extern uint8_t *mData;
    extern int32_t *mCardErrors;
    extern int32_t memcmp(const void *first, const void *second, int32_t size);
    extern void iOperationFlush(void);
    extern void iTitleRestart(void);
    extern void iQuery(void *, int, int, int);
    void (*callback)(int32_t);
    if (memcmp(mData + 4, mData + 0x4004, *(int32_t *)(mData + 0x9A84)) == 0) {
        return 1;
    }
    iOperationFlush();
    if (++*(int32_t *)(mData + 0x9A80) < 10) {
        callback = *(void (**)(int32_t))(mData + 0x9A8C);
        if (callback) {
            callback(1);
            return 0;
        }
    }
    iTitleRestart();
    iQuery((void *)(uintptr_t)mCardErrors[2], 1, 0, 0);
    return 0;
}