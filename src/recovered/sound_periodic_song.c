#include "sf/recovered.h"

/* iSoundPlayPeriodicSongCB: SYPHON.MAP name and globals; alternately plays and stops the periodic song with a random
   delay (6-17 ticks after play, 1-5 or 6-17 after stop). gcc-2.7.2-psx, --absolute-externs=gSystemTick. */

void iSoundPlayPeriodicSongCB(void)
{
    extern uint8_t mPeriodicSongFlag;
    extern int32_t mPeriodicSndBankIndex;
    extern int32_t mPeriodicSongIndex;
    extern int32_t mPeriodicGobj;
    extern int32_t mPeriodicPos;
    extern int32_t mPeriodicDelay;
    extern int32_t mPeriodicTick;
    extern int32_t tick_now __asm__("gSystemTick");
    extern void SysStopSong(int32_t bank, int32_t song);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t gobj, int32_t pos);
    extern int rand(void);
    int32_t delay, r;

    r = rand() % 12;
    delay = r + 6;
    if (mPeriodicSongFlag == 1) {
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
        if (rand() % 10 >= 6)
            delay = rand() % 5 + 1;
    } else {
        SysPlaySong(mPeriodicSndBankIndex, mPeriodicSongIndex, mPeriodicGobj, mPeriodicPos);
    }
    mPeriodicDelay = delay;
    mPeriodicTick = tick_now;
    mPeriodicSongFlag ^= 1;
}
