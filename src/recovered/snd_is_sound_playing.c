#include "sf/recovered.h"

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