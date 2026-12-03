#include "sf/recovered.h"

void ObjectForceAnimDisplayState(uint8_t *obj, int show)
{
    extern void EGSDisplayAddAnim(uint8_t *, uint8_t *);
    extern void EGSDisplayDeleteAnim(uint8_t *, uint8_t *);
    if (obj[39] & 2)
        return;
    if (show) {
        EGSDisplayAddAnim(gCameraArray, *(uint8_t **)(obj + 8));
        (*(uint8_t **)(obj + 8))[8] &= ~8;
        SysPostMessage(5, 5, *(short *)(obj + 2), *(short *)(obj + 2), 0, 0, 0, 0);
    } else {
        SysPostMessage(4, 5, *(short *)(obj + 2), *(short *)(obj + 2), 0, 0, 0, 0);
        (*(uint8_t **)(obj + 8))[8] |= 8;
        EGSDisplayDeleteAnim(gCameraArray, *(uint8_t **)(obj + 8));
    }
}
