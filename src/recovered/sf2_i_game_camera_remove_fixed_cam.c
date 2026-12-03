#include "sf/recovered.h"

int iGameCameraRemoveFixedCam(uint8_t *camera, uint32_t mode, const uint8_t *frame, SfAddress wanted)
{
    uint8_t *entry = iGameCameraFindFixedCamListEntry(camera, mode, frame, wanted);
    if (entry) {
        EGSListRemove((SfAddress *)(camera + 0x14a0), (SfListNode *)entry);
        **(int **)entry = -1;
        return 1;
    }
    return 0;
}
