#include "sf/recovered.h"

/* Name and callee names from the SF2 prototype SYPHON.MAP (prototype 0x8009005C, retail 0x80094C24, 600 bytes; SF2 player record stride 0x55C, camera at +0xE0). */

void CollisionGobjRegisterShake(uint8_t *gobj, int32_t *force, int32_t threshold)
{
    extern uint8_t *gPlayerGobj1[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayerGobj2[] __asm__("gPlayerInfo+0x55C");
    extern uint8_t *gPlayerCamera1[] __asm__("gPlayerInfo+0xE0");
    extern uint8_t *gPlayerCamera2[] __asm__("gPlayerInfo+0x63C");
    extern uint8_t gMultiPlayerFlag_far[] __asm__("gMultiPlayerFlag");
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
    extern int32_t SquareRoot12(int32_t value);
    extern void GameCameraShakeStart(uint8_t *camera, int32_t a, int32_t b, int32_t c, SfShakeVector *shake, uint8_t *source, int32_t d);
    int32_t modulus[2];
    SfShakeVector shake;
    int32_t scale;

    EGSMath_VectorModulus(force, modulus);
    if (threshold < modulus[0]) {
        scale = *(int32_t *)(*(uint8_t **)(gobj + 0x0c) + 0x120);
        if (scale < 0)
            scale = 4096;
        scale = SquareRoot12(scale * 10);
        shake.vx = scale * (abs(force[0]) / 4096) / 4096;
        shake.vy = scale * (abs(force[1]) / 4096) / 4096;
        shake.vz = scale * (abs(force[2]) / 4096) / 4096;
        if (gobj == gPlayerGobj1[0] || gobj == gPlayerGobj2[0]) {
            shake.vx = EGSMathFIXMul(shake.vx, 409);
            shake.vy = EGSMathFIXMul(shake.vy, 409);
            shake.vz = EGSMathFIXMul(shake.vz, 409);
            GameCameraShakeStart(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xE0), 0, 2, 2, &shake, 0, 0);
        } else {
            shake.vx = EGSMathFIXMul(shake.vx, 82);
            shake.vy = EGSMathFIXMul(shake.vy, 82);
            shake.vz = EGSMathFIXMul(shake.vz, 82);
            GameCameraShakeStart(gPlayerCamera1[0], 0, 5, 1, &shake, *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c), 0);
            if (gMultiPlayerFlag_far[0])
                GameCameraShakeStart(gPlayerCamera2[0], 0, 5, 1, &shake, *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c), 0);
        }
    }
}