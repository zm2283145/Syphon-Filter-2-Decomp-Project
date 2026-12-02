#include "sf/recovered.h"

void ShadowCreateAndLoadTexture(void)
{
    extern void ShadowCreateTexture(void);
    extern void ShadowLoadTexture(void);
    ShadowCreateTexture();
    ShadowLoadTexture();
}

void InitFunction_02EDC(void *object)
{
    extern uint8_t initData_8011F6B4;
    extern uint8_t initData_8011F6AC;
    extern void InitCallee_80159530(void *object, void *data);
    InitCallee_80159530(object, &initData_8011F6B4);
    InitCallee_80159530(object, &initData_8011F6AC);
}
