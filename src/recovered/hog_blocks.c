#include "sf/recovered.h"

int32_t EGSHogGetBlock(const SfHog *hog, int32_t index, SfAddress *block)
{
    const SfHogHeader *header;
    const uint32_t *offsets;
    SfAddress address;
    if (hog == 0)
        return 1;
    address = hog->header;
    header = (const SfHogHeader *)(uintptr_t)address;
    if (header == 0 || block == 0)
        return 1;
    if (index < 0 || index >= (int32_t)header->block_count)
        return 14;
    offsets = (const uint32_t *)(uintptr_t)(address + header->offsets_offset);
    *block = address + header->data_offset + offsets[index];
    return 0;
}

int32_t EGSHogGetBlockSize(const SfHog *hog, int32_t index, uint32_t *size)
{
    const SfHogHeader *header;
    const uint32_t *offsets;
    register SfAddress entry __asm__("$3");
    SfAddress address;
    uint32_t current;
    uint32_t next;
    if (hog == 0)
        return 1;
    address = hog->header;
    header = (const SfHogHeader *)(uintptr_t)address;
    if (header == 0)
        return 1;
    if (index < 0 || index >= (int32_t)header->block_count)
        return 14;
    entry = (uint32_t)index * 4u;
    __asm__("" : "=r"(entry) : "0"(entry));
    entry += address + header->offsets_offset;
    __asm__("" : "=r"(entry) : "0"(entry));
    offsets = (const uint32_t *)(uintptr_t)entry;
    current = offsets[0];
    next = offsets[1];
    /* The original does not check the output pointer. */
    *size = next - current;
    return 0;
}
