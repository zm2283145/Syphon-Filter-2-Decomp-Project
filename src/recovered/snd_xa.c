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
