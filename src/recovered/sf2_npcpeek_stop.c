#include "sf/recovered.h"

/* NPCPeekStop: SYPHON.MAP name. Ends a peek: on the first call (state +40 == 32766) and unless the NPC is flagged
 * (bit 0x20000 of the word at +20), plays the peek-out animation 137, marks the state done and requests CAS action 45;
 * once the animation has finished it reloads when the ammo count (+38, 5 bits) is below 31, clears the walk flags,
 * waits 20 + (10 << rand()%4) ticks and clears the peek flag. */
void NPCPeekStop(uint8_t *npc)
{
    extern void npcForceReload(uint8_t *npc);
    extern void CASRequestAction(int id, int action);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);

    if (*(short *)(state + 40) == 32766) {
        if (!(**(uint32_t **)(npc + 20) & 0x20000)) {
            CASRequestAction(*(short *)(npc + 2), 137);
            *(int32_t *)(state + 48) = 137;
            *(short *)(state + 40) = 32767;
            *(uint32_t *)(ai + 4) &= ~1;
            CASRequestAction(*(short *)(npc + 2), 45);
        }
    } else if (!*(int32_t *)(state + 48)) {
        if (((struct { uint16_t ammo : 5; } *)(state + 38))->ammo < 31)
            npcForceReload(npc);
        *(uint32_t *)(state + 36) &= ~0x1f0000;
        *(*(uint8_t **)(npc + 12) + 258) = 3;
        *(short *)(state + 40) = (10 << (rand() & 3)) + 20;
        *(uint32_t *)(ai + 4) &= ~0x20000000;
    }
}