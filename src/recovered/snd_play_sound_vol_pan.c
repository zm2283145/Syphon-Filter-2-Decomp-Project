#include "sf/recovered.h"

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
