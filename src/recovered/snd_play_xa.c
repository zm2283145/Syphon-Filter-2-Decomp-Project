#include "sf/recovered.h"

/* snd_PlayXA: SYPHON.MAP name (989snd, retail 0x800F957C, 564 bytes, gcc-2.8.1-psx). Starts an XA
   stream at once when none is playing (CD filter, volumes, reverb, snd_PlayXA_LL), otherwise queues it
   in the 8-entry TheCue ring. The sf_xa_word_* statics have no MAP symbol (authored names, shared with
   snd_xa.c). Storing gStartPos first fixes the start/stream s-register order. */

int32_t snd_PlayXA(uint8_t *stream, uint32_t start, int32_t offset, int32_t vol, int32_t pan, int32_t group, int32_t reverb, int32_t force, int32_t user)
{
    typedef struct SfXACue { uint8_t *stream_00; uint32_t start_04; int32_t offset_08; int32_t user_0c; int32_t vol_10; int32_t pan_14; int32_t group_18; int32_t reverb_1c; } SfXACue;
    extern uint32_t sf_xa_word_8011F3A4;
    extern uint32_t sf_xa_word_8011F3B0;
    extern uint32_t sf_xa_word_8011F398;
    extern uint32_t sf_xa_word_8011F3A8;
    extern uint32_t sf_xa_reverb_word;
    extern uint32_t gEndPos;
    extern uint32_t gStartPos;
    extern int32_t gIndexWord __asm__("gIndex");
    extern int32_t gCurrentXAVolGroup;
    extern int32_t gCurrentXAVol;
    extern int32_t gCurrentXAPan;
    extern int32_t gAwaitingReverbChange;
    extern int16_t gReverbDepthL;
    extern int16_t gReverbDepthR;
    extern SfXACue *CueNextWrite;
    extern SfXACue TheCue[];
    void snd_RemoveAllEventsForSound(int32_t a, int32_t b);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    void SpuSetCommonCDReverb(int32_t on);
    void SpuSetReverbModeDepth(int16_t left, int16_t right);
    void snd_PlayXA_LL(uint8_t mode, uint32_t sector);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    uint8_t filter[4];
    int16_t level[2];
    if ((snd_PlayingXA() || sf_xa_word_8011F3A4) && !force)
        return -10;
    sf_xa_word_8011F3B0 = 0;
    if (!snd_PlayingXA() && !sf_xa_word_8011F3A4) {
        snd_RemoveAllEventsForSound(0, 1010);
        gStartPos = start;
        gEndPos = 64;
        filter[0] = 1;
        sf_xa_word_8011F398 = 0;
        filter[1] = offset;
        gIndexWord = (uint8_t)offset;
        sf_xa_word_8011F3A8 = 0;
        level[1] = 0;
        level[0] = 0;
        CdControlF(0x0d, filter);
        snd_MakeVolumes(127, vol, pan, 127, 0, 127, 0, level);
        level[0] = snd_AdjustVolToGroup(level[0], group) * 2;
        level[1] = snd_AdjustVolToGroup(level[1], group) * 2;
        SpuSetCommonCDVolume(level[0], level[1]);
        if (reverb)
            SpuSetCommonCDReverb(1);
        else
            SpuSetCommonCDReverb(0);
        snd_PlayXA_LL(6, gStartPos);
        gCurrentXAVolGroup = group;
        gCurrentXAVol = vol;
        gCurrentXAPan = pan;
        sf_xa_reverb_word = reverb;
        if (gAwaitingReverbChange) {
            SpuSetReverbModeDepth(gReverbDepthL, gReverbDepthR);
            gAwaitingReverbChange = 0;
        }
        return 0;
    }
    CueNextWrite->stream_00 = stream;
    CueNextWrite->start_04 = start;
    CueNextWrite->offset_08 = offset;
    CueNextWrite->user_0c = user;
    CueNextWrite->vol_10 = vol;
    CueNextWrite->pan_14 = pan;
    CueNextWrite->group_18 = group;
    CueNextWrite->reverb_1c = reverb;
    CueNextWrite++;
    if (CueNextWrite > &TheCue[7])
        CueNextWrite = TheCue;
    return 0;
}



/* WIP 7 diffs: only stream(s4)/start(s3) register swap. args: local/mb/cur/playxa.args */
