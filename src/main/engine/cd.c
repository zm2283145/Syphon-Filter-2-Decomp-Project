#include "sf/recovered.h"

uint8_t *CdLastPos(void)
{
    extern uint8_t sf_cd_last_pos_8011d1d4[];
    return sf_cd_last_pos_8011d1d4;
}

uint8_t *CdIntToPos(int32_t sector, uint8_t *position)
{
    int32_t total = (uint32_t)sector + 150u;
    int32_t seconds = total / 75;
    int32_t minutes = seconds / 60;
    int32_t frames = total % 75;
    seconds %= 60;
    position[2] = (frames / 10) * 16 + frames % 10;
    position[1] = (seconds / 10) * 16 + seconds % 10;
    position[0] = (minutes / 10) * 16 + minutes % 10;
    return position;
}

int32_t CdPosToInt(const uint8_t *position)
{
    return (((position[0] >> 4) * 10 + (position[0] & 15)) * 60
            + ((position[1] >> 4) * 10 + (position[1] & 15))) * 75
        + ((position[2] >> 4) * 10 + (position[2] & 15)) - 150;
}
