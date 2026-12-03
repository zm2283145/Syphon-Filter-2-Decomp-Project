#include "sf/recovered.h"

void ParticleUpdateGrenadeLauncher(uint8_t *particle)
{
    extern int rsin(int a);
    extern int rand(void);
    extern void ParticleHitWall(int id, int32_t *pos, int32_t *dir, int color);
    extern int32_t mPointSrcLights[];
    extern void EGSDisplayPointSourceOn_l(int32_t *light) __asm__("EGSDisplayPointSourceOn");
    extern void EGSDisplayPointSourceParams_l(int32_t *light, int radius, int color) __asm__("EGSDisplayPointSourceParams");
    extern void EGSFrameSetPosition_l(void *frame, int mode, int32_t *pos) __asm__("EGSFrameSetPosition");
    extern void ParticleInitDirectionZero(void);
    extern int32_t particleInitFlag;
    extern void ParticleInitLifeColorNoInfrared_l(int life, int color) __asm__("ParticleInitLifeColorNoInfrared");
    extern void ParticleInitEmitterPoint(int32_t *pos);
    extern void ParticleInitEffectTexture(int type, int color, int flags);
    int32_t *data = *(int32_t **)particle;
    int32_t pos[4];
    int s;

    data[0] += data[4];
    data[1] += data[5];
    data[2] += data[6];
    s = *(int16_t *)(particle + 36) * rsin(*(int16_t *)((uint8_t *)data + 36));
    *(int16_t *)((uint8_t *)data + 36) += *(int16_t *)((uint8_t *)data + 42);
    pos[0] = data[0] >> 12;
    pos[1] = (data[1] + s) >> 12;
    pos[2] = data[2] >> 12;
    if (*(int16_t *)(particle + 40) != 0) {
        int color = (((rand() & 0x7f) + 32) << 8) + 255;
        ParticleHitWall(-1, pos, data + 4, color);
        if (mPointSrcLights[1] == 0) {
            EGSDisplayPointSourceOn_l(&mPointSrcLights[1]);
            mPointSrcLights[0] = 0;
        }
        EGSDisplayPointSourceParams_l(&mPointSrcLights[1], 100, color);
        EGSFrameSetPosition_l(*(void **)&mPointSrcLights[12], 0, pos);
    } else {
        ParticleInitDirectionZero();
        particleInitFlag = 0;
        ParticleInitLifeColorNoInfrared_l(16, 0x808080);
        ParticleInitEmitterPoint(pos);
        ParticleInitEffectTexture(14, 204, -1);
    }
}
