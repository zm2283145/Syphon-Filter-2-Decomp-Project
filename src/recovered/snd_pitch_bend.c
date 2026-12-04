#include "sf/recovered.h"

/* snd_PitchBend (SYPHON.MAP name by position, SF2 SYPHON.MAP 0x800FC458 with the same size and calls; 989snd, gcc-2.8.1-psx) */

/* snd_PitchBend (SYPHON.MAP name by position: SF2 SYPHON.MAP 0x800FC458, same 476-byte size and calls -
 * snd_LockVoiceAllocator, snd_GetVoiceStatusPtr, SpuSetVoiceNote, snd_UnlockVoiceAllocator). MIDI pitch-bend event:
 * stores the 14-bit bend of the stream's current channel (+0x84 + channel*2) and retunes every active voice of that
 * stream/channel: centre (8192) plays the plain note, below centre bends down by the tone's down range (+8) in
 * 1/8192 steps, above by the up range (+9) in 1/8064 steps; the value passed is note << 8 | fine. Field names are
 * authored. */

void snd_PitchBend(uint8_t *stream)
{
    int32_t snd_LockVoiceAllocator(int32_t needs);

    void snd_UnlockVoiceAllocator(void);

    extern void SpuSetVoiceNote(int32_t voice, uint16_t note);

    typedef struct SfMIDIStreamBend {
        uint8_t opaque_00[0x84];
        int16_t bend_84[16];
    } SfMIDIStreamBend;
    uint8_t *data;
    uint8_t *vs;
    uint8_t *tone;
    int32_t channel;
    int32_t i;
    int32_t b;
    int32_t frac;
    uint16_t note;

    channel = stream[7] & 0xF;
    data = *(uint8_t **)(stream + 0x1C);
    ((SfMIDIStreamBend *)stream)->bend_84[channel] = (data[0] & 0x7F) | ((data[1] & 0x7F) << 7);
    snd_LockVoiceAllocator(0);
    for (i = 0; i < 24; i++) {
        vs = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(i);
        if (*(int32_t *)vs == 1 && *(uint8_t **)(vs + 0x40) == stream && *(int16_t *)(vs + 0x10) == channel) {
            note = *(uint16_t *)(vs + 0x12);
            b = ((SfMIDIStreamBend *)stream)->bend_84[channel];
            tone = *(uint8_t **)(vs + 0x34);
            if (b == 8192) {
                note = note << 8;
            } else {
                b -= 8192;
                if (b < 0) {
                    int32_t pd = tone[8] * b;

                    b = pd / 8192;
                    frac = ((pd % 8192) * 127) / 8192 + 128;
                    b += note;
                    if (frac < 128)
                        b--;
                    else
                        frac = 0;
                } else {
                    int32_t pu = tone[9] * b;

                    b = pu / 8064;
                    frac = (pu % 8064) / 63;
                    b += note;
                }
                note = (b << 8) | frac;
            }
            SpuSetVoiceNote(i, note);        }
    }
    snd_UnlockVoiceAllocator();
}