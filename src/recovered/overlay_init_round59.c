#include "sf/recovered.h"

void iCalcOffsetOfFireFromObject(uint8_t *object, uint8_t *other)
{
    extern SfAddress initTable_8011EEF8;
    uint32_t position[3];
    int32_t index;
    uint8_t *entry;
    EGSFrameGetPosition((SfFrame *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 8) + 0xC),
                        (SfFrame *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(other + 8) + 0xC),
                        position);
    index = *(int16_t *)(object + 2);
    entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_8011EEF8);
    *(uint16_t *)(entry + 0x4A) = position[0];
    *(uint32_t *)(object + 4) = (*(uint32_t *)(object + 4) & 0xFFFF0000u) | (position[1] & 0xFFFFu);
    *(uint32_t *)(object + 4) = (*(uint32_t *)(object + 4) & 0xFFFFu) | ((position[2] << 16) & 0xFFFF0000u);
}
