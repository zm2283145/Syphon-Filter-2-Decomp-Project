#include "sf/recovered.h"

int32_t iCameraSetTargetScalar(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    extern int32_t cameraCopyTargetToDefaultValue();
    int32_t input;
    int32_t value;
    int32_t result = 1;
    input = (int32_t)scratch->packet_08.word[0];
    if (input < (int32_t)channel->value_9c.word[0])
        value = (int32_t)channel->value_9c.word[0];
    else {
        if ((int32_t)channel->value_ac.word[0] >= input)
            value = input;
        else
            value = (int32_t)channel->value_ac.word[0];
    }
    ((SfOffset4 *)channel->unknown_3c)->word[0] = (uint32_t)value;
    channel->value_8c.word[0] = 1;
    if (scratch->enabled_2c == 1)
        result = cameraCopyTargetToDefaultValue(channel, 0);
    return (uint8_t)result;
}
