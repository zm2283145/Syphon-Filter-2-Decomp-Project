#include "sf/recovered.h"

/* Adapted from the SF3 project's MIT-licensed matching C. */
uint32_t MovementBasicInfoReset(uint32_t *movement, const SfOffset4 *initial)
{
    if (initial) {
        *(SfOffset4 *)(movement + 0) = *initial;
        *(SfOffset4 *)(movement + 16) = *initial;
    }
    movement[4] = 0;
    movement[5] = 0;
    movement[6] = 0;
    movement[8] = 0;
    movement[9] = 0;
    movement[10] = 0;
    movement[12] = 0;
    movement[13] = 0;
    movement[14] = 0;
    movement[20] = 0;
    movement[21] = 0;
    movement[22] = 0;
    movement[24] = 0;
    movement[25] = 0;
    movement[26] = 0;
    movement[28] = 0;
    movement[29] = 0;
    movement[30] = 0;
    return 1;
}

uint32_t MovementBasicInfoUpdate(uint32_t *movement,
                                 const SfOffset4 *position)
{
    *(SfOffset4 *)(movement + 16) = *position;
    movement[20] = movement[16] - movement[0];
    movement[21] = movement[17] - movement[1];
    movement[22] = movement[18] - movement[2];
    movement[20] <<= 12;
    movement[21] <<= 12;
    movement[22] <<= 12;
    *(SfOffset4 *)(movement + 24) = *(const SfOffset4 *)(movement + 20);
    movement[28] = movement[24] - movement[8];
    movement[29] = movement[25] - movement[9];
    movement[30] = movement[26] - movement[10];
    return 1;
}

uint32_t MovementBasicInfoUpdateCurrent(uint32_t *movement)
{
    *(SfOffset4 *)(movement + 0) = *(const SfOffset4 *)(movement + 16);
    *(SfOffset4 *)(movement + 4) = *(const SfOffset4 *)(movement + 20);
    *(SfOffset4 *)(movement + 8) = *(const SfOffset4 *)(movement + 24);
    *(SfOffset4 *)(movement + 12) = *(const SfOffset4 *)(movement + 28);
    return 1;
}
