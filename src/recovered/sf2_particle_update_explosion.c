#include "sf/recovered.h"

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
