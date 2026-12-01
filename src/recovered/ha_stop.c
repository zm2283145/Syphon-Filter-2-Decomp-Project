#include "sf/recovered.h"

int32_t EGSDisplayHAStop(uint8_t *owner, int32_t type)
{
    uint32_t callback, flags;
    SfDisplayHaView *payload = (SfDisplayHaView *)EGSDisplayGetHA(owner, type);
    if (!payload)
        return 45;
    if (payload->state_20 < 0) {
        callback = payload->callback;
        if (callback)
            ((void (*)(uint8_t *, uint32_t, uint32_t))(uintptr_t)callback)(
                owner, 0x80000000u, payload->word_24);
    }
    EGSListRemove((SfAddress *)(owner + 32),
                  (SfListNode *)(uintptr_t)payload->node);
    payload->type = -1;
    flags = payload->flags;
    payload->node = 0;
    payload->state_2c = -1;
    payload->flags = flags & 0xAFFFFFFFu;
    return 0;
}
