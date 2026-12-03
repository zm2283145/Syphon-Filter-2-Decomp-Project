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
