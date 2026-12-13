#include "sf/recovered.h"

/* ParticleUpdateTaser (SF2 0x8006E548, 2712 bytes; SYPHON.MAP name, prototype 0x8006D8EC, 2704 B): per-frame update of the
 * taser arc particle chain. Port of the SF3 twin (SF3 0x80070938, also 2712 bytes, D:/Claude/SF3 claude-main
 * src/recovered/particle_update_taser.c) to SF2's symbols: the particle 'next' link is at +12 in SF2 (+28 in SF3), and the
 * tip/start/direction vectors and taser state words are SF2's D_ addresses. Natural C, no forcing. The point-source call
 * uses an int32 local declaration of EGSDisplayPointSourceParams (the shared header types its second argument int16_t),
 * as sf2_particle_update_fire_light.c does. */

/* ParticleUpdateTaser: taser arc chain update (wave/spiral offsets per segment, line colours, screen transform, wall hit) */
typedef struct { int32_t x, y, z, pad; } TaserVector; typedef struct TaserParticle TaserParticle; typedef struct { uint8_t pad00[4]; int16_t depth; uint8_t pad06[6]; uint32_t color0, xy0, color1, xy1; } TaserLine; struct TaserParticle { uint8_t pad00[12]; TaserParticle *next; uint8_t pad10[22]; int16_t life; uint8_t pad28[8]; TaserLine line; }; typedef struct { TaserParticle *first; uint8_t pad04[42]; int8_t depthBias; } TaserGroup; extern int16_t particleTaserState; extern uint8_t *taserShooter; extern int16_t gTaserGobjID; extern uint8_t *gPlayerInfo[]; extern TaserVector D_8012FC2C, D_8012FC3C; extern int32_t D_8012FC4C[4]; extern uint8_t D_80133350[]; extern TaserGroup *D_8011F794; extern int16_t D_8011F79C, D_8011F79E, D_8011F7A0; extern int32_t D_8011F72C, D_8011F730, D_8011F734; extern uint8_t D_8011F7A3; extern int16_t numActiveParticles; extern void EGSDisplayPointSourceParams_l(void *light, int32_t radius, int32_t color) __asm__("EGSDisplayPointSourceParams"); extern void ParticleTaserGetDestination(uint8_t *target, TaserVector *out); extern void NPCSoundGobj(int32_t sound, int32_t id, int32_t arg, int32_t arg2); extern void ParticleFree(TaserGroup *group, TaserParticle *particle, TaserParticle *previous); extern void EGSDisplayTransformWorldToScreen(TaserVector *point, TaserVector *out); extern void *ParticleHitWall(int32_t id, TaserVector *point, int32_t *direction, int32_t color); void ParticleUpdateTaser(uint8_t *unusedGroup)
{
    TaserParticle *previous = 0;
    uint8_t *target = 0;
    int32_t color = 100;
    int32_t index = 0;
    TaserVector screen;
    TaserVector last;
    TaserVector point;
    TaserVector direction;
    TaserParticle *particle;
    TaserLine *line;
    int16_t remaining;
    int32_t x, y, z;
    int32_t arcPhase, arcStep;
    int32_t waveX, waveY;
    int32_t wavePhase, spiralPhase, waveStep;
    int32_t xAmplitude, yAmplitude;
    int32_t vertical, ripple, verticalRipple;
    int32_t oldDepth, depth, brightness;

    if (particleTaserState != 3 && *(int16_t *)(*(uint8_t **)(taserShooter + 24) + 8) <= 0)
        particleTaserState = 3;
    if (gTaserGobjID >= 0)
        target = (uint8_t *)gGobjArray[gTaserGobjID];
    if (particleTaserState != 3)
        ParticleTaserGetDestination(target, &D_8012FC3C);
    direction.x = D_8012FC2C.x - D_8012FC3C.x;
    direction.y = D_8012FC2C.y - D_8012FC3C.y;
    direction.z = D_8012FC2C.z - D_8012FC3C.z;
    GTEMath_VectorNormal((uint32_t *)&direction, (uint32_t *)&direction);
    D_8012FC4C[0] = -direction.x >> 4;
    D_8012FC4C[1] = -direction.y >> 4;
    D_8012FC4C[2] = -direction.z >> 4;
    EGSDisplayPointSourceParams_l(D_80133350, rand() % 64 + 90, ((rand() & 127) + 127) << 16);
    particle = D_8011F794->first;
    point = D_8012FC2C;
    remaining = D_8011F79E;
    if (remaining > 0) {
        int32_t segments;
        remaining--;
        arcPhase = 512;
        arcStep = ((D_8011F79C - remaining) << 5) / D_8011F79C;
        segments = D_8011F7A0;
        D_8011F79E = remaining;
        waveY = 0;
        D_8011F72C = segments * 2;
        waveX = D_8011F72C;
        D_8011F730 = 0;
        D_8011F734 = 0;
        D_8012FC3C.x = remaining * D_8012FC2C.x / D_8011F79C + (D_8011F79C - remaining) * D_8012FC3C.x / D_8011F79C;
        D_8012FC3C.y = remaining * D_8012FC2C.y / D_8011F79C + (D_8011F79C - remaining) * D_8012FC3C.y / D_8011F79C;
        D_8012FC3C.z = remaining * D_8012FC2C.z / D_8011F79C + (D_8011F79C - remaining) * D_8012FC3C.z / D_8011F79C;
        if (particleTaserState == 3) {
            D_8011F79E = 0;
        } else if (remaining <= 0) {
            int32_t playerId;
            D_8011F730 = waveX + segments;
            if ((rand() & 3) == 0)
                D_8011F730 = -D_8011F730;
            playerId = *(int16_t *)(gPlayerInfo[0] + 2);
            particleTaserState = 2;
            NPCSoundGobj(1, playerId, (int32_t)&D_8012FC3C, 480);
        }
    } else {
        if (particleTaserState == 1) {
            int32_t playerId;
            playerId = *(int16_t *)(gPlayerInfo[0] + 2);
            particleTaserState = 2;
            NPCSoundGobj(1, playerId, (int32_t)&D_8012FC3C, 480);
        }
        arcPhase = 512;
        arcStep = 32;
        if (D_8011F72C > 0)
            D_8011F72C -= D_8011F72C >> 4;
        if (D_8011F730 > 0)
            D_8011F730 -= D_8011F72C >> 4;
        waveX = D_8011F72C * rsin(D_8011F734) >> 12;
        waveY = D_8011F730 * rsin(D_8011F734) >> 12;
        D_8011F734 += ((D_8011F7A0 >> 1) << 12) / 360;
    }
    wavePhase = (gSystemTick[0] & 127) * (128 - (D_8011F7A0 >> 1));
    spiralPhase = wavePhase;
    waveStep = ((D_8011F7A0 >> 2) << 12) / 360;
    while (particle != 0) {
        TaserParticle *next = particle->next;
        if (particleTaserState == 3) {
            if (--particle->life == 0) {
                ParticleFree(D_8011F794, particle, previous);
                D_8011F730 = 256;
            } else {
                previous = particle;
            }
        }
        if (particle->life != -32768) {
            line = &particle->line;
            if (index < 8) {
                xAmplitude = waveX;
                yAmplitude = waveY / (8 - index);
            } else if (index >= 30 && particleTaserState == 2) {
                xAmplitude = waveX >> ((index - 29) * 2);
                yAmplitude = waveY >> ((index - 29) * 2);
            } else {
                xAmplitude = waveX;
                yAmplitude = waveY;
            }
            last = point;
            x = (31 - index) * D_8012FC2C.x / 31 + index * D_8012FC3C.x / 31;
            y = (31 - index) * D_8012FC2C.y / 31 + index * D_8012FC3C.y / 31;
            z = (31 - index) * D_8012FC2C.z / 31 + index * D_8012FC3C.z / 31;
            arcPhase += arcStep;
            point.x = x + ((yAmplitude / 16) * rsin(spiralPhase) >> 12);
            point.z = z + ((yAmplitude / 16) * rcos(spiralPhase) >> 12);
            vertical = xAmplitude * (rsin(arcPhase) - rsin(512)) >> 12;
            ripple = yAmplitude * rsin(wavePhase) >> 12;
            verticalRipple = ripple / 16;
            wavePhase += waveStep;
            spiralPhase += waveStep * 2;
            point.y = y + (vertical + verticalRipple);
            line->color0 = ((color << 16) + (color << 8) + color) | 0x50000000;
            brightness = vertical + ripple;
            if (brightness <= 0) {
                color = (brightness >> 1) + 100;
            } else {
                color = brightness + 100;
                if (color >= 201)
                    color = 255;
            }
            if (color < 0)
                color = 0;
            line->color1 = (color << 16) + (color << 8) + color;
            EGSDisplayTransformWorldToScreen(&last, &screen);
            oldDepth = screen.z;
            if (oldDepth > 0) {
                line->xy0 = (uint16_t)screen.x - ((uint32_t)screen.y << 16);
                EGSDisplayTransformWorldToScreen(&point, &screen);
                if (screen.z > 0) {
                    int32_t depthSum, depthBias;
                    line->xy1 = (uint16_t)screen.x - ((uint32_t)screen.y << 16);
                    depthSum = screen.z + oldDepth;
                    depthBias = D_8011F794->depthBias - 16;
                    depth = depthSum >> 3;
                    depth -= depthSum >> 5;
                    depth += depthBias;
                    if (depth < 0)
                        depth = 0;
                    line->depth = depth;
                } else {
                    line->xy0 = line->xy1 = 0x04000400;
                }
            } else {
                line->xy0 = line->xy1 = 0x04000400;
            }
            previous = particle;
        }
        particle = next;
        index++;
    }
    if (D_8011F794->first == 0)
        particleTaserState = 0;
    else if (particleTaserState == 2 && D_8011F7A3 != 25 && numActiveParticles < 96)
        ParticleHitWall(-1, &point, D_8012FC4C, 0xFFC8C8);
}
