#include "sf/recovered.h"

void ObjectSoundBlockInit(uint32_t *block)
{
    int32_t i;
    uint32_t fill;
    block[1] = 0;
    fill = (uint32_t)-1;
    for (i = 11; i >= 0; --i)
        block[2 + i] = fill;
}
