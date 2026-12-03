#include "sf/recovered.h"

/* TargetAcquireNoneCAS: SYPHON.MAP name. Animation callback: event 66 marks the target-mode release pending and queues
 * iTargetModeRelCB five frames later; any other event re-acquires in mode 2. */
void TargetAcquireNoneCAS(int16_t id, int event)
{
    extern void TargetAcquire(uint8_t *gobj, int mode);
    extern void iTargetModeRelCB(uint8_t *gobj);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    if (event == 66) {
        *(uint8_t *)(*(uint8_t **)(gobj + 32) + 1354) = 1;
        EGSDisplayQueueInterrupt((SfAddress)iTargetModeRelCB, 5, (uint32_t)gobj);
    } else {
        TargetAcquire(gobj, 2);
    }
}