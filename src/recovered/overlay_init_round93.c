#include "sf/recovered.h"

void BEAMObjInit(uint8_t *object)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t option);
    extern SfAddress InitGlobal_8011EEF8;
    SfAddress outer;
    SfAddress inner;
    int16_t id;
    object[0x26] = 0;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    outer = *(SfAddress *)(object + 8);
    inner = *(SfAddress *)(uintptr_t)(outer + 0x10);
    *(uint32_t *)(uintptr_t)(inner + 0x28) |= 0x100000;
    object[0] &= 0xBD;
    id = *(int16_t *)(object + 2);
    *(int16_t *)(uintptr_t)(InitGlobal_8011EEF8 + id * 76 + 0x48) = -1;
    *(SfAddress *)(object + 4) = 0;
}
