#include "sf/recovered.h"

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
