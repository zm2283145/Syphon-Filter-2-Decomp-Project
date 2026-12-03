#include "sf/recovered.h"

/* iTargetModeRelCB: SYPHON.MAP name. Display-interrupt callback: if the target-mode release is pending, re-acquire in
 * mode 2; then clear the pending flag (player info +1354) and the object's 0x800000 state bit. */
void iTargetModeRelCB(uint8_t *gobj)
{
    extern void TargetAcquire(uint8_t *gobj, int mode);

    uint8_t *self = gobj;

    if (*(uint8_t *)(*(uint8_t **)(gobj + 32) + 1354))
        TargetAcquire(gobj, 2);
    *(uint8_t *)(*(uint8_t **)(self + 32) + 1354) = 0;
    **(uint32_t **)(self + 20) &= ~0x800000;
}