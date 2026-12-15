#include "sf/recovered.h"

/* sf_func_80074288: Sets up the highway texture sprite page and transparency. */
void sf_func_80074288(uint8_t *arg0, int32_t arg1)
{
    typedef struct { uint8_t pad[8]; uint8_t trans; uint8_t tex; uint8_t pad2[2]; } Entry;
    typedef struct { uint8_t pad[0xC]; int32_t flags; int16_t x, y; uint16_t w, h; uint8_t pad2[4]; uint16_t u, v; uint8_t pad3[0xC]; } Tex;
    typedef struct { int32_t code; uint8_t pad[4]; uint16_t w, h; int16_t tpage; uint8_t pad2; uint8_t v; uint16_t a, b; uint8_t pad3[4]; int16_t cx, cy; } Spr;
    extern Entry D_80114C98[];
    extern Tex *gHwayTexture_8011468C;
    Entry *ent = &D_80114C98[arg1];
    Spr *s = (Spr *)(arg0 + 0x30);
    Tex *t;
    int32_t mode, shift, tp, x;

    EGSTextureSetSpriteTransparency(s, ent->trans);
    t = &gHwayTexture_8011468C[ent->tex];
    mode = t->flags & 3;
    shift = 2 - mode;
    tp = GetTPage(mode, 0, t->x, t->y) & 0x1F;
    if (tp < 0x10) {
        arg0[0x3E] = (t->x - (tp << 6)) << shift;
    } else {
        arg0[0x3E] = (t->x - ((tp - 0x10) << 6)) << shift;
    }
    s->v = t->y;
    s->tpage = tp;
    s->w = t->w << shift;
    s->h = t->h;
    s->cx = s->w >> 1;
    s->cy = s->h >> 1;
    s->a = t->u;
    s->b = t->v;
    s->code |= 0x80000000 | (mode << 24);
}

void ParticleUpdateExplosion(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } Vector;
    typedef struct {
        uint32_t flags, options, extra;
    } Texture;
    extern Texture explosionTexture[] __asm__("D_80114C98");
    extern uint8_t *fireLightGroup;
    extern int16_t fireLightScale;
    extern Vector fireLightPos;
    extern int32_t D_801332FC, D_80133304;
    extern int16_t explosionShade[] __asm__("D_8013330C");
    extern void explosionParticleFree(uint8_t *, uint8_t *, uint8_t *) __asm__("ParticleFree");
    extern void explosionClip(Vector *, int32_t, Vector *) __asm__("EGSMathFIX_VectorClipToLength");
    extern void sf_func_80074288(uint8_t *, int32_t);
    struct {
        Vector translation, velocity;
        int32_t flicker, pad;
        Vector *velocityPtr;
        uint32_t pad2;
    } frame;
    register uint8_t *g __asm__("$19") = group;
    register uint8_t *prev __asm__("$16") = 0;
    register uint8_t *p __asm__("$18");
    register uint8_t *next __asm__("$23");
    register uint8_t *poly __asm__("$20");
    register int32_t textureId __asm__("$22");
    register Texture *table __asm__("$3");
    Texture *tex;
    register uint32_t rgbMask __asm__("$21");
    register int32_t count __asm__("$4");
    register int32_t phaseTimer __asm__("$3");
    register int32_t timerValue __asm__("$2");
    register Vector *velocityBase __asm__("$7");

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define S16(ptr, offset) (*(int16_t *)((ptr) + (offset)))
#define S32(ptr, offset) (*(int32_t *)((ptr) + (offset)))
#define U32(ptr, offset) (*(uint32_t *)((ptr) + (offset)))
#define READ_COLOR() (*(volatile int32_t *)(p + 32) & rgbMask)
    KEEP(g);
    KEEP(prev);
    table = explosionTexture;
    KEEP(table);
    __asm__("" : : "m"(frame));
    frame.flicker = 0;
    textureId = g[50];
    KEEP(textureId);
    p = *(uint8_t **)g;
    KEEP(p);
    count = S32(g, 4);
    KEEP(count);
    {
        register uintptr_t textureOffset __asm__("$2") = textureId * sizeof(Texture);
        KEEP(textureOffset);
        tex = (Texture *)(textureOffset + (uintptr_t)table);
    }
    if (count < 0) {
        if (count & 0x00ff0000) {
            textureId = 0;
            timerValue = count - 65536;
            KEEP(timerValue);
            S32(g, 4) = timerValue;
        } else if ((phaseTimer = count & 0xff00)) {
            if (phaseTimer != 0xff00) {
                timerValue = count - 256;
                KEEP(timerValue);
                S32(g, 4) = timerValue;
            }
            if (fireLightGroup == g) {
                fireLightPos = *(Vector *)p;
            } else if ((U32(g, 8) & 0x100000) ||
                       (!fireLightGroup && (U32(g, 8) & 0x08000000))) {
                register int32_t lightScale __asm__("$2");
                fireLightGroup = g;
                lightScale = g[43];
                /* The PSX load delay separates the byte read from the halfword store. */
                __asm__ volatile ("nop" : "=r"(lightScale) : "0"(lightScale));
                fireLightScale = lightScale;
                fireLightPos = *(Vector *)p;
            }
        } else {
            register int32_t low __asm__("$3") = count & 255;
            KEEP(low);
            textureId = 0;
            if (low != 255) {
                if (count != (int32_t)0x80000000U) {
                    timerValue = count - 1;
                    KEEP(timerValue);
                    S32(g, 4) = timerValue;
                }
                if (low < 8) {
                    timerValue = 16 + low * 8;
                    KEEP(timerValue);
                    frame.flicker = timerValue;
                }
            }
            if (fireLightGroup == g)
                fireLightGroup = 0;
        }
    }
    if (U32(g, 8) & 0x04000000) {
        frame.translation.x = S16(g, 18);
        frame.translation.y = S16(g, 20);
        frame.translation.z = S16(g, 22);
    }
    if (U32(g, 8) & 0x1000) {
        S16(g, 12) += S16(g, 24);
        S16(g, 14) += S16(g, 26);
        S16(g, 16) += S16(g, 28);
        S16(g, 26) -= S16(g, 20);
    }
    velocityBase = &frame.velocity;
    if (!p)
        goto groupDone;
    frame.velocityPtr = velocityBase;
    rgbMask = 0xffffff;
    KEEP(rgbMask);
    do {
        int32_t phase, mode;
        register int32_t life __asm__("$2") = (uint16_t)S16(p, 38);
        next = *(uint8_t **)(p + 12);
        __asm__("" : "=r"(life), "=r"(next) : "0"(life), "1"(next));
        --life;
        S16(p, 38) = life;
        life = (uint32_t)life << 16;
        KEEP(life);
        poly = p + 48;
        if (life <= 0) {
            if (U32(g, 8) & 0x1000) {
                S16(p, 38) = ((uint8_t *)tex)[6];
                S32(p, 0) = S16(g, 12);
                S32(p, 4) = S16(g, 14);
                S32(p, 8) = S16(g, 16);
                if (S32(g, 4) == (int32_t)0x80000000U) {
                    explosionParticleFree(g, p, prev);
                    __asm__ volatile ("# finished recycling particle" : : "r"(next) : "memory");
                    goto advance;
                }
            } else if (S16(g, 40) < 0 || S32(g, 4) == (int32_t)0x80000000U) {
                __asm__ volatile ("# expired non-recycling particle" : : : "memory");
                explosionParticleFree(g, p, prev);
                goto advance;
            }
            if (S16(g, 40) >= 0) {
                register int32_t randomMask __asm__("$17") = 0;
                int32_t skew;
                /* Neither path below frees the current particle; prev is replaced at the loop tail. */
                register int32_t halfMask __asm__("$16");
                register int32_t vertical __asm__("$2");
                register int32_t emitterY __asm__("$3");
                register int32_t initialHalf __asm__("$4");
                S16(p, 38) = S16(p, 100);
                S32(p, 0) = S16(g, 12);
                S32(p, 8) = S16(g, 16);
                if (!(U32(g, 8) & 0x80000)) {
                    skew = g[43] * 127;
                    randomMask = skew >> 7;
                    S32(p, 0) += (randomMask & rand()) - (skew >> 8);
                    S32(p, 8) += (randomMask & rand()) - (skew >> 8);
                }
                vertical = randomMask & rand();
                KEEP(vertical);
                initialHalf = randomMask >> 1;
                randomMask >>= 2;
                __asm__("" : "=r"(initialHalf), "=r"(randomMask) : "0"(initialHalf), "1"(randomMask));
                emitterY = S16(g, 14);
                __asm__("subu %0,%0,%1" : "=r"(vertical) : "r"(initialHalf), "0"(vertical), "r"(emitterY));
                KEEP(vertical);
                S32(p, 4) = vertical + emitterY;
                vertical = randomMask & rand();
                emitterY = S16(g, 24);
                __asm__("" : "=r"(vertical), "=r"(emitterY) : "0"(vertical), "1"(emitterY));
                halfMask = randomMask >> 1;
                KEEP(halfMask);
                emitterY += vertical;
                KEEP(emitterY);
                emitterY -= halfMask;
                KEEP(emitterY);
                frame.velocity.x = emitterY;
                frame.velocity.y = S16(g, 26) + (randomMask & rand()) - halfMask;
                frame.velocity.z = S16(g, 28) + (randomMask & rand()) - halfMask;
                if (U32(g, 8) & 0x4000000) {
                    frame.velocity.x -= frame.translation.x;
                    frame.velocity.y -= frame.translation.y;
                    frame.velocity.z -= frame.translation.z;
                }
                if (U32(g, 8) & 0x8000) {
                    register int32_t scale __asm__("$3") = g[43];
                    register int32_t maximum __asm__("$4");
                    if (scale > 140)
                        scale = 140;
                    maximum = 140;
                    KEEP(maximum);
                    __asm__("subu %0,%0,%1" : "=r"(maximum) : "r"(scale), "0"(maximum));
                    maximum >>= 4;
                    KEEP(maximum);
                    frame.velocity.x += D_801332FC >> maximum;
                    frame.velocity.z += D_80133304 >> maximum;
                }
                if (!(U32(g, 8) & 0x10000000)) {
                    int32_t cap = g[43] * ((uint8_t *)tex)[6] / ((uint8_t *)tex)[5];
                    explosionClip(frame.velocityPtr, (uint32_t)cap >> 1, *(Vector *volatile *)&frame.velocityPtr);
                }
                S32(p, 16) = frame.velocity.x;
                U32(p, 20) = (uint32_t)frame.velocity.y << 12;
                S32(p, 24) = frame.velocity.z;
                U32(poly, 32) = (uint32_t)rand() << 12;
                if (S16(p, 36) != textureId) {
                    S16(p, 36) = textureId;
                    sf_func_80074288(p, textureId);
                }
            }
        }
        phase = (S16(p, 38) * 2048) / S16(p, 100);
        mode = tex->options & 12;
        if (!mode) {
            register int32_t color __asm__("$2");
            color = *(volatile int32_t *)(p + 32);
            __asm__("and %0,%0,%1" : "=r"(color) : "r"(rgbMask), "0"(color));
            poly[20] = color;
            color = READ_COLOR();
            __asm__("sra %0,%0,8" : "=r"(color) : "0"(color));
            KEEP(color);
            poly[21] = color;
            color = READ_COLOR();
            __asm__("sra %0,%0,16" : "=r"(color) : "0"(color));
            KEEP(color);
            poly[22] = color;
        } else {
            register int32_t intensity __asm__("$3");
            register int32_t flicker __asm__("$7");
            register int32_t shade __asm__("$2");
            shade = explosionShade[((phase + 1024) >> 7) & 31];
            flicker = frame.flicker;
            __asm__("" : "=r"(shade), "=r"(flicker) : "0"(shade), "1"(flicker));
            shade = -shade >> 5;
            KEEP(shade);
            intensity = shade + 8;
            if (flicker) {
                shade = intensity + flicker;
                KEEP(shade);
                intensity = shade >> 1;
            }
            KEEP(intensity);
            if (mode == 8) {
                register int32_t channel __asm__("$2");
                register int32_t product __asm__("$7");
                channel = p[32];
                KEEP(channel);
                product = channel * intensity;
                KEEP(product);
                __asm__("sra %0,%1,7" : "=r"(channel) : "r"(product));
                poly[20] = channel;
                channel = READ_COLOR();
                __asm__("sra %0,%0,8" : "=r"(channel) : "0"(channel));
                product = (channel & 255) * intensity;
                KEEP(product);
                __asm__("sra %0,%1,7" : "=r"(channel) : "r"(product));
                poly[21] = channel;
                channel = (uint32_t)READ_COLOR() >> 16;
                KEEP(channel);
                product = channel * intensity;
                KEEP(product);
                __asm__("sra %0,%1,7" : "=r"(channel) : "r"(product));
                poly[22] = channel;
            } else {
                poly[20] = intensity;
                poly[21] = intensity;
                poly[22] = intensity;
            }
        }
        if (S16(p, 38) != S16(p, 100) && U32(g, 8) & 0x04000000) {
            S32(p, 0) += frame.translation.x;
            S32(p, 4) += frame.translation.y;
            S32(p, 8) += frame.translation.z;
        }
        {
            register int32_t x __asm__("$2") = S32(p, 0);
            register int32_t vx __asm__("$3") = S32(p, 16);
            register int32_t dy __asm__("$4") = S32(p, 20);
            register int32_t yStep __asm__("$3");
            register int32_t z __asm__("$4");
            register int32_t vz __asm__("$5");
            register int32_t bias __asm__("$2");
            __asm__("" : "=r"(x), "=r"(vx), "=r"(dy) : "0"(x), "1"(vx), "2"(dy));
            S32(p, 0) = x + vx;
            if (dy < 0)
                dy += 4095;
            yStep = dy >> 12;
            KEEP(yStep);
            bias = S16(g, 36);
            z = S32(p, 8);
            vz = S32(p, 24);
            __asm__("" : "=r"(bias), "=r"(z), "=r"(vz) : "0"(bias), "1"(z), "2"(vz));
            yStep += bias;
            S32(p, 8) = z + vz;
            S32(p, 4) += yStep;
        }
        prev = p;
        if (U32(g, 8) & 16) {
            S32(p, 16) -= (S32(p, 16) + 1) >> 2;
            S32(p, 20) -= (S32(p, 20) + 1) >> 2;
            S32(p, 24) -= (S32(p, 24) + 1) >> 2;
        }
advance:
        p = next;
    } while (p);
groupDone:
    U32(g, 8) &= ~0x04000000U;
#undef READ_COLOR
#undef U32
#undef S32
#undef S16
#undef KEEP
}

/* ParticleShatter: SYPHON.MAP name. Bursts six glass shards from 'src' at 'pos' (emitter height clamped to player
 * 1's floor on level 9), each with a random horizontal direction from cosTable and a depth-based brightness; records
 * the first shard as glassBreakSoundPos. Returns the particle group. */
uint8_t *ParticleShatter(uint8_t *src, int32_t *pos)
{
    typedef struct { int x; int y; int z; } Vec3;
    extern int16_t numActiveParticles;
    extern uint32_t particleInitFlag;
    extern int16_t particleInitRadius;
    extern uint8_t *glassBreakSoundPos;
    extern uint8_t sf_particle_shatter_size_8011f838;
    extern int16_t cosTable[];
    extern int16_t gSysInfo;
    extern uint8_t *gPlayerInfo[];
    extern int32_t rand(void);
    extern void ParticleInitEmitterPoint_l(Vec3 *pos) __asm__("ParticleInitEmitterPoint");
    extern void ParticleInitAngle_l(int a, int b, int c) __asm__("ParticleInitAngle");
    extern void ParticleInitLifeColor_l(int life, int color) __asm__("ParticleInitLifeColor");
    extern void ParticleInitDirection_l(int32_t *direction, int32_t spread, int32_t zero) __asm__("ParticleInitDirection");
    extern void *ParticleStart(int32_t a, int32_t b, int32_t c);
    extern void ParticleTransformWorldToScreen(void *world, Vec3 *screen);
    uint8_t *group = 0;
    uint8_t *p;
    Vec3 emit;
    Vec3 scr;
    int r;
    int flag;
    int c;
    int b;
    int x;

    if (numActiveParticles < 90) {
        emit.x = pos[0];
        emit.y = *(int16_t *)(src + 38);
        emit.z = pos[2];
        if (gSysInfo == 9 && *(int16_t *)(*(uint8_t **)(gPlayerInfo[0] + 12) + 262) < emit.y) {
            emit.y = *(int16_t *)(*(uint8_t **)(gPlayerInfo[0] + 12) + 262);
        }
        ParticleInitEmitterPoint_l(&emit);
        ParticleInitAngle_l(1365, 3, 0);
        ParticleInitLifeColor_l(8, pos[8] & 0xffffff);
        if (*(uint32_t *)(src + 8) & 1) {
            flag = 545;
        } else {
            flag = 544;
        }
        if (*(uint32_t *)(src + 8) & 0x400) {
            flag |= 0x400;
        }
        particleInitFlag = flag;
        ParticleInitDirection_l(pos + 4, 2047, 0);
        particleInitRadius = src[43] >> 1;
        group = ParticleStart(6, 7, 2);
        if (group) {
            p = *(uint8_t **)group;
            group[46] = src[46];
            group[44] = 3;
            *(int16_t *)(group + 36) = 0;
            ParticleTransformWorldToScreen(pos, &scr);
            glassBreakSoundPos = p;
            sf_particle_shatter_size_8011f838 = src[43];
            while (p) {
                r = rand();
                x = cosTable[(r >> 7) & 31];
                *(int *)(p + 20) = 0;
                *(int *)(p + 16) = (int8_t)(x >> 8);
                *(int *)(p + 24) = -cosTable[((r + 1024) >> 7) & 31] >> 8;
                c = (scr.z >> 2) - (scr.z >> 4);
                b = *(int8_t *)(group + 46) - 16;
                c += b;
                if (c < 0) {
                    c = 0;
                }
                *(int16_t *)(p + 52) = c;
                p = *(uint8_t **)(p + 12);
            }
        }
    }
    return group;
}

/* ParticleUpdateMovement: per-particle life count, colour fade, owner-frame drag, velocity integration, wind (D_801332FC/D_80133304 >> 5), gravity, spin, damping and floor handling (die / shatter, bounce with random spread, or stop). Port of the SF3 twin (SF3 claude/sf3-match-main 893a562) with SF2 wind addresses */
int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p)
{
    extern uint8_t player2UpdateFlag;
    extern int32_t D_801332FC;
    extern int32_t D_80133304;
    extern void ParticleShatter(uint8_t *group, uint8_t *p);
    int32_t alive = 1;
    uint32_t flags = *(uint32_t *)(group + 8);
    int32_t life;
    int32_t shift;
    uint8_t *obj;
    int32_t r, half, quarter, v;
    uint32_t c;

    if (player2UpdateFlag)
        return 1;
    if (!(flags & 0x100))
        (*(int16_t *)(p + 0x26))--;
    life = *(int16_t *)(p + 0x26);
    if (life == 0) {
        alive = 0;
    } else {
        if (life < group[0x2A]) {
            c = *(uint32_t *)(p + 0x20);
            *(uint32_t *)(p + 0x20) = (c & 0xFF000000) | (((c & 0xFFFFFF) - *(int32_t *)(group + 4)) & 0xFFFFFF);
        }
        if (*(uint32_t *)(group + 8) & 0x60000) {
            shift = 13;
            if (*(uint32_t *)(group + 8) & 0x40000)
                shift = 12;
            obj = *(uint8_t **)(gGobjArray[*(int16_t *)(group + 0x1E)] + 0xC);
            *(int32_t *)(p + 0) += *(int32_t *)(obj + 0x10) >> shift;
            *(int32_t *)(p + 4) += *(int32_t *)(obj + 0x14) >> shift;
            *(int32_t *)(p + 8) += *(int32_t *)(obj + 0x18) >> shift;
        }
        *(int32_t *)(p + 4) += *(int32_t *)(p + 0x14) / 4096;
        *(int32_t *)(p + 0) += *(int32_t *)(p + 0x10);
        *(int32_t *)(p + 8) += *(int32_t *)(p + 0x18);
        if (*(uint32_t *)(group + 8) & 0x8000) {
            *(int32_t *)(p + 0) += D_801332FC >> 5;
            *(int32_t *)(p + 8) += D_80133304 >> 5;
        }
        *(int32_t *)(p + 0x14) += *(int16_t *)(group + 0x24);
        *(int16_t *)(p + 0x24) += *(int8_t *)(p + 0x28);
        if (flags & 0x10) {
            *(int32_t *)(p + 0x10) -= (*(int32_t *)(p + 0x10) + 1) >> 4;
            *(int32_t *)(p + 0x18) -= (*(int32_t *)(p + 0x18) + 1) >> 4;
        }
        if (flags & 0x20)
            return alive;
        if (*(int32_t *)(p + 4) < *(int16_t *)(group + 0x26)) {
            if (flags & 0x100) {
                alive = 0;
                if (flags & 0x80)
                    ParticleShatter(group, p);
            } else if ((flags & 0x40) && *(int32_t *)(p + 0x14) > 32) {
                r = *(int16_t *)(p + 0x26);
                *(int32_t *)(p + 0x10) = (*(int32_t *)(p + 0x10) >> 1) + (rand() & r) - (r >> 1);
                *(int32_t *)(p + 0x18) = (*(int32_t *)(p + 0x18) >> 1) + (rand() & r) - (r >> 1);
                *(int32_t *)(p + 0x14) = __builtin_abs(*(int32_t *)(p + 0x14) >> ((rand() & 1) + 1)) + (rand() & (r >> 1)) - (r >> 2);
                *(int32_t *)(p + 4) = *(int16_t *)(group + 0x26);
            } else {
                *(int32_t *)(p + 4) = *(int16_t *)(group + 0x26);
                *(int32_t *)(p + 0x10) = 0;
                *(int32_t *)(p + 0x14) = 0;
                *(int32_t *)(p + 0x18) = 0;
            }
        }
    }
    return alive;
}

void particleUpdatePolyCamera2(unsigned char *particle)
{
    extern char *camera2Particle;
    EGSMiscMemcpy(camera2Particle + particle[0x29] * 96 + 12, particle + 0x38, particle[0x3b] + 1);
}

/* ParticleDisplayLine: updates (ParticleUpdateMovement, ParticleFree on death) and draws each particle of a line group as a two-colour line from its previous to its current screen position; second-player copy in multiplayer. Port of the SF3 twin (SF3 claude/sf3-match-main 893a562) with SF2's next pointer at +0x0C */
void ParticleDisplayLine(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } SfLineVec;
    typedef struct { uint32_t tag; int16_t depth; int16_t pad06; uint32_t pad08; uint32_t rgb0; int32_t xy0; uint32_t rgb1; int32_t xy1; } SfLinePoly;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern void ParticleTransformWorldToScreen(void *world, SfLineVec *screen);
    extern int32_t sfParticleMove(uint8_t *group, uint8_t *p) __asm__("ParticleUpdateMovement");
    extern void sfParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev) __asm__("ParticleFree");
    extern void particleUpdatePolyCamera2(uint8_t *p);
    SfLineVec s;
    SfLineVec tail;
    uint8_t *p;
    uint8_t *prev = 0;
    uint8_t *next;
    uint8_t *q;
    SfLinePoly *poly;
    int32_t depth;
    int32_t bias;
    uint32_t color;
    uint32_t flags;
    int32_t c2;
    int32_t xy;

    for (p = *(uint8_t **)group; p != 0; p = next) {
        next = *(uint8_t **)(p + 0x0C);
        q = p;
        if (*(int32_t *)(group + 0x34) == 7 && !sfParticleMove(group, p)) {
            sfParticleFree(group, p, prev);
            continue;
        }
        poly = (SfLinePoly *)(q + 0x30);
        if (player2UpdateFlag) {
            poly = (SfLinePoly *)(camera2Particle + q[0x29] * 96 + 4);
            tail.x = *(int16_t *)(q + 0x5C);
            tail.y = *(int16_t *)(q + 0x60);
            tail.z = *(int16_t *)(q + 0x64);
            ParticleTransformWorldToScreen(&tail, &s);
        } else {
            if (gMultiPlayerFlag) {
                *(int16_t *)(q + 0x5C) = *(int32_t *)(q + 0);
                *(int16_t *)(q + 0x60) = *(int32_t *)(q + 4);
                *(int16_t *)(q + 0x64) = *(int32_t *)(q + 8);
            }
            ParticleTransformWorldToScreen(q, &s);
        }
        if (s.z > 0) {
            poly->xy0 = -(s.y << 16) + (uint16_t)s.x;
            depth = (s.z >> 2) - (s.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
            if (depth < 0)
                depth = 0;
            poly->depth = depth;
            tail.x = *(int32_t *)(q + 0) - *(int32_t *)(q + 0x10);
            tail.y = *(int32_t *)(q + 4) - (*(int32_t *)(q + 0x14) >> 12);
            tail.z = *(int32_t *)(q + 8) - *(int32_t *)(q + 0x18);
            ParticleTransformWorldToScreen(&tail, &s);
            if (s.z > 0) {
                color = *(uint32_t *)(q + 0x20) & 0xFFFFFF;
                flags = *(uint32_t *)(group + 8);
                if (flags & 1) {
                    if (flags & 2) {
                        if (*(int16_t *)(q + 0x24) == 0) {
                            color = 0xFFFFFF;
                            poly->pad06 = 0;
                        } else {
                            poly->pad06 = 3;
                        }
                        (*(int16_t *)(q + 0x24))--;
                    } else if (!((gSystemTick[0] + q[0x29]) & 0xF)) {
                        color = 0xFFFFFF;
                    }
                }
                xy = -(s.y << 16) + (uint16_t)s.x;
                poly->rgb0 = color | 0x50000000;
                poly->xy1 = xy;
                if (*(uint32_t *)(group + 8) & 0x800) {
                    c2 = *(int32_t *)(q + 0x20) & 0xFFFFFF;
                    c2 &= 0xFEFEFE;
                    poly->rgb1 = c2 >> 1;
                } else
                    poly->rgb1 = *(uint32_t *)(q + 0x20) & 0xFFFFFF;
                if (*(uint32_t *)(group + 8) & 0x400)
                    ((uint8_t *)poly)[0xF] |= 2;
                prev = p;
            }
        }
        if (s.z <= 0) {
            if (!(*(uint32_t *)(group + 8) & 0x1000000)) {
                sfParticleFree(group, q, prev);
            } else {
                poly->xy0 = poly->xy1 = 0x4000400;
                prev = p;
            }
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            particleUpdatePolyCamera2(q);
    }
}

/* ParticleDisplayPolyFlat: updates and draws each particle of a flat group as a flat triangle around its screen position (size shift D_8011F74C = Lzc(size) - 19, 32-entry cosine table corners, blink colour 0xFF00 under flag 0x10 of MenuGlobal_80120906); second-player copy in multiplayer. Port of the SF3 twin (SF3 claude/sf3-match-main 893a562) with SF2's next pointer at +0x0C and SF2 data addresses */
void ParticleDisplayPolyFlat(uint8_t *group)
{
    typedef struct { int32_t x, y, z, pad; } SfFlatVec;
    typedef struct { uint32_t tag; int16_t depth; int16_t pad06; uint32_t pad08; uint32_t rgb; int32_t xy0, xy1, xy2; } SfFlatPoly;
    extern int32_t D_8011F74C;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern int16_t cosTable[];
    extern uint16_t MenuGlobal_80120906;
    extern int32_t Lzc(int32_t v);
    extern void ParticleTransformWorldToScreen(void *world, SfFlatVec *screen);
    extern int32_t sfParticleMove(uint8_t *group, uint8_t *p) __asm__("ParticleUpdateMovement");
    extern void sfParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev) __asm__("ParticleFree");
    extern void particleUpdatePolyCamera2(uint8_t *p);
    SfFlatVec top;
    SfFlatVec screen;
    SfFlatVec center;
    uint8_t *p = *(uint8_t **)group;
    uint8_t *prev;
    uint8_t *next;
    uint8_t *q;
    SfFlatPoly *poly;
    int32_t size = group[0x2B];
    int32_t angle;
    int32_t depth;
    int32_t bias;
    int32_t x, y;
    uint32_t color;

    ParticleTransformWorldToScreen(p, &screen);
    top.x = *(int32_t *)(p + 0);
    prev = 0;
    top.y = *(int32_t *)(p + 4) + size;
    size = screen.y;
    top.z = *(int32_t *)(p + 8);
    ParticleTransformWorldToScreen(&top, &screen);
    size = screen.y - size;
    if (group[0x2C] < size)
        size = group[0x2C];
    D_8011F74C = Lzc(size) - 19;
    while (p != 0) {
        angle = *(int16_t *)(p + 0x24);
        next = *(uint8_t **)(p + 0x0C);
        q = p;
        if (*(int32_t *)(group + 0x34) == 7 && !sfParticleMove(group, p)) {
            sfParticleFree(group, p, prev);
            p = next;
            continue;
        }
        poly = (SfFlatPoly *)(q + 0x30);
        if (player2UpdateFlag)
            poly = (SfFlatPoly *)(camera2Particle + q[0x29] * 96 + 4);
        poly->rgb = (*(uint32_t *)(q + 0x20) & 0xFFFFFF) | 0x20000000;
        if ((*(uint32_t *)(group + 8) & 1) && !((gSystemTick[0] + q[0x29]) & 0xF)) {
            color = 0xFFFFFF;
            if (MenuGlobal_80120906 & 0x10)
                color = 0xFF00;
            poly->rgb = color | 0x20000000;
        }
        ParticleTransformWorldToScreen(q, &center);
        if (center.z <= 0) {
            if (!(*(uint32_t *)(group + 8) & 0x1000000)) {
                sfParticleFree(group, q, prev);
            } else {
                poly->xy0 = poly->xy1 = poly->xy2 = 0x4000400;
                prev = p;
            }
        } else {
            if (!(*(uint32_t *)(group + 8) & 0x200)) {
                depth = (center.z >> 2) - (center.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
                if (depth < 0)
                    depth = 0;
                poly->depth = depth;
            }
            x = center.x + (cosTable[(angle >> 7) & 31] >> D_8011F74C);
            y = center.y + (-cosTable[((angle + 1024) >> 7) & 31] >> D_8011F74C);
            poly->xy0 = -(y << 16) + (uint16_t)x;
            x = center.x + (cosTable[((angle + *(int16_t *)(q + 0x2A)) >> 7) & 31] >> D_8011F74C);
            y = center.y + (-cosTable[((angle + *(int16_t *)(q + 0x2A) + 1024) >> 7) & 31] >> D_8011F74C);
            poly->xy1 = -(y << 16) + (uint16_t)x;
            x = center.x + (cosTable[((angle + *(int16_t *)(q + 0x2C)) >> 7) & 31] >> D_8011F74C);
            y = center.y + (-cosTable[((angle + *(int16_t *)(q + 0x2C) + 1024) >> 7) & 31] >> D_8011F74C);
            poly->xy2 = -(y << 16) + (uint16_t)x;
            if (*(uint32_t *)(group + 8) & 0x400)
                ((uint8_t *)poly)[0xF] |= 2;
            prev = p;
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            particleUpdatePolyCamera2(q);
        p = next;
    }
}

void particleUpdateSpriteCamera2(unsigned char *particle)
{
    struct sprite44 { int w[11]; };
    extern char *camera2Particle;
    int *sprite = (int *)(camera2Particle + particle[0x29] * 96 + 4);
    int saved = sprite[10];
    *(struct sprite44 *)sprite = *(struct sprite44 *)(particle + 0x30);
    sprite[10] = saved;
}

void particleProcessCamera2(void)
{
    extern void *camera;
    extern void *camera2;
    extern uint8_t *groupUpdateList;
    extern uint8_t player2UpdateFlag;
    extern void (*drawFunc[])(uint8_t *group);
    extern uint8_t *particleGroupPool;
    extern uint8_t *gPlayerInfo[];
    extern void EGSDisplaySetupTransformWorldToScreen(void *camera);
    extern void ParticleUpdateShell(uint8_t *group);
    int32_t i = 0;
    int32_t index;

    camera = camera2;
    EGSDisplaySetupTransformWorldToScreen(camera2);
    player2UpdateFlag = 1;
    if (groupUpdateList[0] != 255) {
        do {
            index = groupUpdateList[i];
            {
            uint8_t *group = particleGroupPool + index * 60;
            if (group[47] == 0) {
                int32_t type = *(int32_t *)(group + 56);
                if (type != 5 && drawFunc[type] != 0) {
                    if (type != 3)
                        drawFunc[type](group);
                } else if (*(int32_t *)(group + 52) == 5) {
                    ParticleUpdateShell(group);
                }
            }
            }
            if (index == groupUpdateList[i])
                i++;
        } while (groupUpdateList[i] != 255);
    }
    camera = **(void ***)(*(uint8_t **)(gPlayerInfo[0] + 32) + 224);
    player2UpdateFlag = 0;
}

/* Bulk sweep round 33: MAIN routines authored from the retail control flow. Each is compiled with
 * gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest records any
 * assembler flags. */

/* ParticleDisplayPolyFlat4: Projects a flat four-point particle group to the screen, derives a
 * screen-space scale from the group's height above its origin, then sizes, fogs and depth-sorts
 * each particle sprite (fading it over its life by the group's mode) and adds or removes the polys
 * when the group comes into or leaves view.
 * Register hints: retail keeps the scale in $s3 and the first projected top in $v0; the two local
 * register-variable hints (scale -> $19, top -> $2) reproduce that allocation and emit no
 * instructions. */
void ParticleDisplayPolyFlat4(uint8_t *group)
{
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfPfVec;
    typedef struct { int16_t m[3][3]; int32_t t[3]; } SfPfMatrix;
    typedef struct { uint32_t tag; int16_t x; int16_t y; uint8_t pad08[12]; uint8_t r; uint8_t g; uint8_t b; uint8_t pad17[5]; int16_t w; int16_t h; uint8_t pad20[4]; int32_t depth; } SfPfSprite;
    typedef struct SfPfParticle { uint8_t pad00[12]; struct SfPfParticle *next; uint8_t pad10[22]; int16_t age; uint8_t pad28[1]; uint8_t cam; uint8_t pad2a[6]; SfPfSprite sprite; uint8_t pad58[12]; int16_t life; } SfPfParticle;
    typedef struct { uint8_t pad00[4]; uint32_t mode; uint8_t pad08[2]; uint8_t size; uint8_t pad0b; } SfPfDef;
    typedef struct { int16_t *matrix; uint8_t pad04[2]; uint8_t flags; } SfPfCamera;
    extern SfPfCamera *sfPfCamera __asm__("camera");
    extern SfPfDef sfPfDefs[] __asm__("D_80114C98");
    extern uint8_t sfPfP2Flag __asm__("player2UpdateFlag");
    extern uint8_t *sfPfCam2 __asm__("camera2Particle");
    extern int16_t sfPfPosition[] __asm__("POSITION");
    extern int16_t sfPfCos[] __asm__("cosTable");
    extern void ParticleTransformWorldToScreen(void *world, SfPfVec *screen);
    extern void particleDeletePoly(SfPfParticle *p, int32_t mode);
    extern void particleAddPoly(SfPfParticle *p, int32_t mode);
    extern void ParticleFree(uint8_t *group, SfPfParticle *p, SfPfParticle *prev);
    extern void EGSDisplayFogSprite(SfPfSprite *sprite, int32_t z);
    extern void particleUpdateSpriteCamera2(SfPfParticle *p);
    auto inline int16_t originX(void) { return sfPfPosition[0] - 0xC0; }
    auto inline int16_t originY(void) { return sfPfPosition[1] - 0x78; }
    auto inline int16_t screenY(int32_t y) { y = -y; return y - originY(); }
    SfPfVec screen;
    SfPfVec pos;
    SfPfVec up;
    SfPfMatrix m;
    SfPfParticle *p;
    SfPfParticle *prev;
    SfPfSprite *sprite;
    SfPfDef *def;
    int16_t *mat;
    int32_t height;
    uint8_t infrared;
    int32_t added;
    register int32_t scale __asm__("$19");
    int32_t size;
    int32_t fog;
    int32_t depth;
    uint32_t idx;
    int32_t bias;
    int32_t sum;
    uint32_t mode;
    register int32_t top __asm__("$2");

    p = *(SfPfParticle **)group;
    idx = group[0x32];
    height = group[0x2B];
    mat = sfPfCamera->matrix;
    infrared = sfPfCamera->flags & 0x10;
    m.m[0][0] = mat[0];
    m.m[0][1] = -mat[1];
    m.m[0][2] = mat[2];
    m.m[1][0] = -mat[3];
    m.m[1][1] = mat[4];
    m.m[1][2] = -mat[5];
    m.m[2][0] = mat[6];
    m.m[2][1] = -mat[7];
    m.m[2][2] = mat[8];
    prev = 0;
    added = 0;
    up.x = m.m[0][1];
    up.y = m.m[1][1];
    up.z = m.m[2][1];
    pos.x = *(int16_t *)(group + 0xC) + ((up.x * height) >> 8);
    pos.y = *(int16_t *)(group + 0xE) + ((up.y * height) >> 8);
    pos.z = *(int16_t *)(group + 0x10) + ((up.z * height) >> 8);
    def = &sfPfDefs[idx];
    ParticleTransformWorldToScreen(&pos, &screen);
    scale = 0;
    if (screen.z > 0 && ((uint32_t)(screen.x + 0xFF) < 0x1FF || (*(uint32_t *)(group + 8) & 0x80000))) {
        scale = screen.y;
        pos.x = *(int16_t *)(group + 0xC);
        pos.y = *(int16_t *)(group + 0xE);
        pos.z = *(int16_t *)(group + 0x10);
        ParticleTransformWorldToScreen(&pos, &screen);
        if (screen.y >= scale) {
            scale = 0;
        } else {
            top = scale - screen.y;
            scale = top << 6;
            if (scale > 0x7FFF)
                scale = 0x7FFF;
        }
    }
    if (group[0x2D] == 0) {
        if (scale != 0) {
            added = 1;
            group[0x2D] = 1;
        }
    } else if (scale == 0 && !gMultiPlayerFlag) {
        for (p = *(SfPfParticle **)group; p != 0; p = p->next)
            particleDeletePoly(p, 1);
        group[0x2D] = 0;
        return;
    }
    for (; p != 0; p = p->next) {
        sprite = &p->sprite;
        if (sfPfP2Flag)
            sprite = (SfPfSprite *)(sfPfCam2 + p->cam * 96 + 4);
        sprite->tag |= 0x80000000;
        if (scale != 0) {
            ParticleTransformWorldToScreen(p, &screen);
            if (screen.z < 0x1F) {
                if (*(int16_t *)(group + 0x28) < 0 && !(*(uint32_t *)(group + 8) & 0x1000000)) {
                    ParticleFree(group, p, prev);
                    goto next;
                }
            } else {
                size = (scale * def->size) >> 4;
                sprite->x = screen.x - originX();
                sprite->y = screenY(screen.y);
                mode = def->mode & 3;
                fog = 0;
                if (mode == 2)
                    size = ((size * -sfPfCos[((((p->life - p->age) << 11) / p->life + 0x400) >> 7) & 0x1F]) >> 12) + (scale >> 2);
                else if (mode == 0)
                    size = size * (p->life - p->age) / p->life + (scale >> 1);
                else if (mode == 1)
                    size = size * (p->age + 1) / p->life;
                sprite->w = size;
                sprite->h = size;
                if (screen.z < 0x200)
                    fog = 16 - (screen.z >> 5);
                depth = ((screen.z >> 2) - (screen.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16)) + fog;
                if (depth < 0)
                    depth = 0;
                sprite->depth = depth;
                sprite->tag &= 0x7FFFFFFF;
                if (infrared) {
                    sum = sprite->r + sprite->g + sprite->b;
                    sprite->r = 0;
                    sprite->b = 0;
                    sprite->g = sum >> 2;
                }
                if (*(uint32_t *)(group + 8) & 0x400000)
                    EGSDisplayFogSprite(sprite, screen.z);
            }
        }
        prev = p;
    next:
        if (gMultiPlayerFlag && !sfPfP2Flag)
            particleUpdateSpriteCamera2(p);
    }
    if (added && !gMultiPlayerFlag) {
        for (p = *(SfPfParticle **)group; p != 0; p = p->next)
            particleAddPoly(p, 1);
    }
}

/* ParticleDisplayPolyWorld (0x800760B4): port of the SF3 routine. Walks a particle group's live
 * list (next pointer at +0x0C in SF2), transforms each particle to screen space and emits a
 * flat or textured poly, freeing particles whose movement update expires. The camera flag test
 * reads gCameraArray+6 directly. */
void ParticleDisplayPolyWorld(uint8_t *group)
{

    typedef struct { int32_t x, y, z, pad; } SfWorldVec;
    typedef struct { uint32_t rgb : 24; uint32_t code : 8; } SfRgb;
    extern uint32_t gSystemTick[];
    extern int16_t cosTable[];
    extern void EGSDisplayTransformWorldToScreen(SfWorldVec *world, SfWorldVec *screen);
    extern int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p);
    extern void ParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev);
    SfWorldVec world;
    SfWorldVec screen;
    uint8_t *next;
    uint8_t *p;
    uint8_t *prev = 0;
    uint8_t *poly = 0;
    int32_t xy1 = 0;
    int32_t xy2;
    int32_t angle;
    int32_t c, zz, cx;
    int32_t depth;
    int32_t bias;
    uint32_t code;
    uint32_t color;
    int32_t vertical = group[0x2D] == 3;

    for (p = *(uint8_t **)group; p != 0; p = next) {
        next = *(uint8_t **)(p + 0x0C);
        screen.z = 0;
        if (*(int32_t *)(group + 0x34) != 7 || ParticleUpdateMovement(group, p)) {
            angle = *(int16_t *)(p + 0x24);
            c = *(int16_t *)(p + 0x5A) * cosTable[((angle + *(int16_t *)(p + 0x58)) >> 7) & 31];
            poly = p + 0x30;
            world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x5A) * -cosTable[((angle + *(int16_t *)(p + 0x58) + 1024) >> 7) & 31]) >> 12);
            cx = c >> 12;
            zz = *(int16_t *)(p + 0x5C);
            if (vertical) {
                world.x = cx;
                world.z = zz;
            } else {
                world.z = cx;
                world.x = zz;
            }
            world.x += *(int32_t *)(p + 0);
            world.z += *(int32_t *)(p + 8);
            EGSDisplayTransformWorldToScreen(&world, &screen);
            if (screen.z > 0) {
                *(int32_t *)(poly + 0x10) = (uint16_t)screen.x - (screen.y << 16);
                c = *(int16_t *)(p + 0x5E) * cosTable[((angle + *(int16_t *)(p + 0x2A)) >> 7) & 31];
                world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x5E) * -cosTable[((angle + *(int16_t *)(p + 0x2A) + 1024) >> 7) & 31]) >> 12);
                cx = c >> 12;
                zz = *(int16_t *)(p + 0x60);
                if (vertical) {
                    world.x = cx;
                    world.z = zz;
                } else {
                    world.z = cx;
                    world.x = zz;
                }
                world.x += *(int32_t *)(p + 0);
                world.z += *(int32_t *)(p + 8);
                EGSDisplayTransformWorldToScreen(&world, &screen);
                if (screen.z > 0) {
                    c = *(int16_t *)(p + 0x62) * cosTable[((angle + *(int16_t *)(p + 0x2C)) >> 7) & 31];
                    xy1 = (uint16_t)screen.x - (screen.y << 16);
                    world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x62) * -cosTable[((angle + *(int16_t *)(p + 0x2C) + 1024) >> 7) & 31]) >> 12);
                    cx = c >> 12;
                    zz = *(int16_t *)(p + 0x64);
                    if (vertical) {
                        world.x = cx;
                        world.z = zz;
                    } else {
                        world.z = cx;
                        world.x = zz;
                    }
                    world.x += *(int32_t *)(p + 0);
                    world.z += *(int32_t *)(p + 8);
                    EGSDisplayTransformWorldToScreen(&world, &screen);
                }
            }
        }
        if (screen.z > 0) {
            depth = (screen.z >> 2) - (screen.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
            xy2 = (uint16_t)screen.x - (screen.y << 16);
            if (depth < 0)
                depth = 0;
            *(int16_t *)(poly + 4) = depth;
            if (*(uint32_t *)(group + 8) & 0x10000) {
                code = 0x24000000;
                *(int32_t *)(poly + 0x18) = xy1;
                *(int32_t *)(poly + 0x20) = xy2;
            } else {
                code = 0x20000000;
                *(int32_t *)(poly + 0x14) = xy1;
                *(int32_t *)(poly + 0x18) = xy2;
            }
            if (*(int16_t *)(p + 0x26) < group[0x2A])
                ((SfRgb *)(p + 0x20))->rgb -= *(uint32_t *)(group + 4);
            color = ((SfRgb *)(p + 0x20))->rgb;
            if ((*(uint32_t *)(group + 8) & 1) && !((gSystemTick[0] + p[0x29]) & 0xF)) {
                color = 0xFFFFFF;
                if (*(uint16_t *)(gCameraArray + 6) & 0x10)
                    color = 0xFF00;
            }
            *(uint32_t *)(poly + 0xC) = code | color;
            if (*(uint32_t *)(group + 8) & 0x400)
                poly[0xF] |= 2;
            prev = p;
        } else {
            ParticleFree(group, p, prev);
        }
    }
}

/* ParticleUpdateTracer: SYPHON.MAP name. Ages each tracer particle of the group (freeing expired ones), projects its
 * head and tail to screen space to build the line endpoints and depth-based brightness, then advances both by the
 * particle velocity. Clears tracerGroup once the group is empty. */
void ParticleUpdateTracer(uint8_t *group)
{
    typedef struct { int x; int y; int z; } Vec3;
    extern uint8_t *tracerGroup;
    extern void ParticleFree(uint8_t *group, uint8_t *particle, uint8_t *prev);
    extern void ParticleTransformWorldToScreen(void *world, Vec3 *screen);
    uint8_t *p;
    uint8_t *prev;
    uint8_t *next;
    uint8_t *t;
    Vec3 scr;
    Vec3 tail;
    int z;
    int c;
    int b;

    p = *(uint8_t **)group;
    prev = 0;
    while (p) {
        next = *(uint8_t **)(p + 12);
        t = p;
        if (--*(int16_t *)(p + 38) == 0) {
            ParticleFree(group, p, prev);
        } else {
            *(int *)(p + 72) = 0x04000400;
            *(int *)(p + 64) = 0x04000400;
            tail.x = *(int16_t *)(p + 88);
            tail.y = *(int16_t *)(p + 42);
            tail.z = *(int16_t *)(p + 44);
            ParticleTransformWorldToScreen(p, &scr);
            if (scr.z > 0) {
                *(int *)(p + 72) = (uint16_t)scr.x - (scr.y << 16);
                z = scr.z;
                ParticleTransformWorldToScreen(&tail, &scr);
                if (scr.z > 0) {
                    *(int *)(p + 64) = (uint16_t)scr.x - (scr.y << 16);
                    z = (z + scr.z) / 2;
                    c = (z >> 2) - (z >> 4);
                    b = *(int8_t *)(group + 46) - 16;
                    c += b;
                    if (c < 0) {
                        c = 0;
                    }
                    *(int16_t *)(p + 52) = c;
                }
            }
            *(int *)(t + 0) += *(int *)(t + 16);
            *(int16_t *)(t + 88) += *(int *)(t + 16);
            c = *(int *)(t + 20) / 4096;
            *(int *)(t + 4) += c;
            *(int16_t *)(t + 42) += c;
            *(int *)(t + 8) += *(int *)(t + 24);
            *(int16_t *)(t + 44) += *(int *)(t + 24);
            prev = p;
        }
        p = next;
    }
    if (*(uint8_t **)group == 0) {
        tracerGroup = 0;
    }
}

/* ParticleUpdateShell: ejected shell casings: counts down each particle's life (not on the second-player pass) and frees it at zero; projects the particle and a tail point offset along its spin angle (cosTable) into the line poly (camera2Particle copy when player2UpdateFlag is set) with a depth from the group bias; off-screen particles are freed in single player or parked at 0x4000400 in multiplayer; otherwise spins, moves, applies gravity and frees the particle (remembered in D_8011F768) below the group floor; clears shellGroup when the group empties. Port of SF3 claude/sf3-match-main ParticleUpdateShell with the SF2 particle layout (next +0x0C, velocity +0x10, poly +0x30) */
void ParticleUpdateShell(struct SfShellGroup { uint8_t *first; uint8_t pad04[0x24 - 0x04]; int16_t gravity; int16_t floor; uint8_t pad28[6]; int8_t bias; } *group)
{
    typedef struct { int32_t x, y, z, pad; } SfShellVec;
    typedef struct SfShellParticle {
        int32_t x, y, z;
        struct SfShellParticle *next;
        int32_t vx, vy, vz;
        uint32_t colour;
        uint32_t pad20;
        int16_t angle;
        int16_t life;
        int8_t spin;
        uint8_t index;
        uint8_t pad2a[6];
        uint8_t poly[0x44];
    } SfShellParticle;
    extern uint8_t player2UpdateFlag;
    extern uint8_t *camera2Particle;
    extern int16_t cosTable[];
    extern SfShellParticle *D_8011F768;
    extern int32_t shellGroup;
    extern void EGSDisplayTransformWorldToScreen(void *world, SfShellVec *screen);
    extern void sfParticleFree(struct SfShellGroup *group, SfShellParticle *p, SfShellParticle *prev) __asm__("ParticleFree");
    extern void sfUpdatePolyCamera2(SfShellParticle *p) __asm__("particleUpdatePolyCamera2");
    SfShellVec s;
    SfShellVec tail;
    SfShellParticle *p;
    SfShellParticle *prev = 0;
    SfShellParticle *next;
    SfShellParticle *q;
    uint8_t *poly;
    int32_t depth;
    int32_t bias;

    for (p = (SfShellParticle *)group->first; p != 0; p = next) {
        next = p->next;
        q = p;
        if (!player2UpdateFlag)
            p->life--;
        poly = p->poly;
        if (p->life == 0) {
            sfParticleFree(group, p, prev);
            continue;
        }
        tail.x = p->x + (cosTable[(p->angle >> 7) & 31] >> 10);
        tail.y = p->y;
        tail.z = p->z + (-cosTable[((p->angle + 1024) >> 7) & 31] >> 10);
        if (player2UpdateFlag)
            poly = camera2Particle + p->index * 96 + 4;
        EGSDisplayTransformWorldToScreen(p, &s);
        if (s.z > 0) {
            *(int32_t *)(poly + 0x14) = -(s.y << 16) + (uint16_t)s.x;
            EGSDisplayTransformWorldToScreen(&tail, &s);
            if (s.z > 0) {
                *(int32_t *)(poly + 0x10) = -(s.y << 16) + (uint16_t)s.x;
                depth = (s.z >> 2) - (s.z >> 4) + (bias = group->bias - 16);
                if (depth < 0)
                    depth = 0;
                *(int16_t *)(poly + 4) = depth;
            }
        }
        if (s.z <= 0) {
            if (!gMultiPlayerFlag) {
                sfParticleFree(group, q, prev);
            } else {
                *(int32_t *)(poly + 0x10) = *(int32_t *)(poly + 0x14) = 0x4000400;
                prev = p;
            }
        } else if (!player2UpdateFlag) {
            p->angle += p->spin;
            p->x += p->vx;
            p->vy += group->gravity;
            p->y += p->vy >> 12;
            p->z += p->vz;
            if (p->y < group->floor) {
                sfParticleFree(group, p, prev);
                D_8011F768 = p;
            } else {
                prev = p;
            }
        }
        if (gMultiPlayerFlag && !player2UpdateFlag)
            sfUpdatePolyCamera2(q);
    }
    if (group->first == 0)
        shellGroup = 0;
}

void ssUpdateAndDisplay(void)
{
    extern uint8_t *groupUpdateList;
    extern uint8_t *particleGroupPool;
    extern void (*updateFunc[])(uint8_t *);
    extern void (*drawFunc[])(uint8_t *);
    int i = 0;

    while (groupUpdateList[i] != 255) {
        int id = groupUpdateList[i];
        uint8_t *group = particleGroupPool + id * 60;
        if (group[47]) {
            group[47]--;
        } else {
            int state = *(int *)(group + 52);
            if (state != 7) {
                if ((unsigned int)(state - 1) < 2) {
                    SysPostMessage(9, 5, 0, *(short *)(group + 40), 0, 0, 0, 0);
                } else {
                    updateFunc[state](group);
                }
            }
            if (*(int *)(group + 56) != 5 && drawFunc[*(int *)(group + 56)]) {
                drawFunc[*(int *)(group + 56)](group);
            }
        }
        if (id == groupUpdateList[i]) {
            i++;
        }
    }
}

void ParticleUpdateFireLight(void)
{
    extern uint8_t *fireLightGroup;
    extern uint8_t *prevFireLightGroup;
    extern int16_t fireLightScale;
    extern int32_t fireLightPos[];
    extern uint8_t mPointSrcLights[];
    extern uint8_t gMultiPlayerFlag_l[] __asm__("gMultiPlayerFlag");
    extern uint8_t sf_particle_update_fire_light_fader_8011f750;
    extern uint8_t sf_particle_update_fire_light_blast_mark_flag_8011f751;
    extern int rand(void);
    extern void EGSDisplayPointSourceParams_l(uint8_t *light, int32_t radius, uint32_t color) __asm__("EGSDisplayPointSourceParams");
#define fader sf_particle_update_fire_light_fader_8011f750
#define blastMarkFlag sf_particle_update_fire_light_blast_mark_flag_8011f751
    int32_t v;
    uint32_t color;

    if (fireLightGroup != prevFireLightGroup) {
        blastMarkFlag = 0;
        if (fireLightGroup != 0) {
            if (prevFireLightGroup == 0) {
                if (*(int32_t *)(mPointSrcLights + 56) == 0)
                    EGSDisplayPointSourceOn((uint32_t *)(mPointSrcLights + 56));
                fader = 4;
            }
        } else {
            fader = 16;
        }
        prevFireLightGroup = fireLightGroup;
    }
    if (fireLightGroup != 0) {
        if (fader != 0)
            fader--;
        v = ((4 - fader) << 5) + (rand() & 0x1F);
        color = (((v >> 1) + (rand() & 0x1F)) << 8) + v;
        fader = 4;
        if (*(uint32_t *)(fireLightGroup + 8) & 0x100000) {
            if (gMultiPlayerFlag_l[0] == 0)
                color |= 0x80000000;
            *(uint32_t *)(fireLightGroup + 8) &= ~0x100000;
            blastMarkFlag = 1;
        }
        EGSDisplayPointSourceParams_l(mPointSrcLights + 56, fireLightScale * 2 + 100, color);
        EGSFrameSetPosition(*(SfFrame **)(mPointSrcLights + 100), 0, (uint32_t *)fireLightPos);
    } else {
        if (fader != 0) {
            v = fader * 8 + 15;
            fader--;
            EGSDisplayPointSourceParams_l(mPointSrcLights + 56, fireLightScale * 2 + 100, ((v >> 1) << 8) + v);
        }
        if (fader == 0 && *(int32_t *)(mPointSrcLights + 56) != 0) {
            EGSDisplayPointSourceOff((uint32_t *)(mPointSrcLights + 56));
            prevFireLightGroup = 0;
        }
    }
#undef fader
#undef blastMarkFlag
}

/* ===== ParticleUpdate (SF2 0x80076CFC) ===== */
/* ParticleUpdate: per-frame particle system update. Caches the player (and, in two-player games, player 2)
 * camera frames, posts the player-hit reaction message unless the player is in a hit/stun state, updates
 * damage packets and the fire light, then while particle groups are active: runs ParticleWind, retires
 * finished mode-6 groups (light off, explosion or gas-cloud damage, plus the level-20 overlay hook),
 * updates grenade-launcher groups, places the taser/weapon tip light (D_8012FC2C) or fades the point light,
 * caches the floor height, sets up the world-to-screen transform, runs ssUpdateAndDisplay on the
 * scratchpad stack, plays queued glass/hit songs (rate-limited by sfPuExeTick) and processes camera 2.
 * Port of the matched SF3 reconstruction (SF3 src/recovered/particle_update.c) with SF2 offsets and
 * names. SYPHON.MAP name. */
void ParticleUpdate(void)
{
    typedef struct { int32_t x, y, z; } SfPuVec;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    extern int32_t sfPuExeTick __asm__("gExeTick");
    extern uint8_t player2UpdateFlag;
    extern uint8_t **camera;
    extern uint8_t *camera2;
    extern int32_t D_8011F768;
    extern int32_t glassBreakSoundPos;
    extern int16_t sfPuHitMsg __asm__("D_8011F83C");
    extern uint8_t *sfPuHitTarget __asm__("D_8011F804");
    extern int16_t numActiveGroups;
    extern uint8_t sfPuWindOff __asm__("D_8011F7E8");
    extern uint8_t *groupUpdateList;
    extern uint8_t *particleGroupPool;
    extern int16_t particleTaserState;
    extern int16_t particleFloorY;
    extern uint8_t sfPuSongCount __asm__("D_8011F7E0");
    extern uint8_t sfPuShatterSize __asm__("sf_particle_shatter_size_8011f838");
    extern int32_t sfPuSongTick __asm__("D_8011F7D4");
    extern int16_t sfPuLevel __asm__("gSysInfo");
    extern SfPuVec D_8012FC2C;
    extern uint32_t D_8012FC3C[];
    extern struct { int32_t on; uint32_t snd[9]; } mPointSrcLights;
    extern int32_t D_80133374;
    extern SfFrame *D_8013337C;
    extern void DamagePacketUpdate(void);
    extern void ParticleUpdateFireLight(void);
    extern void ParticleWind(void);
    extern void ParticleFree(uint8_t *p, int32_t a, int32_t b);
    extern void DamageExplosion(int32_t id, SfPuVec *pos, int32_t mode);
    extern void func_8014C64C(SfPuVec *pos);
    extern void ParticleFireHide(int32_t id);
    extern void ParticleGroupFree(uint8_t *p);
    extern void DamageGasCloud(int32_t id, SfPuVec *pos, int32_t a, int32_t b);
    extern void ParticleUpdateGrenadeLauncher(uint8_t *p);
    extern void WeaponGetTip(uint8_t *obj, SfPuVec *pos);
    extern void EGSDisplaySetupTransformWorldToScreen(uint8_t **cam);
    extern void ssUpdateAndDisplay(void);
    extern void SysPlaySong(int32_t a, int32_t b, int32_t c, int32_t d);
    extern void particleProcessCamera2(void);
    auto inline uint8_t isHit(int32_t e);
    auto inline void getPos(uint8_t *o, SfPuVec *v);
    uint8_t *player = gPlayerInfo;
    uint8_t *p;
    int32_t i;
    int32_t e;
    int32_t h;
    int32_t id;
    int32_t kind;
    int32_t vol;
    SfPuVec pos;
    SfPuVec a;
    SfPuVec b;
    auto inline void getPos(uint8_t *o, SfPuVec *v)
    {
        v->x = *(int32_t *)(o + 0x14);
        v->y = *(int32_t *)(o + 0x18);
        v->z = *(int32_t *)(o + 0x1C);
        v->y = -v->y;
    }
    auto inline uint8_t isHit(int32_t e)
    {
        int32_t r = 0;
        if (e == 15 || e == 16 || e == 13 || e == 14 || e == 32)
            r = 1;
        return r;
    }

    camera = **(uint8_t ****)(*(uint8_t **)(player + 0x20) + 0xE0);
    player2UpdateFlag = 0;
    if (gMultiPlayerFlag)
        camera2 = **(uint8_t ***)(*(uint8_t **)(gPlayer2Info + 0x20) + 0xE0);
    D_8011F768 = 0;
    glassBreakSoundPos = 0;
    if (sfPuHitMsg && sfPuHitTarget && *(int16_t *)(*(uint8_t **)(player + 0x18) + 8) > 0) {
        if (*(int32_t *)(*(uint8_t **)(player + 0x20) + 0x204)) {
            if (isHit(*(int32_t *)(*(uint8_t **)(player + 0x20) + 0xCC)))
                goto skip;
        }
        SysPostMessage(0x18, 4, *(int16_t *)(player + 2), *(int16_t *)(sfPuHitTarget + 0x28), 0, 0, 0, 0);
    }
skip:
    DamagePacketUpdate();
    ParticleUpdateFireLight();
    if (numActiveGroups > 0) {
        if (!sfPuWindOff)
            ParticleWind();
        for (i = 0; groupUpdateList[i] != 0xFF; i++) {
            p = particleGroupPool + groupUpdateList[i] * 0x3C;
            if (*(int32_t *)p != 0) {
                if (p[0x2F] == 0) {
                    if (*(int16_t *)(p + 0x20) != 0) {
                        if (*(int32_t *)(p + 0x34) == 6) {
                            id = *(int16_t *)(p + 0x22);
                            kind = *(int16_t *)(p + 0x28);
                            pos.x = *(int16_t *)(p + 0xC);
                            pos.y = *(int16_t *)(p + 0xE);
                            pos.z = *(int16_t *)(p + 0x10);
                            ParticleFree(p, *(int32_t *)p, 0);
                            i--;
                            if (mPointSrcLights.snd[0]) {
                                EGSDisplayPointSourceOff(mPointSrcLights.snd);
                            }
                            if (kind) {
                                e = 1;
                                if (gMultiPlayerFlag)
                                    e = 3;
                                DamageExplosion(id, &pos, e);
                                if (sfPuLevel == 20)
                                    func_8014C64C(&pos);
                            } else {
                                ParticleFireHide(*(int16_t *)(p + 0x1E));
                                ParticleGroupFree(p);
                                DamageGasCloud(id, &pos, 0, 0x1C);
                            }
                        }
                        *(int16_t *)(p + 0x20) = 0;
                    }
                } else if (*(int32_t *)(p + 0x34) == 6) {
                    ParticleUpdateGrenadeLauncher(p);
                }
            }
        }
        if (particleTaserState) {
            if (*(int32_t *)(*(uint8_t **)(player + 0x20) + 0x204) == 0) {
                WeaponGetTip(player, &D_8012FC2C);
            } else {
                getPos(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 0x18) + 0x2C), &D_8012FC2C);
                getPos(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(player + 8) + 0x18) + 0x14), &a);
                D_8012FC2C.x += D_8012FC2C.x - a.x;
                D_8012FC2C.y -= 64;
                D_8012FC2C.z += D_8012FC2C.z - a.z;
                getPos(*camera, &b);
                getPos(**(uint8_t ***)(*(uint8_t **)(player + 8) + 0x18), &a);
                D_8012FC2C.x += b.x - a.x;
                D_8012FC2C.z += b.z - a.z;
            }
            EGSFrameSetPosition(D_8013337C, 0, D_8012FC3C);
        } else if (mPointSrcLights.on && mPointSrcLights.snd[0]) {
            vol = D_80133374 - (D_80133374 >> 3);
            EGSDisplayPointSourceParams((uint8_t *)mPointSrcLights.snd, 300, (vol << 16) + ((vol >> 1) << 8) + (vol >> 1));
            D_80133374 = vol;
            if (vol < 16)
                EGSDisplayPointSourceOff(mPointSrcLights.snd);
        }
        h = *(int16_t *)(*(uint8_t **)(player + 0xC) + 0x10A);
        if (h >= -31999)
            particleFloorY = h;
        EGSDisplaySetupTransformWorldToScreen(camera);
        SF_SCRATCHPAD_CALL(ssUpdateAndDisplay());
        if (D_8011F768)
            SysPlaySong(2, 0x17, 0, D_8011F768);
        if (glassBreakSoundPos && !(sfPuExeTick & 1) && sfPuSongCount < 2) {
            if (sfPuShatterSize >= 9)
                SysPlaySong(0, 0x13, 0, glassBreakSoundPos);
            else
                SysPlaySong(0, 0x12, 0, glassBreakSoundPos);
            sfPuSongCount++;
            sfPuSongTick = sfPuExeTick;
        }
        if (sfPuSongCount && (uint32_t)(sfPuExeTick - sfPuSongTick) > 20)
            sfPuSongCount = 0;
        if (gMultiPlayerFlag)
            particleProcessCamera2();
    }
    SysPostMessage(0xE, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

void ParticleHotbox(int *box, int flag)
{
    struct vec4 { int w[4]; };
    extern unsigned char particleHotboxFlag;
    extern struct vec4 particleHotboxPos;
    extern int particleHotboxDepth;
    extern int particleHotboxWidth;
    particleHotboxFlag = flag;
    if (flag) {
        particleHotboxPos = *(struct vec4 *)(box + 1);
        if (box[13] > box[15]) {
            particleHotboxDepth = box[13];
            particleHotboxWidth = box[15];
        } else {
            particleHotboxDepth = box[15];
            particleHotboxWidth = box[13];
        }
    }
}

int particleWeatherZOffset(int *pos, int *dir)
{
    extern unsigned char particleHotboxFlag;
    extern int particleHotboxPos[];
    extern int particleHotboxDepth;
    extern int particleInHotboxCounter;
    extern int sf_weather_z_offset_8011f16c;
    extern int SquareRoot0(int);
    int target;
    if (particleHotboxFlag) {
        int dx = pos[0] - particleHotboxPos[0];
        int dz = pos[2] - particleHotboxPos[2];
        if (dir[0] * dx + dir[2] * dz <= 0)
            target = particleHotboxDepth;
        else {
            target = (particleHotboxDepth >> 1) - SquareRoot0(dx * dx + dz * dz);
            if (target < 0)
                target = 0;
            target += 1000;
        }
        if (sf_weather_z_offset_8011f16c < target)
            sf_weather_z_offset_8011f16c += 200;
        else
            sf_weather_z_offset_8011f16c = target;
        if (particleInHotboxCounter < 255)
            particleInHotboxCounter++;
    } else {
        sf_weather_z_offset_8011f16c -= 200;
        if (sf_weather_z_offset_8011f16c < 0)
            sf_weather_z_offset_8011f16c = 0;
        particleInHotboxCounter = 0;
    }
    return sf_weather_z_offset_8011f16c;
}

/* Bulk sweep round 32: MAIN routines ported from the SF3 decomp with SF2 symbols and structure offsets.
 * Each is compiled with gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest
 * records any assembler flags. */

/* ParticleFloorObjDispatch: Message handler for particle floor objects: messages 16/17 set or clear the particle floor
 * override height from the object, 39/40 read and write its flag byte, and init (2) creates the virtual object. */
void ParticleFloorObjDispatch(void *msg_arg)
{
    typedef struct {
        uint16_t type;
        uint16_t pad2;
        int32_t sender;
        int32_t id;
        int32_t data;
        uint8_t *gobj;
    } PfoMsg;
    extern int32_t sf_particle_find_floor_override_8011f7c8;
    extern void VIRTUALObjInit(uint8_t *info, int32_t id, int32_t cls);
    PfoMsg *msg = msg_arg;

    uint8_t *base = gameObjectsInfo;
    int16_t sid = msg->id;
    uint8_t *info = base + sid * 76;
    uint8_t *obj = info;
    int32_t id = msg->id;
    int32_t cls = base[msg->id * 76 + 42];

    if (msg->type == 16) {
        if (!(info[36] & 4)) {
            sf_particle_find_floor_override_8011f7c8 = *(int32_t *)(msg->gobj + 8) - (*(int32_t *)(msg->gobj + 56) >> 1);
            info[36] |= 4;
        }
    } else if (msg->type == 17) {
        if (info[36] & 4) {
            sf_particle_find_floor_override_8011f7c8 = 0x80000001;
            info[36] &= ~4;
        }
    } else if (msg->type == 39) {
        *(int32_t *)msg->data = info[36];
    } else if (msg->type == 40) {
        int32_t v = *(int32_t *)msg->data;

        info[36] = v;
        if (v & 4)
            info[36] = v & ~4;
    } else if (msg->type == 2) {
        VIRTUALObjInit(obj, id, cls);
    }
}
