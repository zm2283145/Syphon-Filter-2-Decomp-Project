#include "sf/recovered.h"

void NPCRecordPlayerSighting(uint8_t *npc)
{
    extern struct { uint8_t *gobj; uint8_t unknown_04[0x558]; } gPlayerInfo[];
    extern SfOffset4 pcPos;
    uint32_t *ai = *(uint32_t **)(npc + 28);
    int32_t id;

    if (!ai)
        return;
    if (!(ai[0] & 0x80))
        return;
    if (*(int16_t *)(*(uint8_t **)(npc + 24) + 8) <= 0)
        return;
    if (ai[1] & 0x1000000)
        return;
    id = **(int16_t **)(npc + 20);
    if (id < 0 || id == *(int16_t *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && id == *(int16_t *)(gPlayerInfo[1].gobj + 2))) {
        **(SfOffset4 **)(*(uint8_t **)(npc + 28) + 8) = pcPos;
    } else {
        SfFrame *frame = *(SfFrame **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 12);
        int32_t *sighting = *(int32_t **)(*(uint8_t **)(npc + 28) + 8);
        sighting[0] = frame->x_14;
        sighting[1] = frame->y_18;
        sighting[2] = frame->z_1c;
        sighting[1] = -sighting[1];
    }
    *(int16_t *)(*(uint8_t **)(*(uint8_t **)(npc + 28) + 8) + 42) = 100;
}
