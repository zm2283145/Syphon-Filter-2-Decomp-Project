#include "sf/recovered.h"

int32_t EGSDisplayGetAnimSector(const uint8_t *display, const uint8_t *hmd)
{
    const uint8_t *sector = (const uint8_t *)(uintptr_t)
        EGSDisplayGetHMDSector(display, hmd);

    if (sector != 0 && *(const uint32_t *)sector != 0) {
        const uint8_t *region = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(sector + 16);
        const uint8_t *type = (const uint8_t *)(uintptr_t)
            *(const SfAddress *)(region + 32);

        return *(const int16_t *)(type + 2);
    }
    return -1;
}
