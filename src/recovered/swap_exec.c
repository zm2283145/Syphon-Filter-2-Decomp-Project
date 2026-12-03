#include "sf/recovered.h"

/* SwapExec: SYPHON.MAP name by position (SwapCancel, SwapExec, SwapStart order as in SF2). Polls the CD shell during a disc swap: CdSync/CdControl status, 'open the lid' and 'insert disc' messages (gStringTable[32/34/35]), CdGetDiskType check, then iStopCD. The window/else copy reproduces retail's lw a0 + move s0,a0; the 32-byte parameter buffer matches the 64-byte frame; gCurrentDisc is lui-addressed (--absolute-externs). */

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
extern SfInterfaceView gInterface;
extern char *gStringTable[];
extern int32_t CdGetDiskType(void);
extern void SwapCancel(void);
extern void TextAddString(int32_t window, char *text, int32_t time, int32_t flags);

void SwapExec(void)
{
    SfCdLocation param[8];
    uint8_t status;
    int32_t opened;

    param[0].byte[0] = 0;
    if (CdSync(1, 0) != 2) {
        return;
    }
    CdControl(1, param, sf3_stream_cd_result);
    status = sf3_stream_cd_result[0];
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
            TextAddString(gInterface.swap_window_10, gStringTable[34], 160, 0);
        }
    }
    if (!mSwapState.busy && !opened && (status & 2)) {
        if (CdGetDiskType() == 2) {
            SwapCancel();
        } else {
            int32_t w = gInterface.swap_window_10;
            if (!mSwapState.started) {
                TextAddString(w, gStringTable[35], 80, 0);
            }
            mSwapState.busy = 1;
            iStopCD();
        }
    }
    if (mSwapState.started && (opened || mSwapState.busy)) {
        char *text;
        int32_t cur = gInterface.swap_window_10;
        int32_t window;
        text = gStringTable[32];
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
