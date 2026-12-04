#include "sf/recovered.h"

/* snd_ProcessEventList (SYPHON.MAP; 989snd, gcc-2.8.1-psx): runs the sound event list unless event processing is
 * locked out or paused. Each event with repeat mode 1 counts down; at zero its callback gets the value advanced by its
 * step, and a repeating event that is not finished reloads its countdown; finished events are removed. The step is
 * loaded into the result variable first (retail reuses that register). Field names authored. */

void snd_ProcessEventList(void)
{
    typedef struct SfSoundEvent36 {
        struct SfSoundEvent36 *prev_00;
        struct SfSoundEvent36 *next_04;
        uint32_t handle_08;
        uint32_t sound_0c;
        int32_t value_10;
        int16_t kind_14;
        int16_t reload_16;
        int16_t delta_18;
        int16_t countdown_1a;
        int16_t repeat_1c;
        int16_t pad_1e;
        int32_t (*proc_20)(struct SfSoundEvent36 *event, int32_t value);
    } SfSoundEvent36;

    extern SfSoundEvent36 *gEventListHead;

    

    

    void snd_RemoveEvent(SfSoundEvent36 *event);
    SfSoundEvent36 *event, *current;
    int32_t done;
    if (gLockoutEventProcessing || gSEventsPaused)
        return;
    event = gEventListHead;
    while (event) {
        done = 0;
        if (event->repeat_1c == 1)
            event->countdown_1a--;
        if (event->countdown_1a == 0) {
            done = event->delta_18;
            done = event->proc_20(event, event->value_10 += done);
            if (done == 0 && event->repeat_1c == 1)
                event->countdown_1a = event->reload_16;
        }
        current = event;
        event = event->next_04;
        if (done)
            snd_RemoveEvent(current);
    }
}
