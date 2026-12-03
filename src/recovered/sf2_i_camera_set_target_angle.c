#include "sf/recovered.h"

int32_t iCameraSetTargetAngle(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{
    extern int32_t cameraCopyTargetToDefaultValue();
    extern void limitAngleToPlusOrMinus180(int32_t, uint32_t *);
    int32_t input, value;
    uint32_t *position;
    uint8_t result = 1;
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
        scratch->packet_08.word[0] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[0]) {
            limitAngleToPlusOrMinus180(value, &((SfOffset4 *)channel->unknown_3c)->word[0]);
            position = &channel->value_0c.word[0];
            limitAngleToPlusOrMinus180((int32_t)*position, position);
            getClosestEquivalentAngle((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[0], (int32_t *)position);
        }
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
        scratch->packet_08.word[1] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[1]) {
            limitAngleToPlusOrMinus180(value, &((SfOffset4 *)channel->unknown_3c)->word[1]);
            position = &channel->value_0c.word[1];
            limitAngleToPlusOrMinus180((int32_t)*position, position);
            getClosestEquivalentAngle((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[1], (int32_t *)position);
        }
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
        scratch->packet_08.word[2] = (uint32_t)value;
        if ((uint32_t)value != ((SfOffset4 *)channel->unknown_3c)->word[2]) {
            limitAngleToPlusOrMinus180(value, &((SfOffset4 *)channel->unknown_3c)->word[2]);
            position = &channel->value_0c.word[2];
            limitAngleToPlusOrMinus180((int32_t)*position, position);
            getClosestEquivalentAngle((int32_t)*position, (int32_t)((SfOffset4 *)channel->unknown_3c)->word[2], (int32_t *)position);
        }
        channel->value_8c.word[2] = 1;
    }
    if (scratch->enabled_2c == 1)
        result = (uint8_t)cameraCopyTargetToDefaultValue(channel, &scratch->components_1c);
    return result;
}
