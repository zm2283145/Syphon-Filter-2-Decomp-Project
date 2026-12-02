#include "sf/recovered.h"

void sf3_npc_crouch_request_action(int32_t index, uint32_t action);

void npcCrouchRelease(const uint8_t *input)
{
    uint8_t *state = (uint8_t *)(uintptr_t)
        *(const SfAddress *)(input + 28);

    if (*(uint32_t *)state & 0x80) {
        if (!(*(uint32_t *)(state + 4) & 0x200))
            sf3_npc_crouch_request_action(
                (int32_t)*(const int16_t *)(input + 2), 12);
    } else {
        *(uint32_t *)(state + 4) |= 0x200;
    }

    state[22] = 255;
    *(uint32_t *)(state + 4) &= ~0x100u;
}
