#include "sf/recovered.h"

int CameraActivate(uint8_t *camera, unsigned char enabled)
{
    extern uint8_t *gCameraList[2];
    unsigned char result = 1;
    int slot;
    int k;
    if (enabled == 1)
        CameraActivate(camera, 0);
    if (camera == 0)
        result = 0;
    else {
        for (slot = 0; slot < 2; ++slot) {
            if (enabled == 1) {
                if (gCameraList[slot] == 0) {
                    gCameraList[slot] = camera;
                    break;
                }
            } else if (gCameraList[slot] == camera) {
                gCameraList[slot] = 0;
                for (k = slot + 1; k < 2; k++)
                    gCameraList[k - 1] = gCameraList[k];
                gCameraList[1] = 0;
                break;
            }
        }
        if (slot >= 2)
            result = 0;
    }
    return result;
}
