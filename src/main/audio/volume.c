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

void snd_SetSoundNoteFine(uint8_t *bank, int32_t sound, int32_t note, int32_t fine)
{
    int32_t snd_CollectTones(uint8_t *bank, int32_t sound, int32_t note, SfAddress *out);
    int32_t snd_GetSoundPitch(uint8_t *bank, int32_t sound, int32_t which);
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void SpuSetVoiceNote(int32_t voice, uint16_t note);
    SfAddress tones[18];
    uint8_t *snd;
    int32_t i, pitch, count, value, bend, scaled, type;
    uint16_t n;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return;
    snd = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(SfAddress *)(snd + 4) == 0)
        return;
    type = *(int32_t *)snd;
    if (type >= 4)
        return;
    if (type <= 0)
        return;
    if (note == -1)
        snd[0x0e] = snd[0x0f];
    else if (note != -2)
        snd[0x0e] = note;
    if (fine == -1) {
        uint8_t *p = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
        p[0x10] = p[0x11];
    } else if (fine != -2)
        ((uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20)))[0x10] = fine;
    if (*(uint32_t *)(snd + 0x1c) == 0)
        return;
    {
        uint8_t *again = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
        count = snd_CollectTones((uint8_t *)(uintptr_t)*(SfAddress *)(again + 4), again[0x0d], again[0x0e], tones);
    }
    pitch = snd_GetSoundPitch(bank, sound, -2);
    snd_LockVoiceAllocator(0);
    for (i = 0; i < count; i++) {
        if (*(uint32_t *)(snd + 0x1c) & (1 << ((uint8_t *)(uintptr_t)tones[i])[0x10])) {
            bend = *(int16_t *)(snd + 0x1a);
            if (bend < 0) {
                scaled = bend * 127;
                value = pitch + ((uint8_t *)(uintptr_t)tones[i])[8] * scaled / 32768;
            } else {
                scaled = bend * 127;
                value = pitch + ((uint8_t *)(uintptr_t)tones[i])[9] * scaled / 32767;
            }
            n = ((value / 127) << 8) | (value % 127);
            *(int16_t *)((uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(((uint8_t *)(uintptr_t)tones[i])[0x10]) + 0x18) = n;
            SpuSetVoiceNote(((uint8_t *)(uintptr_t)tones[i])[0x10], n);
        }
    }
    snd_UnlockVoiceAllocator();
}

/* 989 Studios sound driver (989snd), sound effect control. Names from SYPHON.MAP. */
void snd_SetSoundPitch(uint8_t *handle, int32_t bank, int32_t pitch)
{
    void snd_SetSoundNoteFine(uint8_t *bank, int32_t sound, int32_t note, int32_t fine);
    if (handle) {
        if (pitch == -1)
            snd_SetSoundNoteFine(handle, bank, -1, -1);
        else
            snd_SetSoundNoteFine(handle, bank, pitch / 127, pitch % 127);
    }
}

int32_t snd_GetSoundNote(uint8_t *bank, int32_t sound, int32_t which)
{
    typedef struct SfSoundTone36 {
        int32_t type_00;
        uint8_t opaque_04[0x0a];
        uint8_t note_0e;
        uint8_t note_0f;
        uint8_t fine_10;
        uint8_t fine_11;
        uint8_t opaque_12[0x12];
    } SfSoundTone36;
    SfSoundTone36 *first, *tone;
    uint8_t *base;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return -1;
    base = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20);
    first = (SfSoundTone36 *)((uintptr_t)(sound * 36) + (uintptr_t)base);
    if (first->type_00 == 4 || first->type_00 == 5)
        return -1;
    if (first->type_00 == 14) {
        tone = &((SfSoundTone36 *)base)[sound + 1];
        which = -1;
    } else tone = first;
    if (which == -1)
        return tone->note_0f;
    return tone->note_0e;
}

int32_t snd_GetSoundPitch(uint8_t *bank, int32_t sound, int32_t which)
{
    typedef struct SfSoundTone36 {
        int32_t type_00;
        uint8_t opaque_04[0x0a];
        uint8_t note_0e;
        uint8_t note_0f;
        uint8_t fine_10;
        uint8_t fine_11;
        uint8_t opaque_12[0x12];
    } SfSoundTone36;
    SfSoundTone36 *first, *tone;
    uint8_t *base;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return -1;
    base = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20);
    first = (SfSoundTone36 *)((uintptr_t)(sound * 36) + (uintptr_t)base);
    if (first->type_00 == 4 || first->type_00 == 5)
        return -1;
    if (first->type_00 == 14) {
        tone = &((SfSoundTone36 *)base)[sound + 1];
        which = -1;
    } else tone = first;
    if (which == -1)
        return tone->note_0f * 127 + tone->fine_11;
    return tone->note_0e * 127 + tone->fine_10;
}

void snd_SetSoundPitchBend(uint8_t *bank, int32_t sound, int16_t bend)
{
    int32_t snd_CollectTones(uint8_t *bank, int32_t sound, int32_t note, SfAddress *out);
    int32_t snd_GetSoundPitch(uint8_t *bank, int32_t sound, int32_t which);
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void SpuSetVoiceNote(int32_t voice, uint16_t note);
    SfAddress tones[18];
    uint8_t *snd;
    int32_t i, count, pitch, scaled, value, b;
    uint16_t note;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return;
    if ((uint32_t)(*(int32_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20)) - 4) < 2)
        return;
    snd = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
    if (*(SfAddress *)(snd + 4) == 0)
        return;
    if (*(int16_t *)(snd + 0x1a) == bend)
        return;
    *(int16_t *)(snd + 0x1a) = bend;
    if (*(uint32_t *)(snd + 0x1c) == 0)
        return;
    {
        uint8_t *again = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
        count = snd_CollectTones((uint8_t *)(uintptr_t)*(SfAddress *)(again + 4), again[0x0d], again[0x0e], tones);
    }
    pitch = snd_GetSoundPitch(bank, sound, -2);
    snd_LockVoiceAllocator(0);
    for (i = 0; i < count; i++) {
        b = bend;
        scaled = b * 127;
        if (*(uint32_t *)(snd + 0x1c) & (1 << ((uint8_t *)(uintptr_t)tones[i])[0x10])) {
            if (b < 0)
                value = pitch + ((uint8_t *)(uintptr_t)tones[i])[8] * scaled / 32768;
            else
                value = pitch + ((uint8_t *)(uintptr_t)tones[i])[9] * scaled / 32767;
            note = ((value / 127) << 8) | (value % 127);
            *(int16_t *)((uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(((uint8_t *)(uintptr_t)tones[i])[0x10]) + 0x18) = note;
            SpuSetVoiceNote(((uint8_t *)(uintptr_t)tones[i])[0x10], note);
        }
    }
    snd_UnlockVoiceAllocator();
}

void snd_SetMasterVolume(int32_t group, int32_t volume)
{
    extern int32_t gMasterVol[];
    extern int32_t gCurrentXAVolGroup;
    extern int32_t gCurrentXAVol;
    extern int32_t gCurrentXAPan;
    void snd_AdjustAllChannelsMasterVolume(int32_t volume, int32_t group);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    void SpuSetCommonMasterVolume(int16_t left, int16_t right);
    int16_t level[2];
    if (volume > 127)
        volume = 127;
    if (volume < 0)
        volume = 0;
    if (group != 3) {
        gMasterVol[group] = volume;
        snd_AdjustAllChannelsMasterVolume(volume, group);
        if (group == gCurrentXAVolGroup) {
            snd_MakeVolumes(127, gCurrentXAVol, gCurrentXAPan, 127, 0, 127, 0, level);
            level[0] = snd_AdjustVolToGroup(level[0], group) * 2;
            level[1] = snd_AdjustVolToGroup(level[1], group) * 2;
            SpuSetCommonCDVolume(level[0], level[1]);
        }
    } else {
        SpuSetCommonMasterVolume(volume * 129, volume * 129);
    }
}

/* 989 Studios sound driver (989snd), system setup. Names from SYPHON.MAP. */
void snd_SetPlaybackMode(int32_t mode)
{
    extern int16_t gStereoOrMono;
    int32_t CdMix(uint8_t *volume);
    uint8_t volume[4];
    gStereoOrMono = mode;
    if (mode == 0) {
        volume[0] = 0x7f;
        volume[2] = 0x7f;
        volume[1] = 0;
        volume[3] = 0;
    } else {
        volume[0] = 0x40;
        volume[2] = 0x40;
        volume[1] = 0x40;
        volume[3] = 0x40;
    }
    CdMix(volume);
}

void snd_MakeVolumes(int32_t bank_volume, int32_t volume, int32_t pan,
                     int32_t program_volume, int32_t program_pan,
                     int32_t tone_volume, int32_t tone_pan, int16_t *out)
{
    extern int16_t gStereoOrMono;
    extern const int16_t sndPanCoefficients[180][2];
    register int32_t amplitude __asm__("$8");
    register int16_t *output __asm__("$9");
    register int32_t left __asm__("$6");
    register int32_t right __asm__("$7");
    register int32_t old_right __asm__("$3");
    register int32_t left_abs __asm__("$5");
    register int32_t right_abs __asm__("$4");
    register int32_t polarity __asm__("$2");
    register uintptr_t table_high __asm__("$2");
    register int32_t first_half __asm__("$2");
#define KEEP_INT(n) __asm__("" : "=r"(n) : "0"(n))
#define MIX_PAIR(first_out, second_out, old_sample) do {                     \
    register const int16_t *base __asm__("$2");                              \
    register const int16_t *pair __asm__("$3");                              \
    register int32_t first __asm__("$4");                                     \
    register int32_t second __asm__("$3");                                    \
    register int32_t reciprocal __asm__("$2");                                \
    register int32_t hi_first __asm__("$8");                                  \
    register int32_t hi_second __asm__("$5");                                 \
    register int32_t q __asm__("$2");                                         \
    __asm__("addiu %0,%1,%%lo(sndPanCoefficients)"                             \
            : "=r"(base) : "r"(table_high));                                  \
    {                                                                        \
        register int32_t offset __asm__("$3") = pan * 4;                    \
        KEEP_INT(offset);                                                    \
        pair = (const int16_t *)(offset + (uintptr_t)base);                  \
    }                                                                        \
    KEEP_INT(pair);                                                          \
    __asm__("lh %0,0(%2)\n\tnop\n\tmult %3,%0\n\tmflo %0\n\tlh %1,2(%2)\n\tnop\n\tmult %3,%1\n\tmflo %1" \
            : "=&r"(first), "=r"(second) : "r"(pair), "r"(amplitude));         \
    __asm__("lui %0,0x8002\n\tori %0,%0,9\n\tmult %2,%0\n\tmfhi %1\n\tnop\n\tnop\n\tmult %3,%0" \
            : "=&r"(reciprocal), "=r"(hi_first) : "r"(first), "r"(second));    \
    q = (hi_first + first) >> 13;                                            \
    KEEP_INT(q);                                                             \
    first >>= 31;                                                           \
    (first_out) = q - first;                                                 \
    __asm__("lh %0,0(%2)\n\tmfhi %1" : "=r"(old_sample), "=r"(hi_second)       \
            : "r"(output), "r"(first_out));                                  \
    q = (hi_second + second) >> 13;                                          \
    KEEP_INT(q);                                                             \
    second >>= 31;                                                          \
    (second_out) = q - second;                                               \
} while (0)
    {
        register int32_t scaled __asm__("$3") = volume << 7;
        register int32_t tone __asm__("$2");
        register int32_t reciprocal __asm__("$5");
        register int32_t product __asm__("$2");
        register int32_t quotient __asm__("$3");
        register int32_t program __asm__("$7") = program_volume;
        register int32_t bank __asm__("$4") = bank_volume;
        KEEP_INT(scaled);
        tone = tone_volume;
        KEEP_INT(tone);
        amplitude = scaled + volume;
        __asm__("mult %0,%3\n\tmflo %1\n\tlui %2,0x8102\n\tori %2,%2,0x409"
                : "=r"(amplitude), "=r"(product), "=r"(reciprocal)
                : "r"(tone), "0"(amplitude));
        __asm__("mult %2,%3\n\tmfhi %0\n\taddu %0,%0,%2\n\tsra %0,%0,6\n\tsra %1,%2,31"
                : "=&r"(quotient), "=r"(product) : "1"(product), "r"(reciprocal));
        amplitude = quotient - product;
        __asm__("mult %2,%0\n\tmflo %0\n\tnop\n\tnop\n\tmult %0,%3\n\tmfhi %1"
                : "=r"(program), "=r"(product)
                : "r"(amplitude), "r"(reciprocal), "0"(program));
        product = (product + program) >> 6;
        KEEP_INT(product);
        program >>= 31;
        amplitude = product - program;
        __asm__("mult %2,%0\n\tmflo %0\n\tnop\n\tnop\n\tmult %0,%3"
                : "=r"(bank), "=r"(reciprocal) : "r"(amplitude), "1"(reciprocal), "0"(bank));
        /* In the leaf ABI, out is at 28(sp); its load can overlap the last multiply. */
        __asm__("lw %0,28($sp)\n\tmfhi %1" : "=r"(output), "=r"(product) : "r"(reciprocal));
        product = (product + bank) >> 6;
        KEEP_INT(product);
        bank >>= 31;
        amplitude = product - bank;
    }
    KEEP_INT(output);
    if (amplitude == 0) {
        output[0] = 0;
        output[1] = 0;
        return;
    }
    if (gStereoOrMono == 1) {
        output[0] = amplitude;
        output[1] = amplitude;
        return;
    }
    pan += tone_pan + program_pan;
    if (pan >= 360)
        pan -= 360;
    if (pan < 270)
        pan += 90;
    else
        pan -= 270;

    first_half = pan < 180;
    KEEP_INT(first_half);
    if (first_half) {
        register int32_t first_sample __asm__("$4");
        register int32_t sign_sample __asm__("$2");
        table_high = 0x80120000u;
        MIX_PAIR(left, right, first_sample);
        if (first_sample < 0) {
            sign_sample = output[1];
            KEEP_INT(sign_sample);
            if (sign_sample < 0) {
                left = -left;
                right = -right;
            }
            KEEP_INT(sign_sample);
            if (sign_sample >= 0)
                goto adjust_phase;
        }
        if (output[0] >= 0 && output[1] < 0) {
adjust_phase:
            amplitude = output[0];
            old_right = output[1];
            left_abs = amplitude;
            if (amplitude < 0) {
                left_abs = -left_abs;
                KEEP_INT(left_abs);
            }
            right_abs = old_right;
            if (old_right < 0) {
                right_abs = -right_abs;
                KEEP_INT(right_abs);
            }
            KEEP_INT(right_abs);
            if (right_abs < left_abs) {
                polarity = amplitude / left_abs;
                KEEP_INT(polarity);
            } else {
                polarity = old_right / right_abs;
                KEEP_INT(polarity);
            }
            left *= polarity;
            right *= polarity;
        }
    } else {
        register int32_t first_sample __asm__("$4");
        table_high = 0x80120000u;
        pan -= 180;
        KEEP_INT(pan);
        MIX_PAIR(right, left, first_sample);
        if (first_sample >= 0 && output[1] >= 0) {
            polarity = right < left;
            goto phase_test;
        }
        if (output[0] >= 0)
            goto reverse_right;
        if (output[1] < 0) {
            polarity = left < right;
phase_test:
            if (polarity)
                goto reverse_right;
        }
        left = -left;
        goto save;
reverse_right:
        right = -right;
    }
save:
    output[0] = left;
    output[1] = right;
#undef MIX_PAIR
#undef KEEP_INT
}

int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group)
{
    extern int32_t gMasterVol[];
    int32_t level = volume * gMasterVol[group] / 127;
    int32_t sign = 1;
    if (level < 0)
        sign = -1;
    level = level * level / 16383 * sign;
    return level;
}

void snd_AdjustAllChannelsMasterVolume(int32_t volume, int32_t group)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x08];
        int16_t left_0c;
        int16_t right_0e;
        uint8_t opaque_10[0x20];
        int32_t group_30;
        uint8_t opaque_34[0x14];
    } SfChannelStatus72;
    extern SfChannelStatus72 volume_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if (volume_channels[voice].status_00 == 1 && volume_channels[voice].group_30 == group) {
            SpuSetVoiceVolume(voice,
                snd_AdjustVolToGroup(volume_channels[voice].left_0c, volume_channels[voice].group_30),
                snd_AdjustVolToGroup(volume_channels[voice].right_0e, volume_channels[voice].group_30));
        }
    }
    snd_UnlockVoiceAllocator();
}

int16_t snd_MIDITo360Pan(uint8_t pan)
{
    if (pan < 64)
        return pan * 90 / 64 + 270;
    return (pan - 64) * 90 / 63;
}
