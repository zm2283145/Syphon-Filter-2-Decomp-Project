#include "sf/recovered.h"

void SysSoundGetSongVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    extern void iSndCalcVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t kind, uint32_t d, uint32_t e);
    iSndCalcVolPan(a, b, c, 0, d, e);
}

void SysSoundClearQueuedInterrupt(void)
{
    extern uint8_t iSndQueueXACB[];
    EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)iSndQueueXACB, 0, 0);
}

void SysSoundPlaySongVolPan(int32_t bank, uint32_t sound, uint32_t volume, uint32_t pan)
{
    extern SfAddress mSndBankList[];
    extern void snd_PlaySoundVolPan(SfAddress bank, uint32_t sound, int32_t volume, int32_t pan);
    snd_PlaySoundVolPan(mSndBankList[bank], sound, (int16_t)volume, (int16_t)pan);
}

void iSndXAFrameCB(uint32_t frame)
{
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)frame | 0x240000, 0, 0, 0);
}

void SysStopGobjXA(int32_t gobj)
{
    extern uint8_t mSndCallbackInfo[];
    extern void SysStopXA(void);
    if ((uint8_t)SysSoundIsXAPlaying() && *(int16_t *)(mSndCallbackInfo + 6) == gobj) {
        SysStopXA();
    }
}

void SysPauseSound(uint32_t pause)
{
    extern int32_t mPeriodicDelay;
    extern int32_t mPeriodicSndBankIndex;
    extern int32_t mPeriodicSongIndex;
    extern void SysStopSong(int32_t bank, int32_t song);
    extern void snd_PauseAllSound(void);
    extern void snd_UnpauseAllSound(void);
    if (mPeriodicDelay != -1) {
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
    }
    if ((uint8_t)pause) {
        snd_PauseAllSound();
    } else {
        snd_UnpauseAllSound();
    }
}
