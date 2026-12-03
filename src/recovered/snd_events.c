#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), timed sound events. Names from SYPHON.MAP. */

void snd_InitEventEngine(void)
{
    typedef struct SfSoundEvent36 {
        uint32_t word_00;
        uint32_t word_04;
        uint32_t word_08[3];
        uint16_t half_14;
        uint16_t half_16;
        uint32_t word_18[3];
    } SfSoundEvent36;
    extern SfSoundEvent36 gEventList[];
    extern SfAddress gEventListHead;
    int32_t i;
    gLockoutEventProcessing = 1;
    gEventListHead = 0;
    for (i = 0; i < 32; i++) {
        gEventList[i].half_14 = 0;
        gEventList[i].word_00 = 0;
        gEventList[i].word_04 = 0;
    }
    gSEventsPaused = 0;
    gLockoutEventProcessing = 0;
}
