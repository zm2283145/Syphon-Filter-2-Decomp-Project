#include "sf/recovered.h"

void SysStopAllSongs(void)
{
    typedef struct { int32_t a; int32_t b; int32_t c; int32_t pad[3]; int32_t d; } SfLoopSong;
    extern uint8_t mSoundSystemInitFlag, mExciteShootFlag;
    extern int32_t mSndBankList[];
    extern int32_t mLoopSongUpdateCounter;
    extern SfLoopSong mLoopSongUpdateList[];
    extern void snd_StopAllSoundsInBank(int32_t);
    extern void sf_sound_periodic_reset(void);
    int32_t i;

    if (mSoundSystemInitFlag != 0) {
        for (i = 0; i < 6; i++) {
            if (i != 4 && mSndBankList[i] != 0)
                snd_StopAllSoundsInBank(mSndBankList[i]);
        }
        for (i = 0; i < 8; i++) {
            mLoopSongUpdateList[i].a = -1;
            mLoopSongUpdateList[i].b = -1;
            mLoopSongUpdateList[i].c = 0;
            mLoopSongUpdateList[i].d = 0;
        }
        mLoopSongUpdateCounter = 0;
        mExciteShootFlag = 0;
        sf_sound_periodic_reset();
        snd_SetGlobalExcite(0);
    }
}

void SysSetSongVolPan(int32_t bank, int32_t sound, int32_t a2, int32_t a3, int32_t vol_override, int32_t pan_override)
{
    extern int32_t mSndBankList[];
    extern void iSndCalcVolPan(int32_t, int32_t, int32_t, int32_t, int16_t *, int16_t *);
    extern void snd_SetSoundNoteFine(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void snd_SetSoundVolPan(int32_t, int32_t, int32_t, int32_t);
    int16_t vol, pan;
    iSndCalcVolPan(bank, sound, a2, a3, &vol, &pan);
    if (vol_override != -1)
        vol = vol_override;
    if (pan_override != -1)
        pan = pan_override;
    snd_SetSoundNoteFine(mSndBankList[bank], (int16_t)sound, pan, 0, 30, 4);
    snd_SetSoundVolPan(mSndBankList[bank], sound, vol, -2);
}

void iSndExciteShootCB(void)
{
    extern uint8_t mExciteShootFlag;
    mExciteShootFlag = 0;
}
