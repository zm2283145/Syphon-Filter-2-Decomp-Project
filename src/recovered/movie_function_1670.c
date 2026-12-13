#include "sf/recovered.h"

/* MOVIE.OVL +0x1670. The prototype symbol name has not been established. */
void MovieFunction_1670(int32_t arg0, uint32_t arg1)
{
    extern int32_t *D_8014684C;
    extern int32_t *D_80146850;
    extern int32_t *D_80146854;
    extern int32_t *D_80146878;
    extern void MovieCallee_801438E0(void);

    MovieCallee_801438E0();
    *D_80146878 |= 0x88;
    *D_80146854 = 0;
    *D_8014684C = arg0;
    *D_80146850 = ((arg1 >> 5) << 0x10) | 0x20;
    *D_80146854 = 0x01000200;
}
