#include "sf/recovered.h"

/* GetSortOrder: SYPHON.MAP name (port of SF3's match). Returns 0 during the first ticks of a level, otherwise the LOS
 * sort order as a short. */
int GetSortOrder(void)
{
    extern uint32_t gExeTick_a[] __asm__("gExeTick");
    extern int LOSGetSortOrder(void);

    if (gExeTick_a[0] < 5)
        return 0;
    return (int16_t)LOSGetSortOrder();
}