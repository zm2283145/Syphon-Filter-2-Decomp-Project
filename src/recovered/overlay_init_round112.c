#include "sf/recovered.h"

void iLoadCommonDatFileInit(void)
{
    extern uint32_t InitArray_8013867C;
    extern uint32_t InitArray_801385D0;
    extern uint32_t InitArray_80138304;
    extern int8_t InitBytes_8012B0BC[];
    uint32_t *words;
    int32_t j;
    int32_t i;
    uint32_t *row;
    int32_t zero = 0;
    i = 42;
    words = &InitArray_8013867C;
    do { *words = zero; i--; words--; } while (i >= 0);
    i = 31;
    words = &InitArray_801385D0;
    do { *words = zero; i--; words--; } while (i >= 0);
    i = 0;
    do {
        row = &InitArray_80138304 + i * 4;
        j = 3;
        words = row + 3;
        do { *words = zero; j--; words--; } while (j >= 0);
        i++;
    } while (i < 36);
    for (i = 0; i < 43; i++) {
        InitBytes_8012B0BC[i] = -1;
        InitBytes_8012B0BC[i + 43] = -1;
    }
}
