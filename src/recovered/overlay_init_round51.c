#include "sf/recovered.h"

void iObjMultiStateInit(uint8_t *object)
{
    extern SfAddress initTable_8011EEF8;
    extern void InitCallee_800467D8(uint8_t *object, int32_t mode);
    int32_t index = *(int16_t *)(object + 2);
    uint8_t *entry = (uint8_t *)(uintptr_t)(index * 76 + initTable_8011EEF8);
    if (*(int32_t *)(entry + 0x30) != -1) {
        InitCallee_800467D8(object, 0);
    } else {
        SfAddress linked = *(SfAddress *)(object + 0x18);
        *(int16_t *)(uintptr_t)(linked + 8) = -1;
        object[0x27] |= 2;
    }
}
