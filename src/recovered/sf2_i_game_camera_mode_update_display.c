#include "sf/recovered.h"

int iGameCameraModeUpdateDisplay(uint8_t *camera)
{
    extern int iGameCameraModeUpdateDisplay_ScratchPad(uint8_t *camera);
    SF_SCRATCHPAD_ASM_CALL1(iGameCameraModeUpdateDisplay_ScratchPad, camera);
    return 1;
}
