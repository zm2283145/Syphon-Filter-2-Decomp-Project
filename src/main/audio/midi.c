#include "sf/recovered.h"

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

/* 989 Studios sound driver (989snd), MIDI streams. Names from SYPHON.MAP. */
void snd_StopMIDISound(uint8_t *handle)
{
    uint8_t *snd_GetRealMIDIStream(uint8_t *handle);
    void snd_StopMIDI(uint8_t *stream);
    uint8_t *stream = snd_GetRealMIDIStream(handle);
    if (stream)
        snd_StopMIDI(stream);
}

/* Adapted from the SF3 project's MIT-licensed matching C. */

/* R3000 variable shifts mask the count; host C needs an explicit mask. */
void snd_MuteMIDIChannel(uint8_t *state, uint32_t channel)
{
#ifndef SF_PS1_MATCHING
    channel &= 31;
#endif
    *(uint16_t *)(state + 0x40) |= 1u << channel;
}

void snd_UnmuteMIDIChannel(uint8_t *state, uint32_t channel)
{
#ifndef SF_PS1_MATCHING
    channel &= 31;
#endif
    *(uint16_t *)(state + 0x40) &= ~(1u << channel);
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

extern uint32_t gPauseMIDIPlayback;
void snd_PauseAllMIDIStreams(void)
{
    gPauseMIDIPlayback = 1;
}

void snd_UnpauseAllMIDIStreams(void)
{
    gPauseMIDIPlayback = 0;
}

/* Claude MAIN matcher round 23: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* snd_ProcessMIDITick: 989snd (game code). Once per sound tick, unless already running (D_8011F450) or MIDI playback is paused (then it only flags gMIDITickSuspended), walks gMIDIPlayList: a stream being started (flag 1) gets its pulses-per-tick from the tempo and PPQ and its first delta; otherwise its tick counter counts down. While the counter is zero it reads the next MIDI event with running status: meta 0x2F (loop / end of track, chaining to the follow-on sound), meta 0x51 (tempo), sysex 0x75 (AME hook through g_sndproc_AMEFunction), note off/on (mute mask), controllers 0/7/10/64, program change, channel pressure and pitch bend, then the next delta in 1/100 pulses with the remainder carried in the accumulator. Ended streams are stopped. Port of SF3 claude/sf3-match-main 2999355 snd_process_midi_tick.c (SF3 0x80100B2C); the only SF2 change is the re-entry guard word D_8011F450 */
void snd_ProcessMIDITick(void)
{
typedef struct SfMIDIStream {
    uint8_t pad_00[6];
    uint8_t flags;              /* 0x06 */
    uint8_t status;             /* 0x07 running status */
    uint8_t pad_08[0xC];
    uint8_t *bank;              /* 0x14 */
    uint8_t *start;             /* 0x18 */
    uint8_t *data;              /* 0x1C */
    uint8_t pad_20[4];
    uint32_t ticks;             /* 0x24 */
    int32_t delta;              /* 0x28 */
    uint32_t tempo;             /* 0x2C */
    int32_t ppt;                /* 0x30 */
    int32_t accum;              /* 0x34 */
    int16_t ppq;                /* 0x38 */
    int16_t repeats;            /* 0x3A */
    uint8_t pad_3c[4];
    int16_t mute;               /* 0x40 */
    uint16_t damper;            /* 0x42 */
    uint8_t program[16];        /* 0x44 */
    uint8_t volume[16];         /* 0x54 */
    int16_t pan[16];            /* 0x64 */
    uint8_t pad_84[0x20];
    struct SfMIDIStream *next;  /* 0xA4 */
    uint8_t *sound;             /* 0xA8 */
} SfMIDIStream;

extern SfMIDIStream *gMIDIPlayList;
extern uint32_t gPauseMIDIPlayback;
extern uint32_t gMIDITickSuspended;
extern uint8_t *(*g_sndproc_AMEFunction)(SfMIDIStream *stream, uint8_t *data);
extern uint32_t D_8011F450;
extern int32_t gMicsPerTick;
extern int32_t snd_PlayMIDISound(uint8_t *sound, int32_t volume, int32_t pan);
extern void snd_StopMIDI(SfMIDIStream *stream);
extern void snd_MIDINoteOn(SfMIDIStream *stream);
extern void snd_MIDINoteOff(SfMIDIStream *stream);
extern void snd_ReleaseDamper(SfMIDIStream *stream);
extern void snd_PitchBend(SfMIDIStream *stream);
extern uint8_t *snd_FindBankByNum(uint8_t num);
extern int16_t snd_MIDITo360Pan(uint8_t pan);


    SfMIDIStream *stream;
    SfMIDIStream *next;
    uint8_t *bank;
    uint32_t len;
    int32_t done;
    int32_t stop;
    int32_t delta;
    uint32_t tempo;

    if (D_8011F450)
        return;
    if (gPauseMIDIPlayback) {
        gMIDITickSuspended = 1;
        return;
    }
    D_8011F450 = 1;
    gMIDITickSuspended = 0;
    stream = gMIDIPlayList;
    while (stream) {
        if (stream->flags & 1) {
            stream->ppt = (gMicsPerTick * 1000) / (stream->tempo / (int16_t)(stream->ppq / 10));
            stream->status = 0;
            delta = ReadVarLen(stream->data, &len) * 100;
            stream->ticks = (stream->tempo * (delta / 100) / stream->ppq + (gMicsPerTick - 1)) / gMicsPerTick;
            stream->delta = delta;
            stream->accum = 0;
            stream->data += len;
            stream->flags &= ~1;
        } else {
            stream->ticks--;
        }
        done = 0;
        stop = 0;
        while (!done && stream->ticks == 0) {
            if ((int8_t)*stream->data < 0) {
                stream->status = *stream->data;
                stream->data++;
            }
            if (stream->status == 0xFF) {
                switch (*stream->data) {
                case 0x2F:
                    if (--stream->repeats != 0) {
                        stream->data = stream->start;
                        if (stream->repeats < 0)
                            stream->repeats = 0;
                    } else {
                        stop = 1;
                        if (stream->sound)
                            snd_PlayMIDISound(stream->sound, -2, -2);
                        done = 1;
                    }
                    break;
                case 0x51:
                    stream->data += 2;
                    tempo = (stream->data[0] << 16) | (stream->data[1] << 8) | stream->data[2];
                    stream->tempo = tempo;
                    stream->data += 3;
                    stream->ppt = (gMicsPerTick * 1000) / (tempo / (int16_t)(stream->ppq / 10));
                    break;
                }
            } else if (stream->status == 0xF0) {
                if (*stream->data == 0x75 && g_sndproc_AMEFunction) {
                    stream->data++;
                    stream->data = g_sndproc_AMEFunction(stream, stream->data);
                    if (stream->data == 0) {
                        stop = 1;
                        if (stream->sound)
                            snd_PlayMIDISound(stream->sound, -2, -2);
                        done = 1;
                    } else {
                        stream->data++;
                    }
                } else {
                    while (*stream->data != 0xF7)
                        stream->data++;
                    stream->data++;
                }
            } else {
                switch (stream->status & 0xF0) {
                case 0x80:
                    snd_MIDINoteOff(stream);
                    stream->data += 2;
                    break;
                case 0x90:
                    if (stream->data[1] == 0)
                        snd_MIDINoteOff(stream);
                    else if (!((stream->mute >> (stream->status & 0xF)) & 1))
                        snd_MIDINoteOn(stream);
                    stream->data += 2;
                    break;
                case 0xD0:
                    snd_MIDINoteOff(stream);
                    stream->data++;
                    break;
                case 0xE0:
                    snd_PitchBend(stream);
                    stream->data += 2;
                    break;
                case 0xB0:
                    switch (stream->data[0]) {
                    case 0:
                        bank = snd_FindBankByNum(stream->data[1]);
                        if (bank == 0)
                            done = stop = 1;
                        else
                            stream->bank = bank;
                        break;
                    case 7:
                        stream->volume[stream->status & 0xF] = stream->data[1];
                        break;
                    case 0xA:
                        stream->pan[stream->status & 0xF] = snd_MIDITo360Pan(stream->data[1]);
                        break;
                    case 0x40:
                        if (stream->data[1] >= 0x40)
                            stream->damper |= 1 << (stream->status & 0xF);
                        else
                            snd_ReleaseDamper(stream);
                        break;
                    }
                    stream->data += 2;
                    break;
                case 0xC0:
                    stream->program[stream->status & 0xF] = stream->data[0];
                    stream->data++;
                    break;
                }
            }
            if (!done) {
                stream->delta = ReadVarLen(stream->data, &len) * 100 + stream->accum;
                if (stream->delta < 0 || stream->delta < stream->ppt / 2) {
                    stream->accum = stream->delta;
                    stream->delta = 0;
                }
                if (stream->delta) {
                    stream->ticks = (stream->tempo * (stream->delta / 100) / stream->ppq + (gMicsPerTick - 1)) / gMicsPerTick;
                    stream->accum = stream->delta - stream->ppt * stream->ticks;
                }
                stream->data += len;
            }
        }
        if (stop) {
            next = stream->next;
            snd_StopMIDI(stream);
            stream = next;
        } else {
            stream = stream->next;
        }
    }
    D_8011F450 = 0;
}

uint32_t ReadVarLen(const uint8_t *data, uint32_t *length)
{
    uint32_t value = *data;
    uint32_t count = 1;
    uint32_t next;
    if (value & 0x80) {
        value &= 0x7f;
        do {
            ++data;
            ++count;
            next = *data;
            value = (value << 7) + (next & 0x7f);
        } while (next & 0x80);
    }
    *length = count;
    return value;
}

/* snd_MIDINoteOn: 989snd MIDI note-on for a track: collects the tones of the channel's program for the note, then under the voice-allocator lock allocates a voice per tone, builds the voice parameters (volumes from bank volume * track volume and velocity * channel volume over 127 with the channel pan + track pan wrapped at 360, the program entry and tone pan data; pitch from the channel bend with the tone's bend ranges, fine tune, VAG, ADSR, priority, group, velocity) and keys it on. The channel arrays are indexed as trk + (ch << 1). Fresh C */
void snd_MIDINoteOn(uint8_t *trk)
{
    typedef struct SfVoiceParams {
        int16_t vol_l_00;
        int16_t vol_r_02;
        int16_t chan_04;
        int16_t note_06;
        int32_t zero_08;
        int16_t pitch_0c;
        int16_t fine_0e;
        int32_t vag_10;
        int32_t loop_14;
        uint16_t adsr1_18;
        uint16_t adsr2_1a;
        int32_t priority_1c;
        int32_t zero_20;
        int32_t group_24;
        uint8_t *tone_28;
        uint8_t *prog_2c;
        uint8_t vel_30;
        uint8_t pad_31[7];
    } SfVoiceParams;
    extern int32_t snd_CollectTones(uint8_t *bank, int32_t prog, int32_t note, uint8_t **out);
    extern int32_t snd_LockVoiceAllocator(int32_t needs);
    extern void snd_UnlockVoiceAllocator(void);
    extern int32_t snd_StartVoiceAllocation(int32_t priority, uint8_t *owner, int32_t proc);
    extern void snd_FinishVoiceAllocation(int32_t voice, SfVoiceParams *info, int32_t key_on);
    extern void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                                int32_t d, int32_t e, int16_t *out);
    uint8_t *tones[16];
    SfVoiceParams params;
    int32_t ch;
    int32_t prog;
    int32_t count;
    uint8_t note;
    uint8_t vel;
    int32_t i;
    int32_t voice;
    int32_t pan;
    int32_t bend;
    int32_t t;
    int32_t n;
    int32_t f;

    ch = trk[7] & 0xf;
    prog = (trk + ch)[0x44];
    note = (*(uint8_t **)(trk + 0x1c))[0];
    vel = (*(uint8_t **)(trk + 0x1c))[1];
    count = snd_CollectTones(*(uint8_t **)(trk + 0x14), prog, note, tones);
    if (snd_LockVoiceAllocator(0)) {
        for (i = 0; i < count; i++) {
            voice = snd_StartVoiceAllocation(tones[i][0], trk, 0);
            if (voice != -1) {
                tones[i][0x10] = voice;
                params.vol_l_00 = 0;
                params.vol_r_02 = 0;
                pan = *(int16_t *)(trk + (ch << 1) + 0x64) + *(int16_t *)(trk + 0x3e);
                if (pan >= 360)
                    pan -= 360;
                snd_MakeVolumes(*(int16_t *)(*(uint8_t **)(trk + 0x14) + 0x12) * trk[0x3c] / 127,
                                vel * (trk + ch)[0x54] / 127, pan,
                                (*(uint8_t **)(*(uint8_t **)(trk + 0x14) + 0x24) + prog * 8)[1],
                                *(int16_t *)(*(uint8_t **)(*(uint8_t **)(trk + 0x14) + 0x24) + prog * 8 + 2),
                                tones[i][1], *(int16_t *)(tones[i] + 4), &params.vol_l_00);
                params.chan_04 = ch;
                params.tone_28 = tones[i];
                params.note_06 = note;
                bend = *(int16_t *)(trk + (ch << 1) + 0x84);
                if (bend == 0x2000) {
                    params.pitch_0c = note << 8;
                } else {
                    bend -= 0x2000;
                    if (bend < 0) {
                        t = tones[i][8] * bend;
                        n = t / 8192;
                        f = (t - n * 8192) * 127 / 8192 + 128;
                        n += note;
                        if (f < 128)
                            n--;
                        else
                            f = 0;
                    } else {
                        int32_t u = tones[i][9] * bend;
                        n = u / 8064;
                        f = u % 8064 / 8064 * 127;
                        n += note;
                    }
                    params.pitch_0c = (n << 8) | f;
                }
                params.fine_0e = (tones[i][2] << 8) | tones[i][3];
                params.vag_10 = *(int32_t *)(tones[i] + 0x14);
                params.adsr1_18 = *(uint16_t *)(tones[i] + 0xa);
                params.adsr2_1a = *(uint16_t *)(tones[i] + 0xc);
                params.priority_1c = tones[i][0];
                params.zero_20 = 0;
                params.group_24 = trk[0x3d];
                params.vel_30 = vel;
                params.prog_2c = *(uint8_t **)(*(uint8_t **)(trk + 0x14) + 0x24) + prog * 8;
                params.loop_14 = *(uint16_t *)(tones[i] + 0xe) & 1;
                params.zero_08 = 0;
                snd_FinishVoiceAllocation(voice, &params, 1);
            }
        }
        snd_UnlockVoiceAllocator();
    }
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

void snd_ResetControllers(uint8_t *state)
{
    int32_t index;
    *(uint16_t *)(state + 64) = 0;
    for (index = 0; index < 16; ++index) {
        (state + index)[68] = 0;
        (state + index)[84] = 127;
        *(uint16_t *)(state + 100 + index * 2) = 0;
        *(uint16_t *)(state + 132 + index * 2) = 8192;
    }
    *(uint16_t *)(state + 66) = 0;
}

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

int32_t snd_SetReverbType(int32_t type)
{
    extern int32_t gReverbType;
    extern int32_t gRevRamUse[];
    extern uint32_t gAwaitingReverbChange;
    void snd_SRAMFree(uint32_t address, uint32_t size);
    int32_t snd_SRAMMarkUsed(uint32_t address, uint32_t size);
    uint8_t *snd_FindMatchingEvent(uint32_t handle, uint32_t sound, int16_t kind);
    void snd_RemoveEvent(uint8_t *event);
    void SpuSetReverbModeDepth(int16_t left, int16_t right);
    void SpuSetReverbModeType(int32_t type);
    int32_t SpuClearReverbWorkArea(int32_t type);
    int32_t SpuSetReverb(int32_t on);
    if (gReverbType)
        snd_SRAMFree(0x80000 - gRevRamUse[gReverbType], gRevRamUse[gReverbType]);
    if (type && snd_SRAMMarkUsed(0x80000 - gRevRamUse[type], gRevRamUse[type]) == 0) {
        if (gReverbType)
            snd_SRAMMarkUsed(0x80000 - gRevRamUse[gReverbType], gRevRamUse[gReverbType]);
        return -15;
    }
    gAwaitingReverbChange = 1;
    snd_RemoveEvent(snd_FindMatchingEvent(0, 1, 10));
    snd_RemoveEvent(snd_FindMatchingEvent(0, 1, 11));
    snd_UnlockEventProcessing();
    SpuSetReverbModeDepth(0, 0);
    SpuSetReverbModeType(type);
    if (type) {
        SpuClearReverbWorkArea(type);
        SpuSetReverb(1);
    } else {
        SpuClearReverbWorkArea(gReverbType);
        SpuSetReverb(0);
    }
    gReverbType = type;
    return 0;
}

/* 989 Studios sound driver (989snd), reverb. Names from SYPHON.MAP. */
void snd_SetReverbDepth(int16_t left, int16_t right)
{
    extern int16_t gReverbDepthL;
    extern int16_t gReverbDepthR;
    extern uint32_t gAwaitingReverbChange;
    void SpuSetReverbModeDepth(int16_t left, int16_t right);
    gReverbDepthL = left;
    gReverbDepthR = right;
    if (gAwaitingReverbChange == 0)
        SpuSetReverbModeDepth(left, right);
}
