#include "sf/recovered.h"

void iCameraUpdateFrameInfo(int *camera)
{
    extern void iCameraTransformPointByUprightFrame(int *, int, int *);
    extern void updateBasicMoveInfo(int *, int *, int);
    int point[4];
    if (camera[0]) {
        iCameraTransformPointByUprightFrame(camera + 29, camera[0], point);
        updateBasicMoveInfo(camera + 1, point, 1);
        EGSFrameGetOrientation((SfFrame *)camera[0], 0, (SfVector3Words12 *)(camera + 25));
    }
}
