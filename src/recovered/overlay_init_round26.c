#include "sf/recovered.h"

void InitFunction_07D24(uint8_t *object)
{
    extern SfAddress initTable_8011EEF8;
    int32_t index = *(int16_t *)(object + 2);
    uint8_t *entry;
    int32_t value;
    object[0] |= 0x21;
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_8011EEF8);
    value = *(int16_t *)(entry + 0x4A);
    if (value != 0) {
        object[1] = (object[1] & 0x80) | (value & 0x7F);
    } else {
        *(int16_t *)(entry + 0x4A) = 0x14;
        object[1] = (object[1] & 0x80) | 0x14;
    }
}
