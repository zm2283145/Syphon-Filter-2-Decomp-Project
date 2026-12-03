#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), MIDI streams. Names from SYPHON.MAP. */

void snd_StopMIDISound(uint32_t handle)
{
    uint8_t *snd_GetRealMIDIStream(uint32_t handle);
    void snd_StopMIDI(uint8_t *stream);
    uint8_t *stream = snd_GetRealMIDIStream(handle);
    if (stream)
        snd_StopMIDI(stream);
}

void snd_SetMIDIRegister(int32_t reg, int16_t value)
{
    extern int8_t gMIDIRegister[];
    if (value > 127)
        value = 127;
    if (value < 0)
        value = 0;
    gMIDIRegister[reg] = value;
}
