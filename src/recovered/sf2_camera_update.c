#include "sf/recovered.h"

void CameraUpdate(void)
{
    extern int gCameraList[2];
    extern void cameraUpdate(int);
    int i;
    for (i = 0; i < 2; i++) {
        if (gCameraList[i])
            cameraUpdate(gCameraList[i]);
    }
}
