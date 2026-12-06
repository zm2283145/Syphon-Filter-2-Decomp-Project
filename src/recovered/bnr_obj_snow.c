#include "sf/recovered.h"

/* OBJ_SNOW.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_snow_* section symbols. */

/* AUTHORED name: OBJ_SNOW.BNR +0x0774 (no SYPHON.MAP symbol). Same body as OBJ_RAIN_0394; bal caller +0x10C. */
void OBJ_SNOW_0774(void)
{
    extern int32_t D_8011F804;
    extern uint8_t D_8011F828;
    extern void ParticleGroupFree(int32_t group);
    D_8011F828 = 0;
    if (D_8011F804 != 0) {
        ParticleGroupFree(D_8011F804);
        D_8011F804 = 0;
    }
}

/* AUTHORED name: OBJ_SNOW.BNR +0x05E8 (no SYPHON.MAP symbol). Starts the snow particle group from the module direction static +0xE28 ($s7 base); bal caller +0x748. */
void *OBJ_SNOW_05E8(int32_t source)
{
    extern const SfOffset4 OBJ_SNOW_D_0E28;
    extern int16_t particleInitRadius;
    extern void ParticleInitDirection(SfOffset4 *direction, int32_t spread, int32_t zero);
    extern void *ParticleStart(int32_t a, int32_t b, int32_t c);
    SfOffset4 direction;
    uint8_t *group;
    direction = OBJ_SNOW_D_0E28;
    ParticleInitAngle(0x555, 0x3FF, 0xFF);
    ParticleInitLifeColor(3, 0);
    ParticleInitDirection(&direction, 0, 0);
    particleInitRadius = 8;
    group = ParticleStart(source, 2, 2);
    if (group != 0) {
        *(int32_t *)(group + 0x38) = 5;
        *(int16_t *)(group + 0x24) = -0xA46;
    }
    return group;
}

/* AUTHORED name: OBJ_SNOW.BNR +0x069C (no SYPHON.MAP symbol). Creates the snow emitter at the player (mask static +0xE38 via $s7) through +0x5E8; bal caller +0x26C. */
void OBJ_SNOW_069C(void)
{
    extern const SfOffset4 OBJ_SNOW_D_0E38;
    extern void *D_8011F804;
    extern uint8_t D_8011F828;
    extern uint8_t *gPlayerInfo;
    extern uint32_t particleInitFlag;
    extern void ObjectIDGetPosition(int32_t id, SfOffset4 *position);
    extern void ParticleInitEmitterMask(SfOffset4 *emitter, SfOffset4 *mask);
    extern void *OBJ_SNOW_05E8(int32_t source);
    SfOffset4 mask;
    SfOffset4 position;
    void *group;
    D_8011F828 = 2;
    if (D_8011F804 == 0) {
        mask = OBJ_SNOW_D_0E38;
        ObjectIDGetPosition(*(int16_t *)(gPlayerInfo + 2), &position);
        particleInitFlag = 0x2000400;
        position.word[0] <<= 4;
        position.word[1] <<= 4;
        position.word[2] <<= 4;
        ParticleInitEmitterMask(&position, &mask);
        group = OBJ_SNOW_05E8(0x46);
        if (group != 0)
            D_8011F804 = group;
    }
}
