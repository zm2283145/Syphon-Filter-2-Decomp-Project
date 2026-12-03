#include "sf/recovered.h"

void NPCRadio(uint8_t *npc, int32_t mode)
{
    extern struct { uint8_t *gobj; uint8_t unknown_04[0x558]; } gPlayerInfo[];
    extern void CASRequestAction(int id, int action);
    int32_t id;

    if (npc != gPlayerInfo[0].gobj && npc != gPlayerInfo[1].gobj
        && !(**(uint32_t **)(npc + 28) & 0x80))
        return;
    id = *(int16_t *)(npc + 2);
    switch (mode) {
    case 0:
        CASRequestAction(id, 99);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 48) = 0;
        *(uint32_t *)(*(uint8_t **)(npc + 28) + 4) &= ~0x100000;
        break;
    case 1:
        CASRequestAction(id, 146);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 48) = 146;
        *(uint32_t *)(*(uint8_t **)(npc + 28) + 4) |= 0x100000;
        break;
    case 2:
        CASRequestAction(id, 145);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 48) = 145;
        *(uint32_t *)(*(uint8_t **)(npc + 28) + 4) |= 0x100000;
        break;
    case 3:
        CASRequestAction(id, 93);
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 48) = 0;
        *(uint32_t *)(*(uint8_t **)(npc + 28) + 4) &= ~0x100000;
        break;
    }
}
