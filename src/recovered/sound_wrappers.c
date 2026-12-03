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

void SoundStopAmbientsBeforeEOLM(void)
{
    extern int32_t gLevelEOLMSounds[];
    extern void SysStopSong(uint32_t bank, int32_t song);
    int32_t count = gLevelEOLMSounds[0];
    int32_t i;
    for (i = 0; i < count; i++) {
        SysStopSong(((uint8_t *)gLevelEOLMSounds)[0x14 + i], ((int16_t *)&gLevelEOLMSounds[1])[i]);
    }
}

void SoundStartAmbientsAfterSOLM(void)
{
    extern int32_t gLevelSOLMSounds[];
    extern void SysPlaySong(uint32_t bank, int32_t song, uint32_t c, uint32_t d);
    extern void SysSoundPlayPeriodicSong(uint32_t bank, int32_t song, uint32_t c, uint32_t d);
    int32_t count = gLevelSOLMSounds[0];
    int32_t i;
    for (i = 0; i < count; i++) {
        if (((uint8_t *)gLevelSOLMSounds)[0x1C + i] == 0) {
            SysPlaySong(((uint8_t *)gLevelSOLMSounds)[0x14 + i], ((int16_t *)&gLevelSOLMSounds[1])[i], 0, 0);
        } else {
            SysSoundPlayPeriodicSong(((uint8_t *)gLevelSOLMSounds)[0x14 + i], ((int16_t *)&gLevelSOLMSounds[1])[i], 0, 0);
        }
    }
}

void SysStopSong(int32_t bank, int32_t song)
{
    typedef struct SfLoopSongView {
        int32_t bank;
        int32_t song;
        int32_t word_08;
        int32_t word_0c[3];
        int32_t word_18;
    } SfLoopSongView;
    extern SfAddress mSndBankList[];
    extern SfLoopSongView mLoopSongUpdateList[];
    extern int32_t mLoopSongUpdateCounter;
    extern void snd_StopSound(SfAddress bank, int32_t song);
    extern int32_t snd_IsSoundALooper(SfAddress bank, int32_t song);
    int32_t i;
    snd_StopSound(mSndBankList[bank], song);
    if (snd_IsSoundALooper(mSndBankList[bank], song)) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].bank == bank && mLoopSongUpdateList[i].song == song) {
                mLoopSongUpdateList[i].bank = -1;
                mLoopSongUpdateList[i].song = -1;
                mLoopSongUpdateList[i].word_08 = 0;
                mLoopSongUpdateList[i].word_18 = 0;
                mLoopSongUpdateCounter--;
                return;
            }
        }
    }
}

void SysSoundUpdate(void)
{
    typedef struct SfLoopSongView {
        int32_t bank;
        int32_t song;
        int32_t word_08;
        int32_t position_0c[3];
        int32_t word_18;
    } SfLoopSongView;
    extern SfLoopSongView mLoopSongUpdateList[];
    extern int32_t mLoopSongUpdateCounter;
    extern uint32_t mPeriodicDelay;
    extern uint32_t mPeriodicTick;
    extern void SoundProcessThreat(void);
    extern void SysSetSongVolPan(int32_t bank, int32_t song, int32_t gobj, int32_t *position, int32_t volume, int32_t pan);
    extern void iSoundPlayPeriodicSongCB(void);
    int32_t i;
    int32_t *position;
    SoundProcessThreat();
    if (mLoopSongUpdateCounter != 0) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].bank != -1) {
                position = 0;
                if (mLoopSongUpdateList[i].word_18) {
                    position = mLoopSongUpdateList[i].position_0c;
                }
                SysSetSongVolPan(mLoopSongUpdateList[i].bank, mLoopSongUpdateList[i].song, mLoopSongUpdateList[i].word_08, position, -1, -1);
            }
        }
    }
    if (mPeriodicDelay != (uint32_t)-1 && mPeriodicDelay < gSystemTick[0] - mPeriodicTick) {
        iSoundPlayPeriodicSongCB();
    }
}
