#include "sf/recovered.h"

/* SwapExec (SYPHON.MAP name by position: SwapCancel, SwapExec, SwapStart). Polls the CD shell during a disc swap: lid-
 * open / insert-disc messages (gStringTable[30]/[31]), CdControl standby, then on a data disc CdSearchFile of the swap
 * disc's key file (gCdKeyFile[disc]); on success records gCurrentDisc, clears gMovieCount, FileCloseFog and
 * SwapCancel, else iStopCD. While started it shows gStringTable[28 + disc] (or the 'error' string, authored name
 * mSwapErrorText) in the swap window. Adapted from the SF3 main-b source. */

void SwapExec(void)
{
    typedef struct SfSwapState {
        uint8_t disc : 1;
        uint8_t busy : 1;
        uint8_t started : 1;
        uint8_t opened : 1;
    } SfSwapState;
    typedef struct SfInterfaceView {
        int32_t word_00[4];
        int32_t swap_window_10;
    } SfInterfaceView;
    extern SfSwapState mSwapState;
    extern int8_t gCurrentDisc;
    extern uint8_t gMovieCount;
    extern SfInterfaceView gInterface;
    extern char *gStringTable[];
    extern char *gCdKeyFile[];
    extern char mSwapErrorText[8];
    extern int32_t CdGetDiskType(void);
    extern void SwapCancel(void);
    extern void FileCloseFog(void);
    extern void TextAddString(int32_t window, char *text, int32_t time, int32_t flags);
    SfCdLocation param[2];
    SfCdFileInfo file;
    uint8_t status;
    int32_t opened;

    param[0].byte[0] = 0;
    if (CdSync(1, 0) != 2) {
        return;
    }
    CdControl(1, param, cdResult);
    status = cdResult[0];
    opened = status & 0x10;
    if (opened) {
        if (!mSwapState.opened) {
            mSwapState.busy = 0;
            mSwapState.opened = 1;
            gCurrentDisc = -1;
        }
    } else {
        if (!(status & 2) && !mSwapState.busy) {
            CdControl(7, param, 0);
        }
        if (mSwapState.opened) {
            mSwapState.opened = 0;
            TextAddString(gInterface.swap_window_10, gStringTable[30], 160, 0);
        }
    }
    if (!mSwapState.busy && !opened && (status & 2)) {
        if (CdGetDiskType() == 2 && CdSearchFile(&file, gCdKeyFile[mSwapState.disc])) {
            if (gCurrentDisc != mSwapState.disc) {
                gCurrentDisc = mSwapState.disc;
                gMovieCount = 0;
                FileCloseFog();
            }
            SwapCancel();
        } else {
            int32_t w = gInterface.swap_window_10;
            if (!mSwapState.started) {
                TextAddString(w, gStringTable[31], 80, 0);
            }
            mSwapState.busy = 1;
            iStopCD();
        }
    }
    if (mSwapState.started && (opened || mSwapState.busy)) {
        char *text;
        int32_t cur;
        int32_t window;
        switch (mSwapState.disc) {
        case 0:
            text = gStringTable[28];
            break;
        case 1:
            text = gStringTable[29];
            break;
        default:
            text = mSwapErrorText;
            break;
        }
        cur = gInterface.swap_window_10;
        if (cur == -1) {
            window = TextAddWindow(-140, -6, 280, 25);
            gInterface.swap_window_10 = window;
        } else {
            window = cur;
        }
        TextSetWindowJustification(window, 0);
        TextAddString(window, text, -1, 0);
        mSwapState.started = 0;
    }
}
