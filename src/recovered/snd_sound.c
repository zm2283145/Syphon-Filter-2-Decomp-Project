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
