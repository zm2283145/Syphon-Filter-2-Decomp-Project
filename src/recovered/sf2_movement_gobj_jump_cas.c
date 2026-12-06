#include "sf/recovered.h"

/* MovementGobjJumpCAS: SYPHON.MAP name. Jump request for a moving gobj: clears the friendly-edge states 4, 21 and 6,
 * then picks the jump action from the movement flags (+340 of the movement info): 26 for flags 0x1800 / 0x10, 27 for
 * 0xC00000 / 0x200000, 25 for 0x18000 / 0x40 (both bits of a pair first, then the single bits). Action 26/27 set edge
 * state 4/21; action 25 sets edge state 6 and copies the position block (+0..+15) into the jump target (+344 -> +244)
 * with its height clamped to the ledge (+262, or +266 - 6). The action is then requested through CASRequestAction. */
void MovementGobjJumpCAS(int16_t id)
{
    typedef struct { int32_t w[4]; } Block16;
    extern void FriendlyGobjEdgeProcess(uint8_t *gobj, int32_t state, int32_t on);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint32_t action = 0;
    uint8_t *mi;

    if (gobj == 0)
        return;
    mi = *(uint8_t **)(gobj + 12);
    if (mi == 0 || *(uint8_t **)(mi + 344) == 0)
        return;
    FriendlyGobjEdgeProcess(gobj, 4, 0);
    FriendlyGobjEdgeProcess(gobj, 21, 0);
    FriendlyGobjEdgeProcess(gobj, 6, 0);
    {
        uint32_t flags = *(uint32_t *)(*(uint8_t **)(gobj + 12) + 340);

        if ((flags & 0x1800) == 0x1800)
            action = 26;
        else if ((flags & 0xC00000) == 0xC00000)
            action = 27;
        else if ((flags & 0x18000) == 0x18000)
            action = 25;
        else if (flags & 0x10)
            action = 26;
        else if (flags & 0x200000)
            action = 27;
        else if (flags & 0x40)
            action = 25;
    }
    switch (action) {
    case 26:
        FriendlyGobjEdgeProcess(gobj, 4, 1);
        break;
    case 27:
        FriendlyGobjEdgeProcess(gobj, 21, 1);
        break;
    case 25:
        FriendlyGobjEdgeProcess(gobj, 6, 1);
        {
            uint8_t *m = *(uint8_t **)(gobj + 12);
            int32_t ledge = *(int16_t *)(m + 262);
            int32_t top = *(int16_t *)(m + 266);
            Block16 pos = *(Block16 *)m;
            int32_t below = top - 6;

            if (top - 38 < ledge)
                pos.w[1] = ledge;
            else
                pos.w[1] = below;
            *(Block16 *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 244) = pos;
        }
        break;
    }
    if (action != 0)
        CASRequestAction(*(int16_t *)(gobj + 2), action);
}
