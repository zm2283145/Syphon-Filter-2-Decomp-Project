#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), voice completion. Names from SYPHON.MAP. */

void snd_VoiceIsDone(int32_t voice)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x24];
        uint32_t word_28;
        uint8_t opaque_2c[0x14];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 gChannelStatus[];
    extern uint32_t gKeyedOffVoices;
    if (gChannelStatus[voice].word_28 != 127)
        gChannelStatus[voice].status_00 = 0;
    if (gChannelStatus[voice].owner_proc_44)
        ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)gChannelStatus[voice].owner_proc_44)(voice, gChannelStatus[voice].owner_40, 2);
    gKeyedOffVoices &= ~(1 << voice);
}
