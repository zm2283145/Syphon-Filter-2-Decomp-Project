#include "sf/recovered.h"

void InitFunction_0F6EC(void)
{
    extern int32_t InitGlobal_8011F9D0;
    extern volatile uint8_t InitArray_8013BB10;
    extern uint8_t InitArray_8013BB40;
    int32_t outer;
    int32_t offset;
    int32_t inner;
    InitGlobal_8011F9D0 = 0;
    outer = 0;
    offset = 0;
    do {
        int32_t cell;
        inner = 0;
        cell = offset;
        do {
            *(volatile int32_t *)(&InitArray_8013BB10 + cell) = 0;
            *(int32_t *)(&InitArray_8013BB40 + offset) = 0;
            cell += 0x30;
        } while (++inner <= 0);
        outer++;
        offset += 0x3C;
    } while (outer < 6);
}
