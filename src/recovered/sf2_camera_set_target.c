#include "sf/recovered.h"

int32_t CameraSetTarget(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    switch (channel->word_04) {
    case 0:
        iCameraSetTargetScalar(channel, scratch);
        break;
    case 1:
        iCameraSetTargetVector(channel, scratch);
        break;
    case 2:
        iCameraSetTargetAngle(channel, scratch);
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
