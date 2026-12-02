#include "sf/recovered.h"

void InitFunction_030A8(void)
{
    extern SfAddress initObject_8011F6E0;
    extern int16_t initResult_8011F6DC;
    extern void InitCallee_800177F4(int16_t a, int16_t b);
    extern int32_t InitFunction_0304C(void);
    extern void InitCallee_80017804(int16_t a);
    SfAddress object = initObject_8011F6E0;
    int32_t result;
    InitCallee_800177F4(*(int16_t *)(uintptr_t)(object + 0x4E),
                          *(int16_t *)(uintptr_t)(object + 0x50));
    result = InitFunction_0304C();
    initResult_8011F6DC = result;
    InitCallee_80017804((int16_t)result);
}
