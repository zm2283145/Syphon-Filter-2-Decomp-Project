#include "sf/recovered.h"

int iGameCameraAddFixedCam(uint8_t *camera, int id, int *data, int *entry)
{
    struct fixed { int w[8]; };
    struct slot { int id; struct fixed data; };
    struct slot *e = 0;
    int i;
    if (!data)
        return 0;
    if (entry)
        e = (struct slot *)entry;
    else {
        for (i = 0; i < 4; i++) {
            struct slot *p = (struct slot *)(camera + 5284 + i * 36);
            if (p->id == -1) {
                e = p;
                break;
            }
        }
    }
    if (!e)
        return 0;
    if (iGameCameraFindFixedCamListEntry(camera, id, (uint8_t *)data, (SfAddress)entry))
        return 0;
    e->id = id;
    e->data = *(struct fixed *)data;
    *(SfAddress *)(camera + 5280) = EGSListAdd((SfAddress *)(camera + 5280), (uint32_t)e);
    return 1;
}
