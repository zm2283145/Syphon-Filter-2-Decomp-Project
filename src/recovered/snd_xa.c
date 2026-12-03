#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), XA playback. Names from SYPHON.MAP;
   sf_xa_playing_word (retail 0x8011F3A0) has no map name (authored). */

int32_t snd_PlayingXA(void)
{
    extern uint32_t sf_xa_playing_word;
    extern uint32_t done_lag;
    if (sf_xa_playing_word)
        return 1;
    return snd_GetTick() < done_lag;
}

void snd_PlayXA_LL(uint8_t mode, uint32_t sector)
{
    extern int16_t sf_xa_half_8011F3AC;
    extern uint32_t sf_xa_word_8011F3A4;
    extern uint32_t sf_xa_playing_word;
    extern uint32_t done_lag;
    uint8_t position[4];
    snd_CDLongToPos(sector, position);
    sf_xa_half_8011F3AC = 0;
    CdControlF(mode, position);
    sf_xa_word_8011F3A4 = 0;
    sf_xa_playing_word = 1;
    done_lag = 0;
}

void snd_UnprepareXA(void)
{
    extern uint32_t sf_xa_prepared_word;
    extern uint32_t sf_xa_playing_word;
    extern SfAddress oldreadycallback;
    extern int32_t gCurrentXAVolGroup;
    void snd_StopXA(void);
    void SpuSetCommonCDMix(int32_t mix);
    SfAddress CdReadyCallback(SfAddress callback);
    uint8_t mode[4];
    if (sf_xa_prepared_word) {
        if (sf_xa_playing_word)
            snd_StopXA();
        SpuSetCommonCDMix(0);
        CdReadyCallback(oldreadycallback);
        mode[0] = 0x80;
        CdControlF(0x0e, mode);
        sf_xa_prepared_word = 0;
        gCurrentXAVolGroup = -1;
    }
}

void snd_PrepareXA(void)
{
    extern uint32_t sf_xa_prepared_word;
    extern uint32_t sf_xa_playing_word;
    extern uint32_t sf_xa_word_8011F3A4;
    extern int16_t sf_xa_half_8011F3AC;
    extern uint32_t done_lag;
    extern SfAddress oldreadycallback;
    extern uint8_t snd_XAReadyCallback[];
    void snd_ClearXACue(void);
    void SpuSetCommonCDMix(int32_t mix);
    SfAddress CdReadyCallback(SfAddress callback);
    int32_t CdControlB(uint8_t command, const uint8_t *parameters, uint8_t *result);
    uint8_t mode[4];
    SfAddress previous;
    if (sf_xa_prepared_word == 0) {
        done_lag = 0;
        sf_xa_half_8011F3AC = 0;
        previous = CdReadyCallback((SfAddress)(uintptr_t)snd_XAReadyCallback);
        if (previous != (SfAddress)(uintptr_t)snd_XAReadyCallback)
            oldreadycallback = previous;
        mode[0] = 0xc8;
        CdControlB(0x0e, mode, 0);
        snd_ClearXACue();
        sf_xa_playing_word = 0;
        sf_xa_word_8011F3A4 = 0;
        sf_xa_prepared_word = 1;
        SpuSetCommonCDMix(1);
    }
}

void snd_PauseXA(int32_t release)
{
    extern uint32_t sf_xa_prepared_word;
    extern uint32_t sf_xa_playing_word;
    extern uint32_t sf_xa_word_8011F3A4;
    extern SfAddress oldreadycallback;
    void SpuSetCommonCDMix(int32_t mix);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    SfAddress CdReadyCallback(SfAddress callback);
    uint8_t mode[4];
    if (sf_xa_playing_word) {
        CdControlF(9, 0);
        SpuSetCommonCDVolume(0, 0);
        sf_xa_word_8011F3A4 = 1;
        sf_xa_playing_word = 0;
        if (release) {
            CdReadyCallback(oldreadycallback);
            mode[0] = 0x80;
            CdControlF(0x0e, mode);
            sf_xa_prepared_word = 0;
            SpuSetCommonCDMix(0);
        }
    }
}

void snd_ProcessXATick(void)
{
    extern SfAddress gUserXACallback;
    extern int32_t gUserXACallbackFrame;
    extern uint32_t gUserXACallbackData;
    extern uint32_t sf_xa_word_8011F3A4;
    SfAddress callback;
    int32_t position;
    if (gUserXACallback) {
        callback = gUserXACallback;
        if (gUserXACallbackFrame == -1 && !(snd_PlayingXA() || sf_xa_word_8011F3A4)) {
            gUserXACallback = 0;
            ((void (*)(int32_t, int32_t, uint32_t))(uintptr_t)callback)(gUserXACallbackFrame, -1, gUserXACallbackData);
        } else if (gUserXACallbackFrame != -1) {
            if (snd_PlayingXA() || sf_xa_word_8011F3A4) {
                position = snd_GetXAPos();
                if (position >= gUserXACallbackFrame) {
                    gUserXACallback = 0;
                    ((void (*)(int32_t, int32_t, uint32_t))(uintptr_t)callback)(gUserXACallbackFrame, position, gUserXACallbackData);
                }
            } else {
                gUserXACallback = 0;
                ((void (*)(int32_t, int32_t, uint32_t))(uintptr_t)callback)(gUserXACallbackFrame, -1, gUserXACallbackData);
            }
        }
    }
}

void snd_SetXAVolPan(int32_t volume, int32_t pan)
{
    extern int32_t gCurrentXAVolGroup;
    extern int32_t gCurrentXAVol;
    extern int32_t gCurrentXAPan;
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    int16_t level[2];
    if (pan == -2)
        pan = gCurrentXAPan;
    if (volume == -2)
        volume = gCurrentXAVol;
    level[1] = 0;
    level[0] = 0;
    snd_MakeVolumes(127, volume, pan, 127, 0, 127, 0, level);
    level[0] = snd_AdjustVolToGroup(level[0], gCurrentXAVolGroup) * 2;
    level[1] = snd_AdjustVolToGroup(level[1], gCurrentXAVolGroup) * 2;
    SpuSetCommonCDVolume(level[0], level[1]);
    gCurrentXAVol = volume;
    gCurrentXAPan = pan;
}

void snd_StopXA(void)
{
    extern uint32_t sf_xa_word_8011F3A4;
    extern uint32_t sf_xa_playing_word;
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    void snd_ClearXACue(void);
    sf_xa_word_8011F3A4 = 0;
    sf_xa_playing_word = 0;
    SpuSetCommonCDVolume(0, 0);
    CdControlF(9, 0);
    snd_ClearXACue();
}

void snd_XAFunctionsNeeded(void)
{
    extern SfAddress g_sndproc_XATickProc;
    void snd_ProcessXATick(void);
    g_sndproc_XATickProc = (SfAddress)(uintptr_t)snd_ProcessXATick;
}

void snd_SetXACallbackFunction(uint32_t callback, uint32_t argument, uint32_t context)
{
    extern SfAddress gUserXACallback;
    extern int32_t gUserXACallbackFrame;
    extern uint32_t gUserXACallbackData;
    gUserXACallback = callback;
    gUserXACallbackFrame = argument;
    gUserXACallbackData = context;
}

int32_t snd_RegisterXABlockWithLoc(uint8_t *state, SfAddress block)
{
    int32_t result;
    *(SfAddress *)(state + 0x84) = block;
    result = -7;
    if (block)
        result = 0;
    return result;
}
