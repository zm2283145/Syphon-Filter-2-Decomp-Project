#include "sf/recovered.h"

/* MovementGobjCrouchCAS: SYPHON.MAP name (ported from the SF3 main-a match) (376 bytes in both games). CAS callback for crouching:
 * on the crouch action (78) a crouched object (flag bit 1) stands up (action 28) - for a player only when not on an
 * edge state 6 and FriendlyGobjEdgeProcess(gobj, 2, 1) allows it - and a standing one without flag bit 20 crouches
 * (action 12). For any other action the crouch is re-requested while the movement state (+344 +56) is 6, 9 or 10. */
void MovementGobjCrouchCAS(int16_t id, int32_t action)
{
    auto inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
    
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info; /* name is a guess (second player info pointer) */
    extern uint8_t FriendlyGobjEdgeProcess(uint8_t *gobj, int32_t a, int32_t b);
    uint8_t *gobj = gGobjArray_l[id];
    int32_t state;

    if (action == 78) {
        if (iBitArrayTestBits(*(uint32_t **)(gobj + 16), 1)) {
            if ((gobj == gPlayerInfo || gobj == sf_gPlayer2Info)
                && *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 8) != 6
                && FriendlyGobjEdgeProcess(gobj, 2, 1))
                CASRequestAction(id, 28);
        } else if (!iBitArrayTestBits(*(uint32_t **)(gobj + 16), 20)) {
            CASRequestAction(id, 12);
        }
    } else {
        state = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 56);
        if (state == 6 || (uint32_t)(state - 9) < 2)
            CASRequestAction(id, 78);
    }
}