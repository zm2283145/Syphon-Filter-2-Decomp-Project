#include "sf/recovered.h"

int32_t EGSHogGetBlockName(SfHog *hog, int32_t index, SfAddress *name)
{
    uint32_t offset;
    int32_t current;
    if (hog == 0 || hog->header == 0 || name == 0)
        return 1;
    if (index < 0 || index >= (int32_t)(
            (SfHogHeader *)(uintptr_t)hog->header)->block_count)
        return 14;
    for (current = 0, offset = 0; current < index; ++current) {
        while (((const uint8_t *)(uintptr_t)(
                hog->header +
                ((SfHogHeader *)(uintptr_t)hog->header)->names_offset))[offset++]) {
        }
    }
    *name = hog->header +
        ((SfHogHeader *)(uintptr_t)hog->header)->names_offset + offset;
    return 0;
}
