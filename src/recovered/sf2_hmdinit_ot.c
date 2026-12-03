#include "sf/recovered.h"

/* HMDInitOT: SYPHON.MAP name. Allocates and clears the 24 HMD ordering tables (hmdOtbl, 20-byte GsOT headers):
 * 1024-byte tables, except 8-byte ones for every table with index bit 1 set unless the mode byte at gCameraArray+1426 (no MAP symbol of its own) is 11.
 * Returns the number of bytes allocated. Ported from the SF3 match. */
int HMDInitOT(void)
{
    typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT_l;
    extern GsOT_l hmdOtbl[];
    extern void GsClearOt_l(unsigned short offset, unsigned short point, GsOT_l *ot) __asm__("GsClearOt");
    int total = 0;
    int i = 0;
    int length = 8;
    int off = 0;
    int size;
    int full = gCameraArray[1426] == 11;

loop:
    if (full || !(i & 2))
        size = 1024;
    else
        size = 8;
    *(uint32_t *)((uint8_t *)hmdOtbl + off) = length;
    *(uint32_t **)((uint8_t *)hmdOtbl + off + 4) = (uint32_t *)EGSMemMalloc(size);
    GsClearOt_l(0, 0, (GsOT_l *)((uint8_t *)hmdOtbl + off));
    total += size;
    i++;
    off += 20;
    if (i < 24)
        goto loop;
    return total;
}