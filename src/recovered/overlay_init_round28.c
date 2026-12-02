#include "sf/recovered.h"

void InitFunction_0832C(void *unused, uint8_t *object, uint32_t value)
{
    extern void InitCallee_80017624(uint8_t *object);
    extern void InitCallee_8001768C(uint8_t *object, int32_t a, int32_t b, int32_t c);
    InitCallee_80017624(object);
    InitCallee_8001768C(object, 100, 14, 4);
    *(uint32_t *)(object + 0x1C) = value;
}
