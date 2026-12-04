#include "sf/recovered.h"

/* snd_PanSweepEventProc (GUESSED name, SF3-only 989snd event callback between snd_GetTickRate and snd_SetSoundNoteFine; gcc-2.8.1-psx) */

/* snd_PanSweepEventProc (GUESSED name; SF3-only 989snd routine with no SF2 prototype counterpart, between
 * snd_GetTickRate and snd_SetSoundNoteFine). Event callback that sweeps a playing sound's pan toward a target: when
 * the sound stopped it just stores the target pan in the tone (+0x14); otherwise it advances the pan by the event's
 * step (+0x18, in 1/100 degree), snaps to the target (+0x1E) once passed (taking the 0/360 wrap into account), wraps
 * into 0..359 and applies it with snd_SetSoundVolPan (volume -2 = unchanged). Returns 1 when the target is reached.
 * Field names are authored. */

int32_t snd_PanSweepEventProc(void *event)
{
    typedef struct SfPanSweepEvent {
        uint8_t opaque_00[8];
        uint8_t *bank_08;
        int32_t sound_0c;
        uint8_t opaque_10[8];
        int16_t step_18;
        uint8_t opaque_1a[4];
        int16_t target_1e;
    } SfPanSweepEvent;
    SfPanSweepEvent *ev = (SfPanSweepEvent *)event;

    extern int32_t snd_IsSoundPlaying(uint8_t *bank, int32_t sound);

    extern void snd_SetSoundVolPan(uint8_t *bank, int32_t sound, int32_t volume, int32_t pan);
    uint8_t *tone;
    int16_t pan;
    int16_t target;

    tone = (uint8_t *)(uintptr_t)*(SfAddress *)(ev->bank_08 + 0x20) + ev->sound_0c * 36;
    if (!snd_IsSoundPlaying(ev->bank_08, ev->sound_0c)) {
        *(int16_t *)(tone + 0x14) = ev->target_1e;
        return 1;
    }
    pan = (*(int16_t *)(tone + 0x14) * 100 + ev->step_18) / 100;
    if (pan >= 360 && ev->target_1e < *(int16_t *)(tone + 0x14))
        target = ev->target_1e + 360;
    else if (pan < 0 && ev->target_1e > *(int16_t *)(tone + 0x14))
        target = ev->target_1e - 360;
    else
        target = ev->target_1e;
    if ((ev->step_18 > 0 && pan > target && *(int16_t *)(tone + 0x14) < target) ||
        (ev->step_18 < 0 && pan < target && target < *(int16_t *)(tone + 0x14))) {
        pan = ev->target_1e;
    } else if (pan < 0) {
        pan += 360;
    } else if (pan >= 360) {
        pan -= 360;
    }
    snd_SetSoundVolPan(ev->bank_08, ev->sound_0c, -2, pan);
    return pan == ev->target_1e;
}