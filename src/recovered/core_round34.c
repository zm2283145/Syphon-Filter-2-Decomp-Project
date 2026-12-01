#include "sf/recovered.h"

int32_t CdPosToInt(const uint8_t *position)
{
    return (((position[0] >> 4) * 10 + (position[0] & 15)) * 60
            + ((position[1] >> 4) * 10 + (position[1] & 15))) * 75
        + ((position[2] >> 4) * 10 + (position[2] & 15)) - 150;
}

/* A separate mapped sound entry has the same complete decoder body. */
int32_t snd_CDPosToLong(const uint8_t *position)
{
    return (((position[0] >> 4) * 10 + (position[0] & 15)) * 60
            + ((position[1] >> 4) * 10 + (position[1] & 15))) * 75
        + ((position[2] >> 4) * 10 + (position[2] & 15)) - 150;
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

uint8_t *snd_CDLongToPos(uint32_t sector, uint8_t *position)
{
    uint32_t total = sector + 150u;
    uint32_t seconds = total / 75u;
    uint32_t minutes = seconds / 60u;
    uint32_t frames = total % 75u;
    seconds %= 60u;
    position[2] = (frames / 10u) * 16u + frames % 10u;
    position[1] = (seconds / 10u) * 16u + seconds % 10u;
    position[0] = (minutes / 10u) * 16u + minutes % 10u;
    return position;
}

int32_t npcIsPosInThisDirection(const int32_t *position,
                                const int32_t *direction,
                                const int32_t *origin)
{
    uint32_t delta[3];
    delta[0] = (uint32_t)position[0] - (uint32_t)origin[0];
    delta[1] = (uint32_t)position[1] - (uint32_t)origin[1];
    /* Retain the intermediate Y write before flattening the vector. */
    __asm__ volatile ("" : : "m"(delta[1]) : "memory");
    delta[2] = (uint32_t)position[2] - (uint32_t)origin[2];
    delta[1] = 0;
    GTEMath_VectorNormal(delta, delta);
    return (int32_t)(SF_LINEAR_PRODUCT((int32_t)delta[0], direction[0])
                     + SF_LINEAR_PRODUCT((int32_t)delta[2], direction[2]));
}
