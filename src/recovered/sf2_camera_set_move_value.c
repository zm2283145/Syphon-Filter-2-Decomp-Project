#include "sf/recovered.h"

int32_t CameraSetMoveValue(SfOffset4 *value, SfOffset4 *auxiliary, uint32_t word, SfCameraMoveScratch *scratch)
{
    uint8_t result = 1;
    if (word == 0) {
        value->word[0] = scratch->packet_08.word[0];
        if (scratch->enabled_2c == 1 && auxiliary != 0)
            auxiliary->word[0] = scratch->packet_08.word[0];
    } else if (word < 3) {
        if (scratch->components_1c.word[0] == 1)
            value->word[0] = scratch->packet_08.word[0];
        if (scratch->components_1c.word[1] == 1)
            value->word[1] = scratch->packet_08.word[1];
        if (scratch->components_1c.word[2] == 1)
            value->word[2] = scratch->packet_08.word[2];
        if (scratch->enabled_2c == 1 && auxiliary != 0) {
            if (scratch->components_1c.word[0] == 1)
                auxiliary->word[0] = scratch->packet_08.word[0];
            if (scratch->components_1c.word[1] == 1)
                auxiliary->word[1] = scratch->packet_08.word[1];
            if (scratch->components_1c.word[2] == 1)
                auxiliary->word[2] = scratch->packet_08.word[2];
        }
    } else
        result = 0;
    return result;
}
