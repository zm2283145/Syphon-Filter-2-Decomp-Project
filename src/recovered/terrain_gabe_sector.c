#include "sf/recovered.h"

/* GabeSector: SYPHON.MAP name by position (between TerrainStreamCallback and FindSectorInNewMap); posts the
 * sector-exit message (0x14xxxx) for the camera gobj's old sector and the sector-enter message (0x13xxxx) for the new one. */

void GabeSector(int32_t sector)
{
    extern struct { uint8_t pad_00[0xE0]; uint8_t **camera_e0; } gPlayerInfo;
#define GABE_CAMERA_SECTOR (*(int16_t *)(*gPlayerInfo.camera_e0 + 0x1A0))

    if (GABE_CAMERA_SECTOR >= 0) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (GABE_CAMERA_SECTOR & 0xFFFF) | 0x140000, 0, 0, 0);
    }
    GABE_CAMERA_SECTOR = sector;
    if (GABE_CAMERA_SECTOR >= 0) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (GABE_CAMERA_SECTOR & 0xFFFF) | 0x130000, 0, 0, 0);
    }
#undef GABE_CAMERA_SECTOR
}