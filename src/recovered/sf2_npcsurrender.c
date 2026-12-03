#include "sf/recovered.h"

void NPCSurrender(uint8_t *npc)
{
    extern void WeaponDrop(uint8_t *, int);
    extern void CASRequestAction(int, int);
    uint8_t *ai = *(uint8_t **)(npc + 28);
    if (*(short *)(*(uint8_t **)(npc + 24) + 8) > 0 && !(*(int *)ai & 0x100000)) {
        CASRequestAction(*(short *)(npc + 2), 86);
        if (*(unsigned short *)(gameObjectsInfo + *(short *)(npc + 2) * 76 + 36) & 0x3f) {
            WeaponDrop(npc, 1);
            CASRequestAction(*(short *)(npc + 2), 38);
            *(int *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 36) &= ~0x1f0000;
        }
        *(int *)ai |= 0x100000;
    }
}
