#include "sf/recovered.h"

/* Adapted from SF1 reconstructed C; all offsets are bounded retail observations. */
uint32_t EndFlash(uint8_t *flash)
{
    uint32_t result;
    *(uint32_t *)(uintptr_t)*(uint32_t *)(flash + 28) = 0;
    result = flash[10] & 0xEF;
    flash[10] = (uint8_t)result;
    return result;
}

int32_t EGSDisplaySetFogColor(uint8_t *state, const uint8_t *color)
{
    uint8_t value;
    value = color[0];
    state[16] = value;
    state[236] = value;
    value = color[1];
    state[17] = value;
    state[237] = value;
    value = color[2];
    state[18] = value;
    state[238] = value;
    return 0;
}

uint32_t EGSDisplayGetHAWithType(const uint8_t *owner, int32_t type)
{
    uint32_t node = *(const uint32_t *)(owner + 32);
    while (node) {
        uint32_t payload = *(const uint32_t *)(uintptr_t)node;
        if (type < 0 || *(const uint32_t *)(uintptr_t)(payload + 40) == (uint32_t)type)
            return payload;
        node = *(const uint32_t *)(uintptr_t)(node + 8);
    }
    return 0;
}

uint32_t AddFaceToFaceList(uint8_t *object, uint32_t *node)
{
    uint32_t head;
    node[0] = 0;
    head = *(uint32_t *)(uintptr_t)(*(uint32_t *)(object + 8) + 40);
    node[1] = head;
    *(uint32_t *)(uintptr_t)(*(uint32_t *)(object + 8) + 40) = (uint32_t)(uintptr_t)node;
    head = node[1];
    if (head)
        *(uint32_t *)(uintptr_t)head = (uint32_t)(uintptr_t)node;
    return 1;
}
