#include "sf/recovered.h"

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

int32_t snd_IsSoundALooper(uint8_t *bank, int32_t sound)
{
    uint8_t *tone;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return 0;
    tone = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(uint32_t *)(tone + 4) == 0)
        return 0;
    switch (*(int32_t *)tone) {
    case 3:
    case 5:
        return 1;
    case 4:
        return *(int16_t *)(tone + 0x10) == 0;
    }
    return 0;
}

void snd_StopAllSoundsInBank(uint8_t *bank)
{
    typedef struct SfSoundTone36 { uint32_t word[9]; } SfSoundTone36;
    void snd_StopSound(uint8_t *bank, int32_t sound);
    void snd_StopAndFreeVoice(int32_t voice);
    uint8_t *status;
    SfSoundTone36 *owner, *tones;
    int32_t i;
    if (bank) {
        for (i = 0; i < *(int16_t *)(bank + 0x18); i++)
            snd_StopSound(bank, i);
        for (i = 0; i < 24; i++) {
            status = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(i);
            if (*(SfAddress *)(status + 0x44) == (SfAddress)(uintptr_t)snd_ToneOwnerProc) {
                owner = (SfSoundTone36 *)(uintptr_t)*(SfAddress *)(status + 0x40);
                tones = (SfSoundTone36 *)(uintptr_t)*(SfAddress *)(bank + 0x20);
                if (owner >= tones && &tones[*(int16_t *)(bank + 0x18) - 1] >= owner)
                    snd_StopAndFreeVoice(i);
            }
        }
    }
}

int32_t snd_GetSoundVol(uint8_t *bank, int32_t sound, int32_t which)
{
    typedef struct SfSoundTone36 {
        uint32_t type_00;
        uint8_t opaque_04[0x0e];
        uint8_t volume_12;
        uint8_t volume_13;
        uint8_t opaque_14[0x10];
    } SfSoundTone36;
    SfSoundTone36 *first, *tone;
    uint8_t *base;

    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return -1;
    base = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20);
    first = (SfSoundTone36 *)((uintptr_t)(sound * 36) + (uintptr_t)base);
    if (first->type_00 == 14) {
        tone = &((SfSoundTone36 *)base)[sound + 1];
        which = -1;
    } else tone = first;
    if (which == -1)
        return tone->volume_13;
    return tone->volume_12;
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

int32_t snd_CollectTones(uint8_t *bank, int32_t sound, int32_t note, SfAddress *out)
{
    typedef struct SfTone24 {
        uint8_t opaque_00[6];
        uint8_t low_06;
        uint8_t high_07;
        uint8_t opaque_08[16];
    } SfTone24;
    typedef struct SfProgram8 {
        uint8_t count_00;
        uint8_t opaque_01[3];
        SfTone24 *tones_04;
    } SfProgram8;
    SfProgram8 *program;
    SfTone24 *tone;
    int32_t i, count, found = 0;
    if (sound >= *(int16_t *)(bank + 0x1a))
        return found;
    program = (SfProgram8 *)(uintptr_t)(sound * 8 + *(uint32_t *)(bank + 0x24));
    count = program->count_00;
    tone = program->tones_04;
    for (i = 0; i < count; i++) {
        if (note >= tone[i].low_06 && note <= tone[i].high_07) {
            *out++ = (SfAddress)(uintptr_t)&tone[i];
            found++;
        }
    }
    return found;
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

void snd_StopSound(uint8_t *bank, int32_t sound)
{
    typedef struct SfMultiMIDIBlock {
        uint32_t id_00;
        uint8_t opaque_04[3];
        uint8_t count_07;
        uint32_t word_08;
        SfAddress next_0c;
        SfAddress blocks_10[1];
    } SfMultiMIDIBlock;
    extern SfAddress g_sndproc_StopMIDISound;
    extern SfAddress g_sndproc_StopMIDI;
    void snd_RemoveAllEventsForSound(uint32_t handle, uint32_t sound);
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_KeyOffVoices(uint32_t voices);
    SfMultiMIDIBlock *multi;
    uint8_t *tone;
    int32_t i;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return;
    tone = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(uint32_t *)(tone + 4) == 0)
        return;
    snd_RemoveAllEventsForSound((uint32_t)(uintptr_t)bank, sound);
    switch (*(int32_t *)tone) {
    case 1:
    case 2:
    case 3:
        if (*(SfAddress *)(tone + 0x1c)) {
            snd_LockVoiceAllocator(0);
            snd_KeyOffVoices(*(SfAddress *)(tone + 0x1c));
            snd_UnlockVoiceAllocator();
        }
        break;
    case 4:
        if (g_sndproc_StopMIDISound)
            ((void (*)(uint8_t *))(uintptr_t)g_sndproc_StopMIDISound)((uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36);
        break;
    case 5:
        if (g_sndproc_StopMIDI) {
            multi = (SfMultiMIDIBlock *)(uintptr_t)*(SfAddress *)(tone + 0x1c);
            if (multi) {
                for (i = 0; i < multi->count_07; i++)
                    ((void (*)(uint8_t *))(uintptr_t)g_sndproc_StopMIDI)((uint8_t *)(uintptr_t)multi->blocks_10[i]);
            }
        }
        break;
    }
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

void snd_SetSoundVolPan(uint8_t *bank, int32_t sound, int32_t vol, int32_t pan)
{
    extern SfAddress g_sndproc_GetRealMIDIStream;
    extern SfAddress g_sndproc_SetMIDIStreamVolumePan;
    int32_t snd_IsSoundPlaying(uint8_t *bank, int32_t sound);
    int32_t snd_CollectTones(uint8_t *bank, int32_t sound, int32_t note, SfAddress *out);
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    SfAddress tones[16];
    int16_t level[2];
    uint8_t *snd;
    uint8_t *sbank;
    uint8_t *voice;
    uint8_t *prog;
    uint8_t **tone;
    uint8_t *stream;
    int32_t i, count;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return;
    snd = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(SfAddress *)(snd + 4) == 0)
        return;
    if (*(int32_t *)snd == 14)
        return;
    if (vol == -1)
        snd[0x12] = snd[0x13];
    else if (vol != -2)
        snd[0x12] = vol;
    if (pan == -1) {
        uint8_t *p = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
        *(int16_t *)(p + 0x14) = *(int16_t *)(p + 0x16);
    } else if (pan != -2)
        *(int16_t *)((uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20)) + 0x14) = pan;
    if (!snd_IsSoundPlaying(bank, sound))
        return;
    switch (*(int32_t *)snd) {
    case 1:
    case 2:
    case 3:
        sbank = (uint8_t *)(uintptr_t)*(SfAddress *)(snd + 4);
        {
            uint8_t *again = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
            count = snd_CollectTones(sbank, again[0x0d], again[0x0e], tones);
        }
        snd_LockVoiceAllocator(0);
        for (i = 0; i < count; i++) {
            tone = (uint8_t **)&tones[i];
            if (*(uint32_t *)(snd + 0x1c) & (1 << (*tone)[0x10])) {
                voice = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr((*tone)[0x10]);
                prog = (uint8_t *)((uintptr_t)(snd[0x0d] * 8) + (uintptr_t)*(SfAddress *)(sbank + 0x24));
                snd_MakeVolumes(*(int16_t *)(sbank + 0x12), snd[0x12], *(int16_t *)(snd + 0x14), prog[1], *(int16_t *)(prog + 2),
                                (*tone)[1], *(int16_t *)(*tone + 4), (int16_t *)(voice + 12));
                level[0] = snd_AdjustVolToGroup(*(int16_t *)(voice + 12), snd[0x18]);
                level[1] = snd_AdjustVolToGroup(*(int16_t *)(voice + 14), snd[0x18]);
                SpuSetVoiceVolume((*tone)[0x10], level[0], level[1]);
            }
        }
        snd_UnlockVoiceAllocator();
        break;
    case 4:
        if (g_sndproc_GetRealMIDIStream && g_sndproc_SetMIDIStreamVolumePan)
            ((void (*)(int32_t, int32_t, int32_t))(uintptr_t)g_sndproc_SetMIDIStreamVolumePan)(
                ((int32_t (*)(uint8_t *))(uintptr_t)g_sndproc_GetRealMIDIStream)(snd), snd[0x12], *(int16_t *)(snd + 0x14));
        break;
    case 5:
        if (g_sndproc_SetMIDIStreamVolumePan) {
            stream = (uint8_t *)(uintptr_t)*(SfAddress *)(snd + 0x1c);
            for (i = 0; i < stream[7]; i++)
                ((void (*)(int32_t, int32_t, int32_t))(uintptr_t)g_sndproc_SetMIDIStreamVolumePan)(
                    ((int32_t *)(stream + 0x10))[i], snd[0x12], *(int16_t *)(snd + 0x14));
        }
        break;
    }
}
