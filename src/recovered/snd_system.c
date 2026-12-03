#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), system setup. Names from SYPHON.MAP. */

void snd_SetPlaybackMode(int32_t mode)
{
    extern int16_t gStereoOrMono;
    int32_t CdMix(uint8_t *volume);
    uint8_t volume[4];
    gStereoOrMono = mode;
    if (mode == 0) {
        volume[0] = 0x7f;
        volume[2] = 0x7f;
        volume[1] = 0;
        volume[3] = 0;
    } else {
        volume[0] = 0x40;
        volume[2] = 0x40;
        volume[1] = 0x40;
        volume[3] = 0x40;
    }
    CdMix(volume);
}

int32_t snd_GetTickRate(void)
{
    extern int32_t gTickMode;
    switch (gTickMode) {
    case 0:
        return 120;
    case 1:
        return 60;
    case 2:
        return 50;
    }
    return 0;
}
