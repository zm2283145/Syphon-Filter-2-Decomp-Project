#include "sf/recovered.h"

/* NPCIncapacitate: SYPHON.MAP name. Knocks the NPC out: clears its active bit, plays action 45, clears its AI state bits
 * 16-20, resets its target and LOS sighting, and removes its collision box if it has one (+28 state bit 0x8000). */
void NPCIncapacitate(int32_t id)
{
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    extern void NPCSetLOSFirstSeen_l(uint8_t *gobj, int32_t seen) __asm__("NPCSetLOSFirstSeen");
    extern void CobjRemoveCollisionBoxGobj_l(uint8_t *gobj) __asm__("CobjRemoveCollisionBoxGobj");
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    gobj[39] &= ~1;
    CASRequestAction_l(*(int16_t *)(gobj + 2), 45);
    *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 36) &= 0xFFE0FFFF;
    *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 28) + 8) + 46) = -1;
    **(int16_t **)(gobj + 20) = -1;
    NPCSetLOSFirstSeen_l(gobj, 0);
    if (**(uint32_t **)(gobj + 28) & 0x8000) {
        CobjRemoveCollisionBoxGobj_l(gobj);
        **(uint32_t **)(gobj + 28) &= ~0x8000;
    }
}