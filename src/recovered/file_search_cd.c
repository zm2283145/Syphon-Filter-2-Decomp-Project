#include "sf/recovered.h"

SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name)
{
    char buffer[40];
    char *separator;
    const uint8_t *item;
    int32_t index;
    uint32_t offset;
    uint32_t sectors;
    if (gFogHeader) {
        separator = strrchr(name, '\\');
        /* The original leaves the buffer unchanged without a separator. */
        if (separator)
            strcpy(buffer, separator + 1);
        separator = strchr(buffer, ';');
        if (separator)
            *separator = 0;
        for (index = 0, offset = 16; index < 20; ++index, offset += 28) {
            item = (const uint8_t *)(uintptr_t)gFogHeader + offset;
            if (!strcmp((const char *)item, buffer)) {
                CdIntToPos((int32_t)(
                    ((const uint32_t *)(uintptr_t)gFogHeader)[2] +
                    *(const uint32_t *)(item + 20)), entry->location.byte);
                sectors = *(const uint32_t *)(item + 24);
                if (!sectors)
                    return 0;
                entry->size = sectors << 11;
                return entry;
            }
        }
    }
    return CdSearchFile(entry, name);
}
