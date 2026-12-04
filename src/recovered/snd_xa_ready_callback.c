/* snd_XAReadyCallback (989snd, SYPHON.MAP): CD ready callback that chains queued XA cues.
 * gcc-2.8.1-psx. sf_xa_* statics are authored names (no MAP symbol). */
#include "sf/recovered.h"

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
