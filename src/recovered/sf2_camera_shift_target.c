#include "sf/recovered.h"

int32_t CameraShiftTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    switch (channel->word_04) {
    case 0:
        iCameraShiftTargetScalar(channel, scratch);
        break;
    case 1:
        iCameraShiftTargetVector(channel, scratch);
        break;
    case 2:
        iCameraShiftTargetAngle(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
