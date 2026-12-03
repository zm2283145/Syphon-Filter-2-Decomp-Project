#include "sf/recovered.h"
uint8_t *snd_SRAMSearch(uint8_t *node, uint32_t size)
{
    if (node == 0)
        return 0;
    if (*(uint32_t *)(node + 4) < size)
        return snd_SRAMSearch((uint8_t *)(uintptr_t)*(SfAddress *)(node + 0x14), size);
    return node;
}
