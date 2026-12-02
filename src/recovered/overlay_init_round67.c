#include "sf/recovered.h"

void InitFunction_0C6B4(uint8_t *object)
{
    extern int32_t initAllocLength_8011F24C;
    extern int32_t initAllocBytes_8011F250;
    int32_t bytes = initAllocLength_8011F24C;
    if (bytes) {
        SfAddress first;
        SfAddress second;
        initAllocBytes_8011F250 = ((bytes + 31) / 32) * 4;
        first = EGSMemMalloc(initAllocBytes_8011F250);
        *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x540) = first;
        EGSMiscMemset((uint32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x540), 0, initAllocBytes_8011F250);
        second = EGSMemMalloc(initAllocBytes_8011F250);
        *(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x544) = second;
        EGSMiscMemset((uint32_t *)(uintptr_t)*(SfAddress *)(uintptr_t)(*(SfAddress *)(object + 0x20) + 0x544), 0, initAllocBytes_8011F250);
    }
}
