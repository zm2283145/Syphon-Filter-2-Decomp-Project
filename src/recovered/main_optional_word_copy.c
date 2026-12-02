#include "sf/recovered.h"

int32_t MainFunction_80017E8C(const uint32_t *source, uint32_t *output)
{
    if (source == 0)
        return 1;
    *output = source[3];
    return 0;
}
