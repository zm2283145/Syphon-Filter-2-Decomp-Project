#include "sf/recovered.h"

int32_t iCameraShiftTargetVector(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    scratch->packet_08.word[0] += ((SfOffset4 *)channel->unknown_3c)->word[0];
    scratch->packet_08.word[1] += ((SfOffset4 *)channel->unknown_3c)->word[1];
    scratch->packet_08.word[2] += ((SfOffset4 *)channel->unknown_3c)->word[2];
    return (uint8_t)iCameraSetTargetVector(channel, scratch);
}
