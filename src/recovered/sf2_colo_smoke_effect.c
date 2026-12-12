#include "sf/recovered.h"

void SF2Mission_ColoSmokeEffect(uint8_t *object)
{
    extern void ParticleSmoke(int32_t owner, int32_t *position,
                              const void *preset, int32_t scale, int32_t flags);
    extern void GameCameraShakeStop(uint8_t *shake);
    extern void SysStopSong(int32_t bank, int32_t song);
    extern int32_t mColoSmokeState;
    extern uint8_t mColoSmokePreset[], mColoShake[];
    int32_t point[4];
    register uint8_t *graphics __asm__("$2");
    register uint8_t *model __asm__("$3");
    register int32_t owner __asm__("$4");
    register int32_t *position __asm__("$5");
    register const uint8_t *preset __asm__("$6");
    register int32_t scale __asm__("$7");
    register int32_t x __asm__("$2");
    int32_t y, z;

    graphics = *(uint8_t **)(object + 8);
    owner = -1;
    __asm__("" : "=r"(graphics), "=r"(owner) : "0"(graphics), "1"(owner));
    model = *(uint8_t **)(graphics + 12);
    __asm__ volatile("" : "=r"(model) : "0"(model));
    position = point;
    __asm__ volatile("" : "=r"(position) : "0"(position));
    x = *(int32_t *)(model + 20);
    __asm__ volatile("" : "=r"(x) : "0"(x));
    preset = mColoSmokePreset;
    __asm__ volatile("" : "=r"(preset) : "0"(preset));
    point[0] = x;
    __asm__ volatile("" : : "m"(point[0]));
    y = *(int32_t *)(model + 24);
    __asm__ volatile("" : "=r"(y) : "0"(y));
    scale = 4096;
    __asm__("" : "=r"(y), "=r"(scale) : "0"(y), "1"(scale));
    mColoSmokeState = 0;
    point[1] = y;
    __asm__ volatile("" : : "m"(point[1]));
    z = *(int32_t *)(model + 28);
    point[1] = -y;
    point[2] = z;
    ParticleSmoke(owner, position, preset, scale, 0);
    GameCameraShakeStop(mColoShake);
    SysStopSong(0, 11);
}
