#include "sf/recovered.h"

int32_t iCameraSetTargetVector(SfCameraMoveChannel *channel,
                               SfCameraMoveScratch *scratch)
{
    extern int32_t cameraCopyTargetToDefaultValue();
    uint32_t matrix[8];
    int32_t input, value;
    uint8_t result = 1;
    if (((SfAddress *)channel->unknown_13c)[1] != 0) {
        EGSFrameGetMatrix((const SfFrame *)(uintptr_t)*(SfAddress *)(uintptr_t)((SfAddress *)channel->unknown_13c)[1], 0, (SfMatrixTranslation32View *)matrix);
        ((int (*)(void *, void *, void *))EGSGeometry_ReverseTransformVector)(&scratch->packet_08, matrix, &scratch->packet_08);
    }
    if (scratch->components_1c.word[0] == 1) {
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
    }
    if (scratch->components_1c.word[1] == 1) {
        input = (int32_t)scratch->packet_08.word[1];
        if (input < (int32_t)channel->value_9c.word[1])
            value = (int32_t)channel->value_9c.word[1];
        else {
            if ((int32_t)channel->value_ac.word[1] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[1];
        }
        ((SfOffset4 *)channel->unknown_3c)->word[1] = (uint32_t)value;
        channel->value_8c.word[1] = 1;
    }
    if (scratch->components_1c.word[2] == 1) {
        input = (int32_t)scratch->packet_08.word[2];
        if (input < (int32_t)channel->value_9c.word[2])
            value = (int32_t)channel->value_9c.word[2];
        else {
            if ((int32_t)channel->value_ac.word[2] >= input)
                value = input;
            else
                value = (int32_t)channel->value_ac.word[2];
        }
        ((SfOffset4 *)channel->unknown_3c)->word[2] = (uint32_t)value;
        channel->value_8c.word[2] = 1;
    }
    if (((SfAddress *)channel->unknown_13c)[0] != 0) {
        scratch->packet_08.word[0] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[0];
        scratch->packet_08.word[1] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[1];
        scratch->packet_08.word[2] -= ((SfOffset4 *)(uintptr_t)((SfAddress *)channel->unknown_13c)[0])->word[2];
    }
    if (scratch->enabled_2c == 1)
        result = (uint8_t)cameraCopyTargetToDefaultValue(channel, &scratch->components_1c);
    return result;
}

