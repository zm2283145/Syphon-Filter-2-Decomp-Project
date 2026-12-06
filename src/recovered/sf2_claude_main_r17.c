#include "sf/recovered.h"

/* Claude MAIN matcher round 17: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* ParticleExplosion: explosion burst at pos: splash direction copy, life/colour 16/0x808080, emitter point, upward speed size >> 7, infrared-mode flag 0x8000 for system modes 5-6; effect texture 4 (size) then 3 (size*2, byte +0x2E = 16); for a big blast plays song 1/15 and, for object 666 farther than 0x500 from the camera with fewer than 66 active particles, two debris textures 7 with random spread and 0x1000/(10..17) speed. Returns the last effect group. Fresh C */
uint8_t *ParticleExplosion(int32_t id, int32_t *pos, int32_t unused, int32_t size, int32_t big)
{
    typedef struct SfPxVec { int32_t x, y, z, pad; } SfPxVec;
    extern SfPxVec sf_splash_direction_8010a810;
    extern uint16_t sfSysInfo[] __asm__("gSysInfo");
    extern int32_t particleInitFlag;
    extern int16_t numActiveParticles;
    extern int32_t **camera;
    extern void ParticleInitEmitterPoint(int32_t *pos);
    extern void ParticleInitDirection(SfPxVec *dir, int32_t a, int32_t b);
    extern uint8_t *ParticleInitEffectTexture(int32_t type, int32_t size, int32_t c);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t *pos);
    extern int32_t particleMakeMask(int32_t n);
    SfPxVec dir;
    SfPxVec v;
    int32_t dist;
    uint8_t *p;
    int32_t *cam;
    int32_t y;
    int32_t n;
    int32_t i;

    dir = sf_splash_direction_8010a810;
    ParticleInitLifeColorNoInfrared(16, 0x808080);
    ParticleInitEmitterPoint(pos);
    y = size >> 7;
    dir.y = y;
    particleInitFlag = 0;
    if ((uint32_t)(sfSysInfo[0] - 5) < 2)
        particleInitFlag = 0x8000;
    ParticleInitDirection(&dir, 0, 0);
    p = ParticleInitEffectTexture(4, size, -1);
    if (p != 0) {
        *(uint32_t *)(p + 4) = 0x80000A0A;
        dir.y = y;
        ParticleInitDirection(&dir, 0, 0);
        p = ParticleInitEffectTexture(3, size * 2, -1);
        if (p != 0)
            p[0x2e] = 16;
        if (big != 0) {
            SysPlaySong(1, 15, 0, pos);
            cam = *camera;
            v.x = cam[5];
            v.y = cam[6];
            v.z = cam[7];
            v.y = -v.y;
            EGSGeometry_GetFuzzyDistancePoint2Point(&v.x, pos, &dist);
            if (id == 666 && dist > 0x500 && numActiveParticles + 24 < 90) {
                for (i = 0; i < 2; i++) {
                    n = 0x1000;
                    dir.x = (rand() & 31) - 15;
                    dir.z = (rand() & 31) - 15;
                    n = n / ((rand() & 7) + 10);
                    dir.y = (n + (particleMakeMask(n) & rand())) >> 4;
                    ParticleInitDirection(&dir, 0, 0);
                    p = ParticleInitEffectTexture(7, n, -1);
                    if (p != 0) {
                        *(uint32_t *)(p + 4) = (((rand() & 31) + 8) << 8) | 0x80000008;
                        *(int16_t *)(p + 0x14) = 2;
                    }
                }
            }
        }
    }
    return p;
}

/* ParticleInitEffectTexture: starts an effect group from the 12-byte effect table D_80114C98[type] (flags OR'd into particleInitFlag for the call, count, base and random mask): size byte (size/64 + size/128), type, per-particle random spin (rand << 12), life base + (mask & rand) scaled by D_8011F764 / count and a staggered start, func_80074288 init; emitter position, and unless life < 0 without flag 0x1000 the initial velocity plus wind (clipped to size*base/count/2 unless flag 0x10000000) for wind-affected groups (0x8000); life, zero +4 and -8 at +0x2E. Restores particleInitFlag. Fresh C */
uint8_t *ParticleInitEffectTexture(int32_t type, int32_t size, int32_t life)
{
    typedef struct SfEffectInfo { uint32_t flags; uint8_t b4, count, base, mask; uint32_t pad; } SfEffectInfo;
    typedef struct SfFxVec { int32_t x, y, z, pad; } SfFxVec;
    extern SfEffectInfo D_80114C98[];
    extern int32_t particleInitFlag;
    extern int32_t D_8011F764;
    extern SfFxVec emitterPos1;
    extern SfFxVec particleInitVel;
    extern SfFxVec particleWind;
    extern uint8_t *ParticleStart(int32_t count, int32_t a, int32_t b);
    extern void func_80074288(uint8_t *p, int32_t type);
    extern void EGSMathFIX_VectorClipToLength(SfFxVec *in, uint32_t len, SfFxVec *out);
    SfFxVec w;
    SfEffectInfo *e;
    int32_t saved;
    uint8_t *g;
    uint8_t *p;
    int32_t i;
    int32_t a;
    int32_t sh;
    int32_t n;
    int32_t q;

    e = &D_80114C98[type];
    saved = particleInitFlag;
    particleInitFlag = saved | e->flags;
    g = ParticleStart(e->count, 0, 4);
    if (g != 0) {
        i = 0;
        p = *(uint8_t **)g;
        g[0x2b] = (size >> 6) + (size >> 7);
        g[0x32] = type;
        g[0x2d] = 0;
        *(int16_t *)(g + 0x24) = 0;
        while (p != 0) {
            i++;
            *(int32_t *)(p + 0x50) = rand() << 12;
            n = e->base + (e->mask & rand());
            q = n * D_8011F764;
            *(int16_t *)(p + 0x64) = n;
            n = q / e->count;
            *(int16_t *)(p + 0x24) = type;
            *(int16_t *)(p + 0x64) = n;
            *(int16_t *)(p + 0x26) = (int16_t)n * i / D_8011F764 + 1;
            func_80074288(p, type);
            p = *(uint8_t **)(p + 0xc);
        }
        *(int16_t *)(g + 0xc) = emitterPos1.x;
        *(int16_t *)(g + 0xe) = emitterPos1.y;
        *(int16_t *)(g + 0x10) = emitterPos1.z;
        if (life >= 0 || (*(uint32_t *)(g + 8) & 0x1000)) {
            *(int16_t *)(g + 0x18) = particleInitVel.x;
            *(int16_t *)(g + 0x1a) = particleInitVel.y;
            *(int16_t *)(g + 0x1c) = particleInitVel.z;
            if (*(uint32_t *)(g + 8) & 0x8000) {
                a = g[0x2b];
                if (a > 140)
                    a = 140;
                sh = (140 - a) >> 4;
                w.x = particleWind.x >> sh;
                w.y = 0;
                w.z = particleWind.z >> sh;
                if (!(*(uint32_t *)(g + 8) & 0x10000000))
                    EGSMathFIX_VectorClipToLength(&w, (uint32_t)(g[0x2b] * e->base / e->count) >> 1, &w);
                *(int16_t *)(g + 0x18) += w.x;
                *(int16_t *)(g + 0x1c) += w.z;
            }
            *(int16_t *)(g + 0x12) = 0;
            *(int16_t *)(g + 0x14) = 0;
            *(int16_t *)(g + 0x16) = 0;
        }
        *(int16_t *)(g + 0x28) = life;
        *(int32_t *)(g + 4) = 0;
        *(int8_t *)(g + 0x2e) = -8;
    }
    particleInitFlag = saved;
    return g;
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
