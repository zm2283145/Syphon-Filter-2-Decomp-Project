#include "sf/recovered.h"

void UseObjectTeleportCameraSetup(uint8_t *object)
{
    extern int32_t InitCallee_800459E4(int16_t id, int32_t mode);
    extern SfAddress initTable_8011EEF8;
    int16_t candidate = InitCallee_800459E4(*(int16_t *)(object + 2), 0x1E);
    int16_t next;
    int32_t index;
    uint8_t *entry;
    if (*(int16_t *)(object + 2) == candidate || object[0x26] == 2) {
        return;
    }
    next = InitCallee_800459E4(candidate, 0x5B);
    if (next == candidate) {
        return;
    }
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_8011EEF8);
    *(int16_t *)(entry + 0x48) = next;
}
