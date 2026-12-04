#include "sf/recovered.h"

/* SwapStart (SYPHON.MAP name by position, between SwapExec and CheckStreamRequests; port of SF3 main-b). Asks the CD
 * drive (CdSync / CdlNop status) whether the shell was opened and compares the requested disc with the current one;
 * when a swap is needed it records the disc in mSwapState and optionally pushes system state 13. mSwapState, gCurrentDisc
 * and cdResult are SF2 MAP names (the prototype body opened a text window instead). */

int32_t SwapStart(int32_t disc, int32_t push)
{
    extern SfSwapState mSwapState;
    extern int8_t gCurrentDisc;
    SfCdLocation param;
    int32_t changed = 0;
    int32_t opened = 0;

    param.byte[0] = 0;
    if (CdSync(0, 0) == 5) {
        changed = 1;
        opened = 1;
    }
    CdControl(1, &param, cdResult);
    if (cdResult[0] & 0x10) {
        changed = 1;
        opened = 1;
    }
    if (gCurrentDisc != disc) {
        changed = 1;
    }
    if (changed || push) {
        mSwapState.disc = disc;
        mSwapState.busy = 0;
        mSwapState.started = 1;
        if (opened) {
            gCurrentDisc = -1;
            mSwapState.opened = 1;
        } else {
            mSwapState.opened = 0;
        }
        if (push) {
            SysStatePush(13);
        }
    }
    return changed;
}