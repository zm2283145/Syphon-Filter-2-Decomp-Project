#include "sf/recovered.h"

/* MOVIE.OVL +0x15E0. The prototype symbol name has not been established. */
void MovieFunction_15E0(uint32_t *addr, uint32_t size)
{
    extern volatile uint32_t *D_80146878;
    extern volatile uint32_t *D_80146840;
    extern volatile uint32_t *D_80146844;
    extern volatile uint32_t *D_80146848;
    extern volatile uint32_t *D_80146870;
    extern void MovieCallee_8014384C(void);

    MovieCallee_8014384C();
    *D_80146878 |= 0x88;
    *D_80146840 = (uint32_t)(addr + 1);
    *D_80146844 = ((size >> 5) << 16) | 0x20;
    *D_80146870 = *addr;
    *D_80146848 = 0x1000201;
}
