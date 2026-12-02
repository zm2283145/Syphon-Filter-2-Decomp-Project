#include "sf/recovered.h"

void InitFunction_0B4C8(uint8_t *object, uint32_t value_a, uint32_t value_b)
{
    uint32_t flags = *(uint32_t *)(object + 0x30);
    *(uint32_t *)(object + 0x14) = value_a;
    *(uint32_t *)(object + 0x18) = value_b;
    *(uint32_t *)(object + 0x1C) = 0;
    *(uint32_t *)(object + 0x20) = 0;
    *(uint32_t *)(object + 0x24) = 0;
    *(uint16_t *)(object + 0x2C) = 0;
    *(uint16_t *)(object + 0x2E) = 0;
    flags |= 1;
    flags &= ~2U;
    flags &= ~4U;
    flags &= ~8U;
    flags &= ~16U;
    flags &= ~32U;
    *(uint32_t *)(object + 0x30) = flags;
    object[0x31] = 0;
}
