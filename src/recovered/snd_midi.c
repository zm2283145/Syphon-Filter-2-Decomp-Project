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
    int32_t snd_PlayMIDISound(uint8_t *sound, int32_t volume, int32_t pan);
    void snd_StopMIDI(uint8_t *stream);
    void snd_SetMIDIStreamVolumePan(uint8_t *stream, uint8_t volume, int16_t pan);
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

void snd_ReleaseDamper(uint8_t *stream)
{
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_KeyOffVoice(int32_t voice);
    uint8_t *status;
    int32_t voice, channel;
    channel = stream[7] & 0x0f;
    *(uint16_t *)(stream + 0x42) &= ~(1 << channel);
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        status = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(voice);
        if (*(int32_t *)status == 1 && *(uint8_t **)(status + 0x40) == stream &&
            *(int16_t *)(status + 0x10) == channel && *(int32_t *)(status + 0x14) == 1)
            snd_KeyOffVoice(voice);
    }
    snd_UnlockVoiceAllocator();
}

int32_t snd_PlayMIDISound(uint8_t *sound, int32_t volume, int32_t pan)
{
    uint8_t *stream = snd_GetRealMIDIStream(sound);
    uint16_t controller;
    if (stream == 0 || *(SfAddress *)(stream + 0x14) == 0)
        return -1;
    if (volume == -1)
        sound[0x12] = sound[0x13];
    else if (volume != -2)
        sound[0x12] = volume;
    if (pan == -1)
        *(uint16_t *)(sound + 0x14) = *(uint16_t *)(sound + 0x16);
    else if (pan != -2)
        *(uint16_t *)(sound + 0x14) = pan;
    stream[0x3c] = sound[0x12];
    *(uint16_t *)(stream + 0x3e) = *(uint16_t *)(sound + 0x14);
    stream[0x3d] = sound[0x18];
    controller = *(uint16_t *)(sound + 0x10);
    *(uint32_t *)(stream + 0x28) = 0;
    *(uint32_t *)(stream + 0x24) = 0;
    *(SfAddress *)(stream + 0x1c) = *(SfAddress *)(stream + 0x18);
    stream[6] |= 5;
    *(uint16_t *)(stream + 0x3a) = controller;
    snd_ResetControllers(stream);
    snd_InsertMIDI(stream);
    return 1;
}

void snd_MIDINoteOff(uint8_t *stream)
{
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_KeyOffVoice(int32_t voice);
    uint8_t *status;
    int32_t voice, channel;
    uint8_t note;
    note = *(uint8_t *)(uintptr_t)*(SfAddress *)(stream + 0x1c);
    channel = stream[7] & 0x0f;
    if (snd_LockVoiceAllocator(0)) {
        for (voice = 0; voice < 24; voice++) {
            status = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(voice);
            if (*(int32_t *)status == 1 && *(uint8_t **)(status + 0x40) == stream &&
                *(int16_t *)(status + 0x10) == channel && *(int16_t *)(status + 0x12) == note) {
                if (!((*(int16_t *)(stream + 0x42) >> channel) & 1))
                    snd_KeyOffVoice(voice);
                else
                    *(int32_t *)(status + 0x14) = 1;
            }
        }
        snd_UnlockVoiceAllocator();
    }
}

void snd_StopMIDI(uint8_t *stream)
{
    extern SfAddress gMIDIPlayList;
    extern uint32_t gMIDITickSuspended;
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_KeyOffVoice(int32_t voice);
    void snd_ProcessMIDITick(void);
    uint8_t *walk = (uint8_t *)(uintptr_t)gMIDIPlayList;
    uint8_t *status;
    SfAddress next;
    int32_t voice;
    if (stream == 0 || !(stream[6] & 4))
        return;
    stream[6] &= ~4;
    gPauseMIDIPlayback = 1;
    if (stream == walk) {
        next = *(SfAddress *)(stream + 0xa4);
        *(SfAddress *)(stream + 0xa4) = 0;
        gPauseMIDIPlayback = 0;
        gMIDIPlayList = next;
    } else {
        while (walk && *(SfAddress *)(walk + 0xa4) != (SfAddress)(uintptr_t)stream)
            walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 0xa4);
        if (walk) {
            *(SfAddress *)(walk + 0xa4) = *(SfAddress *)(stream + 0xa4);
            *(SfAddress *)(stream + 0xa4) = 0;
        }
    }
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        status = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(voice);
        if (*(int32_t *)status == 1 && *(uint8_t **)(status + 0x40) == stream)
            snd_KeyOffVoice(voice);
    }
    snd_UnlockVoiceAllocator();
    gPauseMIDIPlayback = 0;
    if (gMIDITickSuspended)
        snd_ProcessMIDITick();
}

void snd_MuteMIDIChannel(uint8_t *state, uint32_t channel)
{
    *(uint16_t *)(state + 0x40) |= 1 << channel;
}

void snd_UnmuteMIDIChannel(uint8_t *state, uint32_t channel)
{
    *(uint16_t *)(state + 0x40) &= ~(1 << channel);
}

void snd_PauseAllMIDIStreams(void)
{
    gPauseMIDIPlayback = 1;
}

void snd_UnpauseAllMIDIStreams(void)
{
    gPauseMIDIPlayback = 0;
}

void snd_SetMIDIStreamVolumePan(uint8_t *stream, uint8_t volume, int16_t pan)
{
    extern uint32_t gMIDITickSuspended;
    void snd_ProcessMIDITick(void);
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    uint8_t *status;
    int32_t voice, channel, angle;
    int16_t level[2];
    typedef struct SfMidiPan { uint8_t opaque_00[0x64]; int16_t pan_64[16]; } SfMidiPan;
    stream[0x3c] = volume;
    *(int16_t *)(stream + 0x3e) = pan;
    if (!(stream[6] & 4))
        return;
    gPauseMIDIPlayback = 1;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        status = (uint8_t *)(uintptr_t)snd_GetVoiceStatusPtr(voice);
        if (*(int32_t *)status == 1 && *(uint8_t **)(status + 0x40) == stream) {
            channel = *(int16_t *)(status + 0x10);
            angle = ((SfMidiPan *)stream)->pan_64[channel] + *(int16_t *)(stream + 0x3e);
            if (angle >= 360)
                angle -= 360;
            snd_MakeVolumes((*(int16_t *)((uint8_t *)(uintptr_t)*(SfAddress *)(stream + 0x14) + 0x12) * stream[0x3c]) / 127,
                            (status[0x3c] * *(stream + channel + 0x54)) / 127, angle,
                            ((uint8_t *)(uintptr_t)*(SfAddress *)(status + 0x38))[1],
                            *(int16_t *)((uint8_t *)(uintptr_t)*(SfAddress *)(status + 0x38) + 2),
                            ((uint8_t *)(uintptr_t)*(SfAddress *)(status + 0x34))[1],
                            *(int16_t *)((uint8_t *)(uintptr_t)*(SfAddress *)(status + 0x34) + 4),
                            (int16_t *)(status + 0x0c));
            level[0] = snd_AdjustVolToGroup(*(int16_t *)(status + 0x0c), *(int32_t *)(status + 0x30));
            level[1] = snd_AdjustVolToGroup(*(int16_t *)(status + 0x0e), *(int32_t *)(status + 0x30));
            SpuSetVoiceVolume(voice, level[0], level[1]);
        }
    }
    snd_UnlockVoiceAllocator();
    gPauseMIDIPlayback = 0;
    if (gMIDITickSuspended)
        snd_ProcessMIDITick();
}
