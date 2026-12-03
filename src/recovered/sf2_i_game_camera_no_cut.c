#include "sf/recovered.h"

void iGameCameraNoCut(int camera)
{
    extern void iGameCameraUpdateTargetOffsetAngle(int);
    extern void iGameCameraUpdateTargetCircleAngle(int);
    extern void iGameCameraUpdateTargetOffset(int);
    extern void iGameCameraCalculateWorldRelativeOffset(int);
    extern void iGameCameraUpdateTargetBasePosition(int);
    extern void iGameCameraUpdateTargetLookAtPoint(int);
    iGameCameraUpdateTargetOffsetAngle(camera);
    iGameCameraUpdateTargetCircleAngle(camera);
    iGameCameraUpdateTargetOffset(camera);
    iGameCameraCalculateWorldRelativeOffset(camera);
    iGameCameraUpdateTargetBasePosition(camera);
    iGameCameraUpdateTargetLookAtPoint(camera);
}
