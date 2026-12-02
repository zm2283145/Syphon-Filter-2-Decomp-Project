#include "sf/recovered.h"

void InitMasters(void)
{
    extern int16_t initObjectCount_8011ED0C;
    extern int16_t initObjectIndex_8011ED0E;
    extern SfAddress initObjectArray_8011F4B8;
    extern SfAddress initObjectArray2_8011F4D4;
    int16_t index;
    initObjectArray_8011F4B8 = EGSMemMalloc(initObjectCount_8011ED0C * 4);
    initObjectArray2_8011F4D4 = EGSMemMalloc(initObjectCount_8011ED0C * 4);
    initObjectIndex_8011ED0E = 0;
    for (index = 0; index < initObjectCount_8011ED0C; index++) {
        ((uint32_t *)(uintptr_t)initObjectArray_8011F4B8)[index] = 0;
    }
}
