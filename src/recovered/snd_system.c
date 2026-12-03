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

void snd_PrepareMovieSound(int32_t volume, int32_t reverb)
{
    typedef struct SfSpuVolume { int16_t left, right; } SfSpuVolume;
    typedef struct SfSpuExtAttr { SfSpuVolume volume; int32_t reverb; int32_t mix; } SfSpuExtAttr;
    typedef struct SfSpuCommonAttr {
        uint32_t mask;
        SfSpuVolume mvol;
        SfSpuVolume mvolmode;
        SfSpuVolume mvolx;
        SfSpuExtAttr cd;
        SfSpuExtAttr ext;
    } SfSpuCommonAttr;
    void SpuSetCommonAttr(SfSpuCommonAttr *attr);
    SfSpuCommonAttr attr;
    int16_t level;
    attr.mask = 0x3c0;
    attr.cd.reverb = reverb != 0;
    attr.cd.mix = 1;
    level = volume * 0x7fff / 127;
    attr.cd.volume.left = level;
    attr.cd.volume.right = level;
    SpuSetCommonAttr(&attr);
}
