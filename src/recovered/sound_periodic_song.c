#include "sf/recovered.h"

/* Authored name: no SYPHON.MAP counterpart (retail-only periodic-song reset). */
void sf_sound_periodic_reset(void)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern int32_t mPeriodicPos, mPeriodicGobj, mPeriodicTick;
    extern uint8_t mPeriodicSongFlag;
    mPeriodicSndBankIndex = 0;
    mPeriodicSongIndex = 0;
    mPeriodicSongFlag = 0;
    mPeriodicDelay = -1;
    mPeriodicTick = 0;
    mPeriodicGobj = 0;
    mPeriodicPos = 0;
}

void SysSoundStopPeriodicSong(void)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern uint8_t mPeriodicSongFlag;
    extern void SysStopSong(int32_t, int32_t);
    extern void sf_sound_periodic_reset(void);
    mPeriodicDelay = -1;
    if (mPeriodicSongFlag == 1)
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
    sf_sound_periodic_reset();
}

void SysSoundPlayPeriodicSong(int32_t bank, int32_t song, int32_t gobj, int32_t pos)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern int32_t mPeriodicPos, mPeriodicGobj, mPeriodicTick;
    extern uint8_t mPeriodicSongFlag;
    extern int32_t gSystemTick_far[];
    mPeriodicSndBankIndex = bank;
    mPeriodicSongIndex = song;
    mPeriodicSongFlag = 0;
    mPeriodicDelay = 6;
    mPeriodicGobj = gobj;
    mPeriodicPos = pos;
    mPeriodicTick = gSystemTick_far[0];
}
