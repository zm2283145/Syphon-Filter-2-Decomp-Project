#include "sf/recovered.h"

/* EGSLensFlareRemoveLightSourceFromCamera: SYPHON.MAP name; ported from SF3 main-b (the camera parameter is reused for the flare list). gcc-2.7.2-psx. */

void EGSLensFlareRemoveLightSourceFromCamera(uint8_t *camera, int32_t light)
{

    int32_t *found;
    int32_t *p;
    int32_t i;
    SfAddress *list;
    camera = *(uint8_t **)(camera + 0x1d4);
    if (camera) {
        found = 0;
        if (light) {
            list = (SfAddress *)camera;
            for (i = 0, p = (int32_t *)((uint8_t *)list + 0x934); i < 30; i++, p += 3) {
                if (*p == light) {
                    found = p;
                    break;
                }
            }
            if (found) {
                uint8_t *node = EGSListFind((uint8_t *)list, 0, (uint32_t)found);
                *found = 0;
                EGSListRemove(list, (SfListNode *)node);
            }
        }
    }
}
