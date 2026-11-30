#include "sf/recovered.h"

uint32_t EGSHogGetBlockCount(const SfHog *hog)
{
    const SfHogHeader *header;
    if (hog == 0)
        return 1;
#ifdef SF_PS1_MATCHING
    header = (const SfHogHeader *)(uintptr_t)hog->header;
#else
    header = (const SfHogHeader *)sf_address_to_pointer(hog->header);
#endif
    if (header == 0)
        return 1;
    return header->block_count;
}
