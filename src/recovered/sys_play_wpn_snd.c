#include "sf/recovered.h"

/* SysPlayWpnSnd: SYPHON.MAP name; ported from SF3 main-b (weapon sound with a random +-1 note detune). gcc-2.7.2-cdk. */

void SysPlayWpnSnd(int32_t bank, int32_t sound, uint32_t volume, int32_t offset)
{
    extern SfAddress mSndBankList[];
    extern int32_t snd_GetSoundNote(SfAddress bank, int32_t sound, int32_t index);
    extern void SysPlaySong(int32_t bank, int32_t sound, uint32_t volume, uint32_t d);
    void snd_SetSoundNoteFine(uint8_t *bank, int32_t sound, int32_t note, int32_t fine);
    int rand(void);
    int32_t note, delta;
    int32_t s = sound + offset;
    note = snd_GetSoundNote(mSndBankList[bank], s, -1);
    delta = rand() % 3 - 1;
    snd_SetSoundNoteFine((uint8_t *)(uintptr_t)mSndBankList[bank], s, note + delta, -2);
    SysPlaySong(bank, s, volume, 0);
    snd_SetSoundNoteFine((uint8_t *)(uintptr_t)mSndBankList[bank], s, -1, -2);
}
