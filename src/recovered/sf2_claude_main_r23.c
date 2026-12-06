#include "sf/recovered.h"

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

/* snd_AMEFunction: 989snd (game code). Called with a null stream to clear the 16 AME channel groups; otherwise interprets the AME (adaptive music) command block of a 0xF0 0x75 sysex up to the 0xF7 terminator: excite / register comparisons with if-skip / else / endif nesting, stopping or starting other streams of the same MIDI block (copying volume, pan and reverb), macro definition and recursive macro calls, channel-group definitions, group mute/unmute by excite or register range, and register set/increment/decrement. Returns 0 when the calling stream was stopped, otherwise the position after the block. Port of SF3 claude/sf3-match-main 2999355 snd_ame_function.c (SF3 0x800FDE9C) unchanged apart from the excite word's SF2 name; 23-entry jump table at 0x8010BD7C */
uint8_t *snd_AMEFunction(struct SfAMEStream *stream, uint8_t *data)
{
typedef struct SfAMEStream {
    uint8_t pad_00[6];
    uint8_t flags;              /* 0x06 */
    uint8_t pad_07[0xD];
    uint8_t *bank;              /* 0x14 */
    uint8_t *start;             /* 0x18 */
    uint8_t *data;              /* 0x1C */
    struct SfAMEBlock *block;   /* 0x20 */
    uint32_t ticks;             /* 0x24 */
    int32_t delta;              /* 0x28 */
    uint8_t pad_2c[0xE];
    int16_t repeats;            /* 0x3A */
    uint8_t volume;             /* 0x3C */
    uint8_t reverb;             /* 0x3D */
    uint16_t pan;               /* 0x3E */
} SfAMEStream;

typedef struct SfAMEBlock {
    uint8_t pad_00[0x10];
    SfAMEStream *streams[1];    /* 0x10 */
} SfAMEBlock;

typedef struct SfAMEGroup {
    uint8_t count;
    uint8_t reg;
    uint8_t channel[16];
    uint8_t lo[16];
    uint8_t hi[16];
    uint8_t unk_32[2];
} SfAMEGroup;

extern SfAMEGroup gAMEGroups[16];
extern uint8_t gAMERegisters[16];
extern uint8_t *gAMEMacros[];


    SfAMEGroup *group;
    int32_t i;
    int32_t skip;
    int32_t done;
    int32_t stop;
    int32_t value;
    int16_t cmd;
    uint8_t *p;

    if (stream == 0) {
        int32_t n;
        int32_t k;

        for (n = 0; n < 16; n++) {
            gAMEGroups[n].count = 0;
            gAMEGroups[n].reg = 0;
            for (k = 0; k < 16; k++) {
                gAMEGroups[n].channel[k] = 0;
                gAMEGroups[n].lo[k] = 0;
                gAMEGroups[n].hi[k] = 0;
            }
            gAMEGroups[n].unk_32[0] = 0;
            gAMEGroups[n].unk_32[1] = 0;
        }
        return (uint8_t *)1;
    }
    p = data;
    skip = 0;
    done = 0;
    stop = 0;
    do {
        if (stream->flags & 8) {
            cmd = *p++;
        } else {
            cmd = (p[0] << 7) | p[1];
            p += 2;
        }
        switch (cmd) {
        case 0:
            if (skip == 0) {
                if (sf2_global_excite < p[0] + 1)
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 1:
            if (skip == 0) {
                if (sf2_global_excite != p[0] + 1)
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 2:
            if (skip == 0) {
                if (sf2_global_excite > p[0] - 1)
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 3:
            if (skip == 0) {
                SfAMEStream *other = stream->block->streams[p[0]];
                if (other == stream) {
                    stop = 1;
                    done = 1;
                    stream->flags |= 2;
                } else {
                    snd_StopMIDI((uint8_t *)other);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 4:
            if (skip == 1)
                skip = 2;
            break;
        case 5:
            if (skip == 2)
                skip = 0;
            break;
        case 6:
            if (skip == 0) {
                if (gAMERegisters[p[0]] > p[1] - 1)
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p += 2;
            break;
        case 7:
            if (skip == 0) {
                if (gAMERegisters[p[0]] < p[1] + 1)
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p += 2;
            break;
        case 11:
            gAMEMacros[p[0]] = p + 1;
            p++;
            while (*p != 0xF7)
                p++;
            p++;
            break;
        case 12:
            if (skip == 0) {
                if (snd_AMEFunction(stream, gAMEMacros[p[0]]) == 0) {
                    stop = 1;
                    done = 1;
                    stream->flags |= 2;
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 13:
            if (skip == 0) {
                SfAMEStream *other;
                stream->flags |= 2;
                stop = 1;
                other = stream->block->streams[gAMERegisters[p[0]] - 1];
                done = 1;
                if (other != 0 && other->bank != 0 && !(other->flags & 4)) {
                    other->volume = stream->volume;
                    other->pan = stream->pan;
                    other->reverb = stream->reverb;
                    other->repeats = 0;
                    other->delta = 0;
                    other->ticks = 0;
                    other->data = other->start;
                    other->flags |= 5;
                    snd_ResetControllers((uint8_t *)other);
                    snd_InsertMIDI((uint8_t *)other);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 14:
            if (skip == 0) {
                SfAMEStream *other = stream->block->streams[gAMERegisters[p[0]] - 1];
                if (other != 0 && other->bank != 0 && !(other->flags & 4)) {
                    other->volume = stream->volume;
                    other->pan = stream->pan;
                    other->reverb = stream->reverb;
                    other->repeats = 0;
                    other->delta = 0;
                    other->ticks = 0;
                    other->data = other->start;
                    other->flags |= 5;
                    snd_ResetControllers((uint8_t *)other);
                    snd_InsertMIDI((uint8_t *)other);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 15:
            if (skip == 0) {
                int32_t g;
                int32_t n;

                g = *p++;
                gAMEGroups[g].reg = *p++;
                n = 0;
                while (*p != 0xF7) {
                    gAMEGroups[g].channel[n] = *p++;
                    gAMEGroups[g].lo[n] = *p++;
                    gAMEGroups[g].hi[n] = *p++;
                    n++;
                }
                gAMEGroups[g].count = n;
                p++;
            } else {
                while (*p != 0xF7)
                    p++;
                p++;
                if (skip == 1)
                    skip = 0;
            }
            break;
        case 16:
            if (skip == 0) {
                group = &gAMEGroups[p[0]];
                if (group->reg == 0)
                    value = sf2_global_excite;
                else
                    value = gAMERegisters[group->reg - 1];
                for (i = 0; i < gAMEGroups[p[0]].count; i++) {
                    if (gAMEGroups[p[0]].lo[i] - 1 < value && value < gAMEGroups[p[0]].hi[i] + 1)
                        snd_UnmuteMIDIChannel((uint8_t *)stream, gAMEGroups[p[0]].channel[i]);
                    else
                        snd_MuteMIDIChannel((uint8_t *)stream, gAMEGroups[p[0]].channel[i]);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 17:
            if (skip == 0) {
                SfAMEStream *other;
                stop = 1;
                stream->flags |= 2;
                other = stream->block->streams[p[0]];
                done = 1;
                if (other != 0 && other->bank != 0 && !(other->flags & 4)) {
                    other->volume = stream->volume;
                    other->pan = stream->pan;
                    other->reverb = stream->reverb;
                    other->repeats = 0;
                    other->delta = 0;
                    other->ticks = 0;
                    other->data = other->start;
                    other->flags |= 5;
                    snd_ResetControllers((uint8_t *)other);
                    snd_InsertMIDI((uint8_t *)other);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 18:
            if (skip == 0) {
                SfAMEStream *other = stream->block->streams[p[0]];
                if (other != 0 && other->bank != 0 && !(other->flags & 4)) {
                    other->volume = stream->volume;
                    other->pan = stream->pan;
                    other->reverb = stream->reverb;
                    other->repeats = 0;
                    other->delta = 0;
                    other->ticks = 0;
                    other->data = other->start;
                    other->flags |= 5;
                    snd_ResetControllers((uint8_t *)other);
                    snd_InsertMIDI((uint8_t *)other);
                }
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 19:
            if (skip == 0) {
                gAMERegisters[p[0]] = p[1];
            } else if (skip == 1) {
                skip = 0;
            }
            p += 2;
            break;
        case 20:
            if (skip == 0) {
                if (gAMERegisters[p[0]] < 0x7F)
                    gAMERegisters[p[0]]++;
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 21:
            if (skip == 0) {
                if (gAMERegisters[p[0]] != 0)
                    gAMERegisters[p[0]]--;
            } else if (skip == 1) {
                skip = 0;
            }
            p++;
            break;
        case 22:
            if (skip == 0) {
                if (gAMERegisters[p[0]] != p[1])
                    skip = 1;
            } else if (skip == 1) {
                skip = 0;
            }
            p += 2;
            break;
        }
        if (*p == 0xF7)
            done = 1;
    } while (!done);
    if (stop)
        return 0;
    return p;
}

/* iMovementCharacterRelative: for a player gobj (gPlayerInfo / player 2) with a control record (+0x0C) and stick record (+0x158): copies the stick vector (+0x08); a zero vector requests action 32 (stop) when the movement type byte is 8. In move modes 6/9/10, forward input (z > 0) requests 27 (plus 123 when type bit 37 is set) unless type bit 21 is set or the forward edge test (FriendlyGobjEdgeProcess 21) fails without bit 37; backward input requests 69 unless bit 22 is set. Otherwise, with movement type 8, sideways input requests 30 / 31 after the edge tests 14 / 13, or 32 when they fail. Fresh C; tagged bit-array tests as a statement-expression macro; the stick record pointer is re-read after its null test */
void iMovementCharacterRelative(int16_t id)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    typedef struct { int32_t x, y, z, pad; } SfRelVec;
    extern uint8_t **sfRelGobjs __asm__("gGobjArray");
    extern uint8_t *sfRelPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfRelPlayer2 __asm__("sf_gPlayer2Info");
    extern uint8_t sfEdge(uint8_t *gobj, int32_t dir, int32_t flag) __asm__("FriendlyGobjEdgeProcess");
    extern void sfAction(int16_t id, int32_t action) __asm__("CASRequestAction");
    uint8_t *gobj = sfRelGobjs[id];
    uint8_t *ctl;
    uint8_t *m;
    SfRelVec v;
    int32_t t;

    if ((gobj == sfRelPlayer1 || gobj == sfRelPlayer2) && gobj != 0
        && (ctl = *(uint8_t **)(gobj + 12)) != 0 && *(uint8_t **)(ctl + 344) != 0) {
        m = *(uint8_t **)(ctl + 344);
        v = *(SfRelVec *)(m + 8);
        if (v.x == 0 && v.y == 0 && v.z == 0) {
            if (*(*(uint8_t **)(gobj + 16) + 12) == 8)
                goto stop;
            return;
        }
        t = *(int32_t *)(m + 56);
        if (t == 6 || t == 9 || t == 10) {
            if (v.z > 0) {
                if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 21))
                    return;
                if (!sfEdge(gobj, 21, 0) && !BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 37))
                    return;
                if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 37))
                    sfAction(*(int16_t *)(gobj + 2), 123);
                sfAction(*(int16_t *)(gobj + 2), 27);
            } else if (v.z < 0) {
                if (!BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 22))
                    sfAction(*(int16_t *)(gobj + 2), 69);
            }
        } else if (v.x < 0) {
            if (*(*(uint8_t **)(gobj + 16) + 12) == 8) {
                if (sfEdge(gobj, 14, 1))
                    sfAction(*(int16_t *)(gobj + 2), 30);
                else
                    goto stop;
            }
        } else if (v.x > 0) {
            if (*(*(uint8_t **)(gobj + 16) + 12) == 8) {
                if (sfEdge(gobj, 13, 1))
                    sfAction(*(int16_t *)(gobj + 2), 31);
                else
                    goto stop;
            }
        }
    }
    return;
stop:
    sfAction(*(int16_t *)(gobj + 2), 32);
#undef BIT_ARRAY_TEST
}
