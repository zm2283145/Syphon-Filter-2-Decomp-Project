#include "sf/recovered.h"

/* mSoundSystemInitFlag, mSndBankList, mSndMMD, mMMD, mLoopSongUpdateList, mLoopSongUpdateCounter and mXATrash are SF2
 * prototype SYPHON.MAP counterpart names. */

void SysStopSound(void)
{
    extern uint8_t mSoundSystemInitFlag;
    extern SfAddress mSndBankList[];
    extern SfAddress mSndMMD;
    extern SfAddress mMMD;
    extern SfLoopSongView mLoopSongUpdateList[];
    extern int32_t mLoopSongUpdateCounter;
    extern uint8_t *mXATrash;
    void snd_RemoveBank(uint8_t *bank);
    void snd_UnregisterMIDI(uint8_t *block);
    int32_t i;

    if (mSoundSystemInitFlag) {
        for (i = 0; i < 4; i++) {
            snd_RemoveBank((uint8_t *)mSndBankList[i]);
        }
        if (mSndMMD) {
            snd_UnregisterMIDI((uint8_t *)mSndMMD);
        }
        if (mMMD) {
            snd_UnregisterMIDI((uint8_t *)mMMD);
        }
        for (i = 0; i < 8; i++) {
            mLoopSongUpdateList[i].bank_00 = -1;
            mLoopSongUpdateList[i].sound_04 = -1;
            mLoopSongUpdateList[i].word_08 = 0;
            mLoopSongUpdateList[i].word_18 = 0;
        }
        mLoopSongUpdateCounter = 0;
        mXATrash = 0;
        mSoundSystemInitFlag = 0;
    }
}