#include "sf/recovered.h"

/* MOVIE.OVL +0x183C: report an MDEC status, clear two DMA registers,
 * read the second register back, and restart the MDEC control register. */
int32_t MovieFunction_183C(int32_t arg0)
{
    extern uint8_t D_801421BC[];
    extern int32_t *D_80146848;
    extern volatile int32_t *D_80146854;
    extern volatile int32_t *movieMdec1Reg;

    printf((int32_t)D_801421BC, arg0);
    *movieMdec1Reg = 0x80000000;
    *D_80146848 = 0;
    *D_80146854 = 0;
    (void)*D_80146854;
    *movieMdec1Reg = 0x60000000;
    return 0;
}
