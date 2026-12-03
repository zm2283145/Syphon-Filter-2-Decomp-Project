#include "sf/recovered.h"

/* snd_AutoReverb: SYPHON.MAP name (989snd, retail 0x800FCA6C, 652 bytes, gcc-2.8.1-psx --expand-div).
   Ramps the left/right (which 1/2, 3 = both) reverb depth towards a target through a timed sound event
   handled by snd_AutoVerbHandler; delta 0 sets it at once. The abs() calls reproduce retail's
   register use for the magnitude and the step quotient. */

void snd_AutoReverb(int16_t depth, int16_t delta, int32_t which)
{
    typedef struct SfSndEvent {
        uint32_t pad_00[2];
        int32_t flag_08;
        int32_t run_0c;
        uint32_t pad_10;
        int16_t id_14;
        int16_t rate_16;
        int16_t step_18;
        int16_t count_1a;
        int16_t mode_1c;
        int16_t target_1e;
        SfAddress handler_20;
    } SfSndEvent;
    extern uint16_t gReverbDepthL;
    extern uint16_t gReverbDepthR;
    extern uint8_t snd_AutoVerbHandler[];
    SfSndEvent *snd_FindMatchingEvent(int32_t a, int32_t b, int32_t id);
    SfSndEvent *snd_GetFreeEvent(void);
    void snd_RemoveEvent(SfSndEvent *event);
    void snd_UnlockEventProcessing(void);
    void snd_SetReverbDepth(int16_t left, int16_t right);
    void snd_StartEvent(SfSndEvent *event);
    int abs(int);
    SfSndEvent *event;
    int32_t diff, step, mag;
    uint16_t current;
    int16_t id;
    if (which == 3) {
        snd_AutoReverb(depth, delta, 1);
        snd_AutoReverb(depth, delta, 2);
        return;
    }
    id = 11;
    if (which == 1) {
        current = gReverbDepthL;
        id = 10;
    } else
        current = gReverbDepthR;
    event = snd_FindMatchingEvent(0, 1, id);
    if (delta == 0) {
        snd_RemoveEvent(event);
        snd_UnlockEventProcessing();
        if (which == 1)
            snd_SetReverbDepth(depth, gReverbDepthR);
        else
            snd_SetReverbDepth(gReverbDepthL, depth);
        return;
    }
    diff = depth - (int16_t)current;
    if (diff == 0) {
        snd_RemoveEvent(event);
        snd_UnlockEventProcessing();
        return;
    }
    if (event == 0) {
        event = snd_GetFreeEvent();
        if (event == 0) {
            if (which == 1)
                snd_SetReverbDepth(depth, gReverbDepthR);
            else
                snd_SetReverbDepth(gReverbDepthL, depth);
            return;
        }
    }
    step = delta;
    if (abs(diff) < step) {
        mag = abs(step / diff);
        event->mode_1c = 1;
        event->rate_16 = mag;
        event->count_1a = mag;
        if (depth < (int16_t)current)
            event->step_18 = -1;
        else
            event->step_18 = 1;
    } else {
        event->step_18 = diff / step;
        event->mode_1c = 0;
        event->count_1a = 0;
    }
    event->run_0c = 1;
    event->target_1e = depth;
    event->flag_08 = 0;
    event->handler_20 = (SfAddress)(uintptr_t)snd_AutoVerbHandler;
    event->id_14 = id;
    snd_StartEvent(event);
}
