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

uint8_t *snd_GetFreeEvent(void)
{
    /* Byte view of gEventList (36-byte records). */
    extern uint8_t gEventListBytes[] __asm__("gEventList");
    uint8_t *event;
    int32_t i;
    if (gSEventsPaused)
        return 0;
    for (i = 0, event = gEventListBytes; i < 32; i++, event += 36) {
        if (*(int16_t *)(event + 0x14) == 0)
            return event;
    }
    return 0;
}

void snd_StartEvent(uint8_t *event)
{
    extern SfAddress gEventListHead;
    uint8_t *walk = (uint8_t *)(uintptr_t)gEventListHead;
    gLockoutEventProcessing = 1;
    if (walk != event && *(SfAddress *)event == 0) {
        *(SfAddress *)(event + 4) = 0;
        if (walk == 0) {
            gEventListHead = (SfAddress)(uintptr_t)event;
            *(SfAddress *)event = 0;
        } else {
            while (*(SfAddress *)(walk + 4))
                walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 4);
            *(SfAddress *)(walk + 4) = (SfAddress)(uintptr_t)event;
            *(SfAddress *)event = (SfAddress)(uintptr_t)walk;
        }
    }
    gLockoutEventProcessing = 0;
}
