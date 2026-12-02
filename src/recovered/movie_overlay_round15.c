#include "sf/recovered.h"

void DecDCTin(uint32_t *header, uint32_t mode)
{
    extern void movieDecodeInput(uint32_t *header, uint16_t buffer_size);

    if (mode & 1)
        *header &= ~0x08000000u;
    else
        *header |= 0x08000000u;

    if (mode & 2)
        *header |= 0x02000000u;
    else
        *header &= ~0x02000000u;

    movieDecodeInput(header, *(uint16_t *)header);
}
