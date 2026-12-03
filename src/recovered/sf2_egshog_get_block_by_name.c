#include "sf/recovered.h"

uint32_t EGSHogGetBlockByName(uint32_t *handle, const char *name, uint32_t *output)
{
    struct header { uint32_t opaque00; int32_t count; uint32_t entries, names, payload; };
    extern int32_t strcmp();
    uint8_t observed_frame_area_10[8];
    uint32_t offset, names;
    int32_t index;
    uint8_t byte;
    if (handle == 0 || handle[0] == 0 || name == 0)
        return 1;
    offset = 0;
    if (output == 0)
        return 1;
    index = 0;
    if (((struct header *)handle[0])->count <= 0)
        return 5;
    do {
        if (strcmp(name, (const char *)(handle[0] + ((struct header *)handle[0])->names + offset)) == 0)
            break;
        names = handle[0] + ((struct header *)handle[0])->names;
        if (((uint8_t *)(names + offset++))[0] != 0) {
            uint32_t cursor = offset + names;
            do {
                byte = ((uint8_t *)(cursor++))[0];
                ++offset;
            } while (byte != 0);
        }
        ++index;
    } while (index < ((struct header *)handle[0])->count);
    if (index >= ((struct header *)handle[0])->count)
        return 5;
    *output = handle[0] + ((struct header *)handle[0])->payload
        + ((uint32_t *)(handle[0] + ((struct header *)handle[0])->entries))[index];
    return 0;
}
