#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), sound effect control. Names from SYPHON.MAP. */

void snd_SetSoundPitch(uint32_t handle, uint32_t bank, int32_t pitch)
{
    void snd_SetSoundNoteFine(uint32_t handle, uint32_t bank, int32_t note, int32_t fine);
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
