#include "sf/recovered.h"

void iFinishVehicleInit(uint8_t *object)
{
    extern uint8_t *InitCallee_80045B98(int16_t id, int32_t mode);
    extern void InitCallee_80161E28(uint8_t *other);
    extern SfAddress initTable_8011EEF8;
    uint8_t *other;
    int16_t otherId;
    int32_t index;
    uint8_t *entry;
    if (*(int16_t *)(uintptr_t)(*(SfAddress *)(object + 0x18) + 8) == 0x7FFF) {
        return;
    }
    other = InitCallee_80045B98(*(int16_t *)(object + 2), 5);
    otherId = *(int16_t *)(other + 2);
    if (otherId == *(int16_t *)(object + 2)) {
        return;
    }
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_8011EEF8);
    *(int16_t *)(entry + 0x48) = otherId;
    InitCallee_80161E28(other);
}
