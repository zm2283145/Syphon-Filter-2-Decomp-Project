#include "sf/recovered.h"

void InitFunction_0A9B0(uint8_t use_alternate)
{
    extern uint8_t initBuffer_801132C8;
    extern uint8_t initBuffer_80113560;
    extern uint8_t initBuffer_8012A1D4;
    extern void InitCallee_8002D410(void *dest, void *src, int32_t count);
    if (use_alternate) {
        InitCallee_8002D410(&initBuffer_801132C8, &initBuffer_8012A1D4, 0);
    } else {
        InitCallee_8002D410(&initBuffer_80113560, &initBuffer_8012A1D4, 0xA5);
    }
}
