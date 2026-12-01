#include "sf/recovered.h"

int32_t fileSetCdLocation(SfFileSlot *file)
{
    int32_t attempt = 0;
    int32_t status = 0;
    while (!status && attempt++ < 10) {
        status = CdControl(2, (const SfCdLocation *)((const uint8_t *)file + 12), 0);
        if (status == 1)
            status = CdControl(21, 0, 0);
    }
    if (!status) {
        fileCallErrorCallback(37);
        return 37;
    }
    return 0;
}
