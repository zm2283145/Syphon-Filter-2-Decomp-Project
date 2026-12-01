#include "sf/recovered.h"

int32_t EGSHogGetBlockInfoFromHeader(SfHogSectorHeaderView *header,
                                    const char *name, uint32_t *offset,
                                    uint32_t *size)
{
    const uint8_t *current = (const uint8_t *)header + header->prefix.names_offset;
    uint32_t *offsets = (uint32_t *)(
        (const uint8_t *)header + header->prefix.offsets_offset);
    uint32_t index;
    for (index = 0; index < header->prefix.block_count; ++index) {
        if (!strcmp(name, (const char *)current))
            break;
        while (*current++) {
        }
    }
    if (index >= header->prefix.block_count)
        return 0;
    /* Outputs can alias the header or offset table. */
    *offset = header->prefix.data_offset + offsets[index];
    if (index == header->prefix.block_count - 1)
        *size = header->tail_size_word - offsets[index] - 2048;
    else
        *size = offsets[index + 1] - offsets[index];
    return 1;
}
