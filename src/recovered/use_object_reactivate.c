#include "sf/recovered.h"

void iUseObjectReactivateMessage(uint8_t *gobj, uint32_t target, int32_t index)
{
    uint32_t bits = *(uint32_t *)(*(uint8_t **)(gobj + 0x20) + 0x540);
    uint32_t tag = bits & 3;
    int32_t word;
    uint32_t mask;
    if (tag) {
        index += tag * 8;
        bits &= ~3u;
    }
    word = index >> 5;
    mask = 1u << (index & 0x1f);
    if (((uint32_t *)bits)[word] & mask) {
        int16_t id = *(int16_t *)(gobj + 2);
        SysPostMessage(0x10, 3, id, target, id, 0, 0, 0);
    }
}
