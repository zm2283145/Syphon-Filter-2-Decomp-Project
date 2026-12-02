#include "sf/recovered.h"

/* The observed movie field is a halfword at offset 6. */
int32_t EGSDisplayAddMovie(uint8_t *movie)
{
    uint16_t flags = *(uint16_t *)(movie + 6);
    if (flags & 2)
        return 29;
    *(uint16_t *)(movie + 6) = flags | 2;
    return 0;
}
