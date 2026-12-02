#include "sf/recovered.h"

void FIREObjInit(uint8_t *object)
{
    extern void InitCallee_8015BB50(int16_t id, int32_t zero);
    extern void InitCallee_801631C0(uint8_t *object, int32_t mode);
    extern void InitCallee_800F67FC(SfAddress first, SfAddress second);
    extern SfAddress InitGlobal_8011EEF8;
    extern SfAddress InitGlobal_8011EEFC;
    uint8_t *inner;
    int32_t next;
    SfAddress partner;
    uint8_t second_flags;
    uint8_t first_flags;
    int32_t id;
    object[0x26] = 5;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
    inner[0x0B] |= 0x10;
    inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
    inner[0x0B] |= 0x80;
    inner = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 8);
    inner[8] |= 8;
    second_flags = *(volatile uint8_t *)(object + 1);
    first_flags = *(volatile uint8_t *)object;
    id = *(int16_t *)(object + 2);
    *(SfAddress *)(object + 4) = 0;
    second_flags &= 0x80;
    first_flags &= 0xBF;
    object[0] = first_flags;
    object[1] = second_flags;
    next = *(int32_t *)(uintptr_t)(InitGlobal_8011EEF8 + id * 76 + 0x30);
    if (next != -1)
        partner = *(SfAddress *)(uintptr_t)(InitGlobal_8011EEFC + next * 4);
    else
        partner = 0;
    if (partner && *(uint8_t *)(uintptr_t)(partner + 0x26) == 7) {
        *(int16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) = -1;
        object[0x27] |= 2;
    } else {
        object[0x27] &= 0xFD;
    }
    InitCallee_801631C0(object, 1);
    {
        SfAddress outer = *(SfAddress *)(object + 8);
        SfAddress child = *(SfAddress *)(uintptr_t)(outer + 0x0C);
        InitCallee_800F67FC(child, child);
    }
}
