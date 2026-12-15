#include "sf/recovered.h"

void snd_PlayXA_LL(uint8_t mode, uint32_t sector)
{
    extern int16_t sf_xa_half_8011F3AC;
    extern uint32_t sf_xa_word_8011F3A4;
    extern uint32_t sf_xa_playing_word;
    extern uint32_t done_lag;
    uint8_t position[4];
    snd_CDLongToPos(sector, position);
    sf_xa_half_8011F3AC = 0;
    CdControlF(mode, position);
    sf_xa_word_8011F3A4 = 0;
    sf_xa_playing_word = 1;
    done_lag = 0;
}

/* snd_SetXAStreamMode: GUESSED name (SF3-only 989snd setter before snd_PlaySoundVolPan); 989snd compiler gcc-2.8.1-psx (2.7.2-psx gives the same bytes). */

/* snd_SetXAStreamMode: GUESSED name (SF3-only 989snd setter before snd_PlaySoundVolPan, no SYPHON.MAP counterpart); stores
 * the mode word that snd_XAReadyCallback reads (sf_xa_word_8011F3BC, the name used by the SF2-ported XA sources). */
void snd_SetXAStreamMode(uint32_t mode)
{
    extern uint32_t sf_xa_word_8011F3BC;
    sf_xa_word_8011F3BC = mode;
}

int32_t snd_PlaySoundVolPan(uint8_t *bank, int32_t sound, int32_t vol, int32_t pan)
{
    typedef struct SfVoiceParams {
        int16_t vol_l_00;
        int16_t vol_r_02;
        int16_t mode_04;
        int16_t note_06;
        int16_t pad_08[2];
        int16_t note_0c;
        int16_t fine_0e;
        int32_t vag_10;
        int32_t loop_14;
        uint16_t adsr1_18;
        uint16_t adsr2_1a;
        int32_t priority_1c;
        int32_t zero_20;
        int32_t group_24;
        int32_t pad_28[4];
    } SfVoiceParams;
    extern SfAddress g_sndproc_PlayMIDISoundProc;
    void snd_StopSound(uint8_t *bank, int32_t sound);
    int32_t snd_IsSoundPlaying(uint8_t *bank, int32_t sound);
    int32_t snd_CollectTones(uint8_t *bank, int32_t sound, int32_t note, SfAddress *out);
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    int32_t snd_StartVoiceAllocation(int32_t priority, uint8_t *owner, SfAddress proc);
    void snd_FinishVoiceAllocation(int32_t voice, uint8_t *info, int32_t key_on);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    SfAddress tones[16];
    SfVoiceParams params;
    uint8_t *snd;
    uint8_t *sbank;
    uint8_t *prog;
    uint8_t **tone;
    int32_t i, count, voice, n;
    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return -1;
    snd = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(SfAddress *)(snd + 4) == 0)
        return -1;
    switch (*(int32_t *)snd) {
    case 0:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        return -1;
    case 1:
    case 6:
        break;
    case 2:
        if (*(uint32_t *)(snd + 0x1c))
            snd_StopSound(bank, sound);
        break;
    case 3:
        if (*(uint32_t *)(snd + 0x1c))
            return -1;
        break;
    case 14:
        if (snd[0x0d]) {
            int32_t k;
            i = 0;
            k = snd[0x0d];
            prog = snd;
            do {
                prog += 36;
                if (*(uint32_t *)(prog + 0x1c) == 0)
                    return snd_PlaySoundVolPan(bank, sound + i + 1, vol, pan);
                i++;
            } while (i < k);
        }
        return -1;
    case 4:
    case 5:
        if (g_sndproc_PlayMIDISoundProc == 0)
            return -1;
        if (snd_IsSoundPlaying(bank, sound))
            return -1;
        if (((int32_t (*)(uint8_t *, int32_t, int32_t))(uintptr_t)g_sndproc_PlayMIDISoundProc)(
                (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36, vol, pan) == 1)
            return sound;
        return -1;
    }
    if (*(int32_t *)snd != 14) {
        if (vol == -1) {
            uint8_t *p = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
            p[0x12] = p[0x13];
        } else if (vol != -2)
            ((uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20)))[0x12] = vol;
        if (pan == -1) {
            uint8_t *p = (uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20));
            *(int16_t *)(p + 0x14) = *(int16_t *)(p + 0x16);
        } else if (pan != -2)
            *(int16_t *)((uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20)) + 0x14) = pan;
    }
#define SND ((uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20)))
    sbank = (uint8_t *)(uintptr_t)*(SfAddress *)(SND + 4);
    count = snd_CollectTones(sbank, SND[0x0d], SND[0x0e], tones);
    snd_LockVoiceAllocator(0);
    for (i = 0; i < count; i++) {
        tone = (uint8_t **)&tones[i];
        voice = snd_StartVoiceAllocation((*tone)[0], (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36, (SfAddress)(uintptr_t)&snd_ToneOwnerProc);
        if (voice != -1) {
            n = SND[0x0d];
            (*tone)[0x10] = voice;
            params.vol_l_00 = 0;
            params.vol_r_02 = 0;
            snd_MakeVolumes(*(int16_t *)(sbank + 0x12), SND[0x12], *(int16_t *)(SND + 0x14), ((uint8_t *)((uintptr_t)(n * 8) + (uintptr_t)*(SfAddress *)(sbank + 0x24)))[1], *(int16_t *)((uint8_t *)((uintptr_t)(n * 8) + (uintptr_t)*(SfAddress *)(sbank + 0x24)) + 2),
                            (*tone)[1], *(int16_t *)(*tone + 4), &params.vol_l_00);
            params.mode_04 = 16;
            params.note_06 = SND[0x0e];
            params.note_0c = (SND[0x0e] << 8) | SND[0x10];
            params.fine_0e = ((*tone)[2] << 8) | (*tone)[3];
            params.vag_10 = *(int32_t *)(*tone + 0x14);
            params.adsr1_18 = *(uint16_t *)(*tone + 0x0a);
            params.adsr2_1a = *(uint16_t *)(*tone + 0x0c);
            params.priority_1c = (*tone)[0];
            params.zero_20 = 0;
            params.group_24 = SND[0x18];
            params.loop_14 = *(uint16_t *)(*tone + 0x0e) & 1;
            snd_FinishVoiceAllocation(voice, (uint8_t *)&params, 1);
            *(uint32_t *)(SND + 0x1c) |= 1 << voice;
        }
    }
    snd_UnlockVoiceAllocator();
    if (*(uint32_t *)((uint8_t *)((uintptr_t)(sound * 36) + (uintptr_t)*(SfAddress *)(bank + 0x20)) + 0x1c))
        return sound;
    return -1;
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

/* snd_IsSoundPlaying (SYPHON.MAP name by position, SF2 SYPHON.MAP 0x800F84A4 with the same size; 989snd, gcc-2.8.1-psx) */

/* snd_IsSoundPlaying (SYPHON.MAP name by position: SF2 SYPHON.MAP 0x800F84A4, same 288-byte size, between
 * snd_StopSound and snd_IsSoundALooper, reads g_sndproc_GetRealMIDIStream). Tone types 1-3: the tone's voice
 * handle; type 4: the playing flag (bit 2 of byte +6) of the tone's real MIDI stream; type 5: whether any MIDI block
 * of the multi-MIDI sound is playing. Struct names are authored. */
int32_t snd_IsSoundPlaying(uint8_t *bank, int32_t sound)
{

    typedef struct SfMultiMIDIBlock {
        uint32_t id_00;
        uint8_t opaque_04[3];
        uint8_t count_07;
        uint32_t word_08;
        SfAddress next_0c;
        SfAddress blocks_10[1];
    } SfMultiMIDIBlock;
    extern SfAddress g_sndproc_GetRealMIDIStream;
    SfMultiMIDIBlock *multi;
    uint8_t *tone;
    uint8_t *stream;
    int32_t i;

    if (bank == 0 || sound >= *(int16_t *)(bank + 0x18) || sound < 0)
        return 0;
    tone = (uint8_t *)(uintptr_t)*(SfAddress *)(bank + 0x20) + sound * 36;
    if (*(uint32_t *)(tone + 4) == 0)
        return 0;
    switch (*(int32_t *)tone) {
    case 1:
    case 2:
    case 3:
        return *(int32_t *)(tone + 0x1c);
    case 4:
        if (g_sndproc_GetRealMIDIStream) {
            stream = ((uint8_t *(*)(uint8_t *))(uintptr_t)g_sndproc_GetRealMIDIStream)(tone);
            if (stream)
                return stream[6] & 4;
        }
        break;
    case 5:
        multi = (SfMultiMIDIBlock *)(uintptr_t)*(SfAddress *)(tone + 0x1c);
        if (!multi)
            return 0;
        for (i = 0; i < multi->count_07; i++) {
            if (((uint8_t *)(uintptr_t)multi->blocks_10[i])[6] & 4)
                return 1;
        }
        break;
    }
    return 0;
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

/* Adapted from the SF3 project's MIT-licensed matching C, then rebuilt
 * independently against the SF2 NTSC-U retail executable. */
void snd_ToneOwnerProc(uint32_t tone, uint8_t *owner, int32_t event)
{
    if (event < 5) {
        if (event > 0)
            *(uint32_t *)(owner + 0x1c) &= ~(1u << tone);
    }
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

/* Adapted from the SF3 project's MIT-licensed matching C. */
int32_t snd_RegisterXABlockWithLoc(uint8_t *state, SfAddress block)
{
    int32_t result;
    *(SfAddress *)(state + 0x84) = block;
    __asm__ volatile ("" : : : "memory");
    result = -7;
    if (block) {
        result = 0;
    }
    return result;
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

int32_t snd_StartSoundSystem(int32_t mode)
{
    extern int32_t gTickMode;
    extern int32_t gTickRate;
    extern int32_t gMicsPerTick;
    extern uint32_t gLockMasterTick;
    void StoreMyGP(void);
    void snd_SRAMInitMalloc(void);
    void snd_InitEventEngine(void);
    void SpuInit(void);
    int32_t previous = gTickMode;
    int32_t rate, result;
    if (previous != -1)
        return -5;
    StoreMyGP();
    snd_SRAMInitMalloc();
    snd_InitLoader();
    snd_InitVoiceAllocator();
    snd_InitEventEngine();
    SpuInit();
    gTickMode = mode;
    rate = snd_GetTickRate();
    gTickRate = rate;
    gMicsPerTick = 100000000 / (rate * 999 / 10);
    result = snd_InstallSoundTick();
    if (result != 0) {
        gTickMode = previous;
        return result;
    }
    snd_SetPlaybackMode(0);
    snd_SetMasterVolume(0, 127);
    snd_SetMasterVolume(1, 127);
    snd_SetMasterVolume(2, 127);
    snd_SetMasterVolume(3, 127);
    gLockMasterTick = 0;
    return 0;
}

int32_t snd_InstallSoundTick(void)
{
    extern int32_t gTickMode;
    extern int32_t gTimerEventDescriptor;
    void EnterCriticalSection(void);
    void ExitCriticalSection(void);
    int32_t OpenEvent(uint32_t desc, int32_t spec, int32_t mode, SfAddress handler);
    int32_t EnableEvent(int32_t event);
    int32_t SetRCnt(uint32_t spec, uint16_t target, int32_t mode);
    int32_t ResetRCnt(uint32_t spec);
    int32_t StartRCnt(uint32_t spec);
    extern uint8_t snd_SoundTickHandler[];
    uint32_t counter = 0xf2000003;
    if (gTickMode == 0)
        counter = 0xf2000002;
    EnterCriticalSection();
    gTimerEventDescriptor = OpenEvent(counter, 2, 0x1000, (SfAddress)(uintptr_t)snd_SoundTickHandler);
    if (gTimerEventDescriptor == -1) {
        ExitCriticalSection();
        return -1;
    }
    if (EnableEvent(gTimerEventDescriptor) == 0) {
        ExitCriticalSection();
        return -2;
    }
    if (counter == 0xf2000002 && SetRCnt(0xf2000002, 0x89d0, 0x1000) == 0) {
        ExitCriticalSection();
        return -3;
    }
    ExitCriticalSection();
    if (counter == 0xf2000002) {
        ResetRCnt(0xf2000002);
        StartRCnt(0xf2000002);
    }
    return 0;
}

int32_t snd_GetTickRate(void)
{
    extern int32_t gTickMode;
    switch (gTickMode) {
    case 0:
        return 120;
    case 1:
        return 60;
    case 2:
        return 50;
    }
    return 0;
}

/* US 800FAF08, inferred name (no prototype MAP entry). Port of SF3
 * claude/sf3-match-main sf_func_800FD278 (fb15a71).
 * Direction zero takes the shorter arc. A stopped sound remembers the
 * target pan; a playing sound gets a sweep or an immediate pan change. */
void snd_StartPanSweep(uint8_t *bank, int16_t sound, int16_t pan, int16_t direction,
                       int16_t duration, int16_t mode)
{
    enum { PAN_SWEEP = 2, RETARGET = 3, SCALE_BY_ARC = 4, KEEP_VOLUME = -2 };
    typedef struct {
        int32_t type;
        uint8_t unknown_04[16];
        int16_t pan;
        uint8_t unknown_16[14];
    } SoundTone;
    typedef struct {
        uint8_t unknown_00[0x18];
        int16_t soundCount;
        uint8_t unknown_1a[6];
        SoundTone *tones;
    } SoundBank;
    typedef struct SfSndEvent {
        uint8_t opaque_00[8];
        uint8_t *bank_08;
        int32_t sound_0c;
        uint8_t opaque_10[4];
        int16_t type_14;
        int16_t count_16;
        int16_t step_18;
        int16_t reload_1a;
        int16_t slow_1c;
        int16_t target_1e;
        SfAddress proc_20;
    } SfSndEvent;
    
    int abs(int);
    extern int32_t snd_IsSoundPlaying(uint8_t *bank, int32_t sound);
    extern void snd_SetSoundVolPan(uint8_t *bank, int32_t sound, int32_t volume, int32_t pan);
    extern SfSndEvent *snd_FindMatchingEvent(uint8_t *bank, int32_t sound, int32_t type);
    extern void snd_RemoveEvent(SfSndEvent *ev);
    extern void snd_UnlockEventProcessing(void);
    extern SfSndEvent *snd_GetFreeEvent(void);
    extern void snd_StartEvent(SfSndEvent *ev);
    extern int32_t snd_PanSweepEventProc(SfSndEvent *ev);
    SoundTone *tone;
    int32_t delta;
    int32_t shortestArc;
    int32_t targetDelta;
    int16_t steps;
    SfSndEvent *ev;

    shortestArc = 0;
    if (bank == 0)
        return;
    if (sound >= ((SoundBank *)bank)->soundCount)
        return;
    if (sound < 0)
        return;
    tone = &((SoundBank *)bank)->tones[sound];
    if (tone->type == 14)
        return;
    if (!snd_IsSoundPlaying(bank, sound)) {
        tone->pan = pan;
        return;
    }
    delta = pan - tone->pan;
    if (direction == 0) {
        shortestArc = 1;
        direction = 1;
    }
    if (direction > 0 && delta < 0)
        delta += 360;
    if (direction < 0 && delta > 0)
        delta -= 360;
    if (shortestArc && abs(delta) > 180) {
        direction = -direction;
        delta -= 360;
    }
    if (mode == SCALE_BY_ARC)
        duration = (duration * abs(delta)) / 180;
    ev = snd_FindMatchingEvent(bank, sound, PAN_SWEEP);
    if (duration == 0) {
        snd_RemoveEvent(ev);
        snd_UnlockEventProcessing();
        snd_SetSoundVolPan(bank, sound, KEEP_VOLUME, pan);
        return;
    }
    if (delta == 0) {
        snd_RemoveEvent(ev);
        snd_UnlockEventProcessing();
        return;
    }
    if (mode == RETARGET && ev) {
        targetDelta = pan - ev->target_1e;
        if (direction > 0 && targetDelta < 0)
            targetDelta += 360;
        if (direction < 0 && targetDelta > 0)
            targetDelta -= 360;
        if (targetDelta == 0) {
            snd_RemoveEvent(ev);
            snd_SetSoundVolPan(bank, sound, KEEP_VOLUME, pan);
            return;
        }
        duration = abs((delta * duration) / targetDelta);
        if (duration <= 0)
            duration = 1;
    }
    if (ev == 0) {
        ev = snd_GetFreeEvent();
        if (ev == 0) {
            snd_SetSoundVolPan(bank, sound, KEEP_VOLUME, pan);
            return;
        }
    }
    if (duration > abs(delta)) {
        ev->slow_1c = 1;
        steps = abs(duration / delta);
        ev->count_16 = steps;
        ev->reload_1a = steps;
        if (delta < 0)
            ev->step_18 = -1;
        else
            ev->step_18 = 1;
    } else {
        ev->slow_1c = 0;
        ev->reload_1a = 0;
        ev->step_18 = (delta * 100) / duration;
    }
    ev->sound_0c = sound;
    ev->proc_20 = (SfAddress)(uintptr_t)snd_PanSweepEventProc;
    ev->target_1e = pan;
    ev->bank_08 = bank;
    ev->type_14 = PAN_SWEEP;
    snd_StartEvent(ev);
}
