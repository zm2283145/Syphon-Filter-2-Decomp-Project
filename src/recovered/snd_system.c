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

void snd_SetMasterVolume(int32_t group, int32_t volume)
{
    extern int32_t gMasterVol[];
    extern int32_t gCurrentXAVolGroup;
    extern int32_t gCurrentXAVol;
    extern int32_t gCurrentXAPan;
    void snd_AdjustAllChannelsMasterVolume(int32_t volume, int32_t group);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    void SpuSetCommonMasterVolume(int16_t left, int16_t right);
    int16_t level[2];
    if (volume > 127)
        volume = 127;
    if (volume < 0)
        volume = 0;
    if (group != 3) {
        gMasterVol[group] = volume;
        snd_AdjustAllChannelsMasterVolume(volume, group);
        if (group == gCurrentXAVolGroup) {
            snd_MakeVolumes(127, gCurrentXAVol, gCurrentXAPan, 127, 0, 127, 0, level);
            level[0] = snd_AdjustVolToGroup(level[0], group) * 2;
            level[1] = snd_AdjustVolToGroup(level[1], group) * 2;
            SpuSetCommonCDVolume(level[0], level[1]);
        }
    } else {
        SpuSetCommonMasterVolume(volume * 129, volume * 129);
    }
}

int32_t snd_InstallSoundTick(void)
{
    extern int32_t gTickMode;
    extern int32_t gTimerEventDescriptor;
    void EnterCriticalSection(void);
    void ExitCriticalSection(void);
    int32_t OpenEvent(uint32_t desc, int32_t spec, int32_t mode, SfAddress handler);
    int32_t EnableEvent(int32_t event);
    int32_t SetRCnt(uint32_t spec, uint16_t target, int32_t mode);
    int32_t ResetRCnt(uint32_t spec);
    int32_t StartRCnt(uint32_t spec);
    extern uint8_t snd_SoundTickHandler[];
    uint32_t counter = 0xf2000003;
    if (gTickMode == 0)
        counter = 0xf2000002;
    EnterCriticalSection();
    gTimerEventDescriptor = OpenEvent(counter, 2, 0x1000, (SfAddress)(uintptr_t)snd_SoundTickHandler);
    if (gTimerEventDescriptor == -1) {
        ExitCriticalSection();
        return -1;
    }
    if (EnableEvent(gTimerEventDescriptor) == 0) {
        ExitCriticalSection();
        return -2;
    }
    if (counter == 0xf2000002 && SetRCnt(0xf2000002, 0x89d0, 0x1000) == 0) {
        ExitCriticalSection();
        return -3;
    }
    ExitCriticalSection();
    if (counter == 0xf2000002) {
        ResetRCnt(0xf2000002);
        StartRCnt(0xf2000002);
    }
    return 0;
}

int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group)
{
    extern int32_t gMasterVol[];
    int32_t level = volume * gMasterVol[group] / 127;
    int32_t sign = 1;
    if (level < 0)
        sign = -1;
    level = level * level / 16383 * sign;
    return level;
}

int32_t snd_StartSoundSystem(int32_t mode)
{
    extern int32_t gTickMode;
    extern int32_t gTickRate;
    extern int32_t gMicsPerTick;
    extern uint32_t gLockMasterTick;
    void StoreMyGP(void);
    void snd_SRAMInitMalloc(void);
    void snd_InitEventEngine(void);
    void SpuInit(void);
    int32_t previous = gTickMode;
    int32_t rate, result;
    if (previous != -1)
        return -5;
    StoreMyGP();
    snd_SRAMInitMalloc();
    snd_InitLoader();
    snd_InitVoiceAllocator();
    snd_InitEventEngine();
    SpuInit();
    gTickMode = mode;
    rate = snd_GetTickRate();
    gTickRate = rate;
    gMicsPerTick = 100000000 / (rate * 999 / 10);
    result = snd_InstallSoundTick();
    if (result != 0) {
        gTickMode = previous;
        return result;
    }
    snd_SetPlaybackMode(0);
    snd_SetMasterVolume(0, 127);
    snd_SetMasterVolume(1, 127);
    snd_SetMasterVolume(2, 127);
    snd_SetMasterVolume(3, 127);
    gLockMasterTick = 0;
    return 0;
}
