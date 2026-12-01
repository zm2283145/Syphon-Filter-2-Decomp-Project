#include "sf/recovered.h"

int32_t EGSHogGetIdByName(SfHog *hog, const char *name)
{
    SfHogHeader *header;
    const uint8_t *names;
    uint32_t offset;
    int32_t index;
    register int32_t result __asm__("$2");
    for (index = 0, offset = 0;
         index < (int32_t)((SfHogHeader *)(uintptr_t)hog->header)->block_count;
         ++index) {
        if (!strcmp(name, (const char *)(uintptr_t)(
                hog->header +
                ((SfHogHeader *)(uintptr_t)hog->header)->names_offset) + offset))
            break;
        names = (const uint8_t *)(uintptr_t)(
            hog->header + ((SfHogHeader *)(uintptr_t)hog->header)->names_offset);
        while (names[offset++]) {
        }
    }
    header = (SfHogHeader *)(uintptr_t)hog->header;
    result = index < (int32_t)header->block_count ? index : -1;
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}
