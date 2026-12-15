#include "sf/recovered.h"

extern uint8_t sf_xa_process_tick_entry[];
extern SfAddress sf_xa_tick_handler_word;
void snd_XAFunctionsNeeded(void)
{
    sf_xa_tick_handler_word = (SfAddress)(uintptr_t)sf_xa_process_tick_entry;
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

extern uint32_t sf_xa_callback_word;
extern uint32_t sf_xa_callback_argument_word;
extern uint32_t sf_xa_callback_context_word;
void snd_SetXACallbackFunction(uint32_t callback, uint32_t argument, uint32_t context)
{
    sf_xa_callback_word = callback;
    sf_xa_callback_argument_word = argument;
    sf_xa_callback_context_word = context;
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

int32_t snd_PlayXAStream(uint8_t *stream, int32_t sector, int32_t vol, int32_t pan, int32_t a4, int32_t a5, int32_t a6, int32_t a7)
{
    extern SfAddress gXAStreamPlayCallback;
    void snd_PrepareXA(void);
    int32_t snd_PlayXA(uint8_t *stream, uint32_t start, int16_t offset, int32_t vol, int32_t pan, int32_t a4, int32_t a5, int32_t a6, int32_t a7);
    int16_t chunk;
    typedef struct SfXAStream { uint8_t opaque_00[0x84]; uint32_t base_84; uint32_t pad_88; int32_t per_8c; uint32_t table_90[1]; } SfXAStream;
    int32_t offset;
    uint32_t start;
    chunk = sector / *(int32_t *)(stream + 0x8c);
    offset = sector - chunk * *(int32_t *)(stream + 0x8c);
    if (chunk)
        start = ((SfXAStream *)stream)->base_84 + ((SfXAStream *)stream)->table_90[chunk - 1];
    else
        start = *(uint32_t *)(stream + 0x84);
    if (gXAStreamPlayCallback && !((int32_t (*)(uint8_t *, int32_t, int32_t))(uintptr_t)gXAStreamPlayCallback)(stream, sector, a7))
        return -9;
    snd_PrepareXA();
    return snd_PlayXA(stream, start, offset, vol, pan, a4, a5, a6, a7);
}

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

void snd_ContinueXA(void)
{
    extern uint32_t sf_xa_word_8011F3A4;
    extern uint32_t sf_xa_prepared_word;
    extern uint32_t sf_xa_position_word;
    extern uint32_t sf_xa_reverb_word;
    extern int16_t sf_xa_half_8011F3AC;
    extern uint32_t done_lag;
    extern SfAddress oldreadycallback;
    extern uint8_t snd_XAReadyCallback[];
    extern uint8_t gIndex;
    extern uint32_t gStartPos;
    extern int32_t gCurrentXAVolGroup;
    extern int32_t gCurrentXAVol;
    extern int32_t gCurrentXAPan;
    void SpuSetCommonCDMix(int32_t mix);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    void SpuSetCommonCDReverb(int32_t on);
    SfAddress CdReadyCallback(SfAddress callback);
    void snd_PlayXA_LL(uint8_t mode, uint32_t sector);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    int16_t level[2];
    uint8_t mode[4];
    uint8_t filter[4];
    int16_t first[2];
    SfAddress previous;
    if (sf_xa_word_8011F3A4) {
        if (sf_xa_prepared_word == 0) {
            done_lag = 0;
            sf_xa_half_8011F3AC = 0;
            previous = CdReadyCallback((SfAddress)(uintptr_t)snd_XAReadyCallback);
            if (previous != (SfAddress)(uintptr_t)snd_XAReadyCallback)
                oldreadycallback = previous;
            mode[0] = 0xc8;
            CdControlB(0x0e, mode, 0);
            sf_xa_prepared_word = 1;
            filter[0] = 1;
            filter[1] = gIndex;
            first[1] = 0;
            first[0] = 0;
            CdControlF(0x0d, filter);
            SpuSetCommonCDMix(1);
            snd_MakeVolumes(127, gCurrentXAVol, gCurrentXAPan, 127, 0, 127, 0, first);
            first[0] = snd_AdjustVolToGroup(first[0], gCurrentXAVolGroup) * 2;
            first[1] = snd_AdjustVolToGroup(first[1], gCurrentXAVolGroup) * 2;
            SpuSetCommonCDVolume(first[0], first[1]);
            if (sf_xa_reverb_word)
                SpuSetCommonCDReverb(1);
            else
                SpuSetCommonCDReverb(0);
        }
        snd_PlayXA_LL(6, gStartPos + (sf_xa_position_word << 5));
        snd_MakeVolumes(127, gCurrentXAVol, gCurrentXAPan, 127, 0, 127, 0, level);
        level[0] = snd_AdjustVolToGroup(level[0], gCurrentXAVolGroup) * 2;
        level[1] = snd_AdjustVolToGroup(level[1], gCurrentXAVolGroup) * 2;
        SpuSetCommonCDVolume(level[0], level[1]);
        sf_xa_word_8011F3A4 = 0;
    }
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

uint32_t snd_GetXAPos(void)
{
    extern uint32_t sf_xa_position_word;
    return sf_xa_position_word;
}

/* A separate mapped sound entry has the same complete decoder body. */
int32_t snd_CDPosToLong(const uint8_t *position)
{
    return (((position[0] >> 4) * 10 + (position[0] & 15)) * 60
            + ((position[1] >> 4) * 10 + (position[1] & 15))) * 75
        + ((position[2] >> 4) * 10 + (position[2] & 15)) - 150;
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

void snd_ClearXACue(void)
{
    typedef struct SfXACueView {
        uint32_t word_00;
        uint32_t active_04;
        uint32_t word_08[6];
    } SfXACueView;
    extern SfXACueView TheCue[];
    extern SfXACueView *CueNextRead;
    extern SfXACueView *CueNextWrite;
    int32_t i;
    for (i = 7; i >= 0; i--) {
        TheCue[i].active_04 = 0;
    }
    CueNextRead = TheCue;
    CueNextWrite = TheCue;
}

/* snd_XAReadyCallback (989snd, SYPHON.MAP): CD ready callback that chains queued XA cues.
 * gcc-2.8.1-psx. sf_xa_* statics are authored names (no MAP symbol). */
void snd_XAReadyCallback(int32_t status)
{
    typedef struct SfXACue { uint8_t *stream_00; uint32_t start_04; int32_t offset_08; int32_t user_0c; int32_t vol_10; int32_t pan_14; int32_t group_18; int32_t reverb_1c; } SfXACue;
    extern uint32_t sf_xa_playing_word;
    extern uint32_t sf_xa_position_word;
    extern uint32_t sf_xa_word_8011F3A8;
    extern uint32_t sf_xa_word_8011F3B0;
    extern uint32_t sf_xa_word_8011F3BC;
    extern int16_t sf_xa_half_8011F3AC;
    extern uint32_t sf_xa_reverb_word;
    extern uint32_t done_lag;
    extern SfAddress gXAStreamPlayCallback;
    extern uint32_t gEndPos;
    extern uint32_t gStartPos;
    extern int32_t gIndexWord __asm__("gIndex");
    extern int32_t gCurrentXAVolGroup;
    extern int32_t gCurrentXAVol;
    extern int32_t gCurrentXAPan;
    extern SfXACue *CueNextRead;
    extern SfXACue TheCue[];
    extern uint16_t sf_xa_sector_header[];
    void snd_ClearXACue(void);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    void SpuSetCommonCDReverb(int32_t on);
    void snd_PlayXA_LL(uint8_t mode, uint32_t sector);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    int32_t CdGetSector(void *buffer, int32_t words);
    uint8_t filter[4];
    int16_t level[2];
    if (status == 1) {
        if (!sf_xa_playing_word) {
            CdControlF(9, 0);
            return;
        }
        if (++sf_xa_position_word > gEndPos) {
            if (CueNextRead->start_04) {
                if (gXAStreamPlayCallback && !((int32_t (*)(uint8_t *, int32_t, int32_t))(uintptr_t)gXAStreamPlayCallback)(
                        CueNextRead->stream_00, CueNextRead->offset_08, CueNextRead->user_0c)) {
                    CdControlF(9, 0);
                    sf_xa_playing_word = 0;
                    snd_ClearXACue();
                    return;
                }
                gEndPos = 64;
                sf_xa_position_word = 0;
                sf_xa_word_8011F3A8 = 0;
                gStartPos = CueNextRead->start_04;
                filter[0] = 1;
                gIndexWord = filter[1] = CueNextRead->offset_08;
                CdControlF(0x0d, filter);
                snd_MakeVolumes(127, CueNextRead->vol_10, CueNextRead->pan_14, 127, 0, 127, 0, level);
                level[0] = snd_AdjustVolToGroup(level[0], CueNextRead->group_18) * 2;
                level[1] = snd_AdjustVolToGroup(level[1], CueNextRead->group_18) * 2;
                SpuSetCommonCDVolume(level[0], level[1]);
                if (CueNextRead->reverb_1c)
                    SpuSetCommonCDReverb(1);
                else
                    SpuSetCommonCDReverb(0);
                snd_PlayXA_LL(6, gStartPos);
                {
                    int32_t group = CueNextRead->group_18;
                    int32_t vol = CueNextRead->vol_10;
                    int32_t pan = CueNextRead->pan_14;
                    int32_t reverb = CueNextRead->reverb_1c;
                    CueNextRead->start_04 = 0;
                    CueNextRead++;
                    gCurrentXAVolGroup = group;
                    gCurrentXAVol = vol;
                    gCurrentXAPan = pan;
                    sf_xa_reverb_word = reverb;
                }
                if (CueNextRead > &TheCue[7])
                    CueNextRead = TheCue;
            } else {
                SpuSetCommonCDVolume(0, 0);
                CdControlF(9, 0);
                sf_xa_playing_word = 0;
                sf_xa_word_8011F3B0 = status;
                done_lag = snd_GetTick() + 25;
            }
        } else if (!sf_xa_word_8011F3A8) {
            sf_xa_word_8011F3A8 = status;
            CdGetSector(sf_xa_sector_header, 16);
            gEndPos = sf_xa_sector_header[gIndexWord] + sf_xa_word_8011F3BC;
        }
    } else if (status == 5) {
        if (++sf_xa_half_8011F3AC >= 6) {
            CdControlF(9, 0);
            sf_xa_playing_word = 0;
            snd_ClearXACue();
            sf_xa_half_8011F3AC = 0;
        }
    }
}
