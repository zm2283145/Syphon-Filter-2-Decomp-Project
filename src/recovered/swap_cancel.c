#include "sf/recovered.h"

/* SwapCancel: SYPHON.MAP name (gInterface, gSystemState from the same map); ported from SF3 main-b. gcc-2.7.2-psx. */

void SwapCancel(void)
{
    typedef struct SfInterfaceView {
        int32_t word_00[4];
        int32_t swap_window_10;
    } SfInterfaceView;
    extern SfInterfaceView gInterface;
    extern int32_t sf_system_state __asm__("gSystemState");
    TextRemoveWindowNow(gInterface.swap_window_10);
    gInterface.swap_window_10 = -1;
    if (sf_system_state == 13)
        SysStatePop();
}
