#include "sf/recovered.h"

uint32_t npcAreYouACop(char *npc)
{
    int32_t offset = *(int16_t *)(npc + 2) * 76;
    uint8_t *base = gameObjectsInfo;
    uint8_t *info = (uint8_t *)((uint32_t)offset + (uint32_t)base);
    uint32_t flags;
    if (info[0x2a] == 24)
        flags = *(uint32_t *)(info + 0x28) >> 8;
    else
        flags = *(uint16_t *)(*(char **)(npc + 0x1c) + 6);
    return flags & 1;
}
