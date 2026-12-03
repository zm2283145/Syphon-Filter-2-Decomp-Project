#include "sf/recovered.h"

/* iPlayerCheckGrenadeThrowInterruptionCallback: SYPHON.MAP name. Display-interrupt callback while a grenade throw is armed:
 * unless the throw was released (player info +52 bit 0x20), it re-queues itself once (clearing bit 0x10) and otherwise
 * flags the throw as interrupted. */
void iPlayerCheckGrenadeThrowInterruptionCallback(uint8_t *gobj)
{
    uint8_t *info = *(uint8_t **)(gobj + 32);
    uint32_t flags = *(uint32_t *)(info + 52);

    if (!(flags & 0x20)) {
        if (flags & 0x10) {
            *(uint32_t *)(info + 52) = flags & ~0x10;
            EGSDisplayQueueInterrupt((SfAddress)iPlayerCheckGrenadeThrowInterruptionCallback, 1, (uint32_t)gobj);
        } else {
            **(uint8_t **)(info + 24) = 1;
        }
    }
}