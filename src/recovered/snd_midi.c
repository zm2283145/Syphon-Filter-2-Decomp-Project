#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), MIDI streams. Names from SYPHON.MAP. */

void snd_StopMIDISound(uint8_t *handle)
{
    uint8_t *snd_GetRealMIDIStream(uint8_t *handle);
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

uint8_t *snd_GetRealMIDIStream(uint8_t *handle)
{
    typedef struct SfMIDIBlockHeader {
        uint32_t id_00;
        uint8_t pad_04[3];
        uint8_t count_07;
        uint32_t word_08[2];
        SfAddress stream_10[1];
    } SfMIDIBlockHeader;
    SfMIDIBlockHeader *block = (SfMIDIBlockHeader *)(uintptr_t)*(SfAddress *)(handle + 0x1c);
    if (block == 0)
        return 0;
    if (block->id_00 == 0x2044494D) /* "MID " */
        return (uint8_t *)block;
    if (block->count_07 - 1 < handle[0x19])
        return 0;
    return (uint8_t *)(uintptr_t)block->stream_10[handle[0x19]];
}

void snd_InsertMIDI(uint8_t *stream)
{
    extern SfAddress gMIDIPlayList;
    uint8_t *head = (uint8_t *)(uintptr_t)gMIDIPlayList;
    uint8_t *walk;
    *(SfAddress *)(stream + 0xa4) = 0;
    if (head == 0) {
        gMIDIPlayList = (SfAddress)(uintptr_t)stream;
    } else {
        for (walk = head; *(SfAddress *)(walk + 0xa4); walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0xa4))
            ;
        *(SfAddress *)(walk + 0xa4) = (SfAddress)(uintptr_t)stream;
    }
}

int16_t snd_MIDITo360Pan(uint8_t pan)
{
    if (pan < 64)
        return pan * 90 / 64 + 270;
    return (pan - 64) * 90 / 63;
}

void snd_MIDIFunctionsNeeded(void)
{
    extern uint32_t gLockMasterTick;
    extern SfAddress g_sndproc_MIDITickProc;
    extern SfAddress g_sndproc_PlayMIDISoundProc;
    extern SfAddress g_sndproc_GetRealMIDIStream;
    extern SfAddress g_sndproc_StopMIDISound;
    extern SfAddress g_sndproc_StopMIDI;
    extern SfAddress g_sndproc_PauseAllMIDIStreams;
    extern SfAddress g_sndproc_UnpauseAllMIDIStreams;
    extern SfAddress g_sndproc_SetMIDIStreamVolumePan;
    extern SfAddress gMIDIPlayList;
    void snd_ProcessMIDITick(void);
    uint8_t *snd_GetRealMIDIStream(uint8_t *handle);
    void snd_StopMIDISound(uint8_t *handle);
    void snd_PlayMIDISound(void);
    void snd_StopMIDI(uint8_t *stream);
    void snd_SetMIDIStreamVolumePan(void);
    gLockMasterTick = 1;
    g_sndproc_MIDITickProc = (SfAddress)(uintptr_t)snd_ProcessMIDITick;
    g_sndproc_PlayMIDISoundProc = (SfAddress)(uintptr_t)snd_PlayMIDISound;
    g_sndproc_GetRealMIDIStream = (SfAddress)(uintptr_t)snd_GetRealMIDIStream;
    g_sndproc_StopMIDISound = (SfAddress)(uintptr_t)snd_StopMIDISound;
    g_sndproc_StopMIDI = (SfAddress)(uintptr_t)snd_StopMIDI;
    g_sndproc_PauseAllMIDIStreams = (SfAddress)(uintptr_t)snd_PauseAllMIDIStreams;
    g_sndproc_UnpauseAllMIDIStreams = (SfAddress)(uintptr_t)snd_UnpauseAllMIDIStreams;
    gMIDIPlayList = 0;
    g_sndproc_SetMIDIStreamVolumePan = (SfAddress)(uintptr_t)snd_SetMIDIStreamVolumePan;
    gLockMasterTick = 0;
}
