#include "sf/recovered.h"

void iFinishVehicleSubPartInit(uint8_t *object)
{
    extern SfAddress initTable_8011EEF8;
    extern SfAddress initObjects_8011EEFC;
    extern void InitCallee_8002CED4(uint8_t *frame, SfAddress other);
    int32_t id = *(int16_t *)(object + 2);
    uint8_t *entry = (uint8_t *)(uintptr_t)(id * 76 + initTable_8011EEF8);
    int32_t parentIndex = *(int32_t *)(entry + 0x30);
    uint8_t kind = entry[0x2A];
    uint8_t *parent;
    if (parentIndex == -1) {
        return;
    }
    parent = (uint8_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(initObjects_8011EEFC + parentIndex * 4);
    if (parent[0x26] != 7) {
        return;
    }
    InitCallee_8002CED4((uint8_t *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC),
                        *(SfAddress *)(uintptr_t)(*(SfAddress *)(parent + 8) + 0xC));
    if (kind == 0x24) {
        SfAddress frame = *(SfAddress *)(object + 8);
        SfAddress linked = *(SfAddress *)(uintptr_t)(frame + 0x10);
        *(uint32_t *)(uintptr_t)(linked + 0x28) |= 0x100000;
    }
}
