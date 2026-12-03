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
