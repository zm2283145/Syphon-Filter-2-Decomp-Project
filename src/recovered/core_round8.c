#include "sf/recovered.h"

/* Partial views of observed retail fields; original layouts are unknown. */

uint8_t *EGSListFind(const uint8_t *list, const uint8_t *end, uint32_t value)
{
    uint8_t *node = (uint8_t *)(uintptr_t)*(const uint32_t *)list;
    while (node) {
        if (node == end || *(uint32_t *)node == value)
            return node;
        node = (uint8_t *)(uintptr_t)*(uint32_t *)(node + 8);
    }
    return 0;
}

void BFSet(uint32_t *dst, const uint32_t *src, int32_t bits)
{
    int32_t index = bits >> 5;
    int32_t end = -1;
    do {
        dst[index] |= src[index];
        --index;
    } while (index != end);
}

uint32_t BFCompEQ(const uint32_t *data, const uint32_t *mask, int32_t bits)
{
    int32_t index = bits >> 5;
    int32_t current = index;
    uint32_t count = 0;
    int32_t end = -1;
    do {
        if ((data[current] & mask[current]) == mask[current])
            ++count;
        --current;
    } while (current != end);
    return count == (uint32_t)(index + 1);
}

uint8_t BFCompNZ(const uint32_t *data, const uint32_t *mask, int32_t bits)
{
    int32_t current = bits >> 5;
    uint32_t count = 0;
    int32_t end = -1;
    do {
        if (data[current] & mask[current])
            ++count;
        --current;
    } while (current != end);
    return count;
}

void npcForcePath(const uint8_t *gobj, uint8_t path)
{
    uint8_t *npc = (uint8_t *)(uintptr_t)*(const uint32_t *)(gobj + 28);
    uint32_t flags = *(uint32_t *)npc | 0x08800000;
    *(uint32_t *)npc = flags & 0xcffcffff;
    if (flags & 0x100)
        *(uint32_t *)(npc + 4) |= 0x2000;
    npc[21] = path;
}
