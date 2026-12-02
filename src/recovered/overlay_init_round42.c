#include "sf/recovered.h"

void TargetInit(void)
{
    extern uint8_t initArray_8012C94C[];
    extern SfAddress initOwner_8011F6E0;
    extern uint32_t initMarker_8011F614;
    extern uint16_t initResult_8011408E;
    int16_t sentinel = -1;
    int32_t offset = 0x38;
    uint16_t value;
    for (; offset >= 0; offset -= 8)
        *(int16_t *)(initArray_8012C94C + offset) = sentinel;
    value = *(uint16_t *)(uintptr_t)(initOwner_8011F6E0 + 0x4C);
    initMarker_8011F614 = 0;
    initResult_8011408E = value;
}
