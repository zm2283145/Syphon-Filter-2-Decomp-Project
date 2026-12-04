#include "sf/recovered.h"

/* ParticleTaserGetDestination: SYPHON.MAP name (ported from the SF3 main-a match) (ParticleTaserSetTarget, ParticleTaserGetDestination in
 * both games; SF2 retail 352 bytes = SF3, prototype 276). Fills dest with the point the taser wire runs to: the target model's bone
 * taserTargetBone (y negated; lowered by 8 unless in scope mode, else offset by sf_taser_target_offset_8012fc5c), or - with no target
 * model - the sniper target point (scope mode) or the shooter's aim position (+20 -> +92). Globals use the MAP names except the authored
 * sf_taser_target_offset_8012fc5c. */

void ParticleTaserGetDestination(uint8_t *target, int32_t *dest)
{
    typedef struct { int32_t v[4]; } SfTaserVec4;
    extern uint8_t taserTargetBone;
    extern uint8_t taserSniperFlag;
    extern uint8_t *taserShooter;
    extern int32_t sf_taser_target_offset_8012fc5c[];
    extern SfTaserVec4 *SniperGetTargetV(uint8_t *gobj, int32_t *scratch) __asm__("SniperGetTarget");
    int32_t tmp[2];
    uint8_t **bones;

    if (target != 0 && *(uint8_t **)(target + 8) != 0
        && (bones = *(uint8_t ***)(*(uint8_t **)(target + 8) + 24)) != 0) {
        uint8_t *bone = bones[taserTargetBone];

        dest[0] = *(int32_t *)(bone + 20);
        dest[1] = *(int32_t *)(bone + 24);
        dest[2] = *(int32_t *)(bone + 28);
        dest[1] = -dest[1];
        if (!taserSniperFlag) {
            dest[1] -= 8;
        } else {
            dest[0] += sf_taser_target_offset_8012fc5c[0];
            dest[1] += sf_taser_target_offset_8012fc5c[1];
            dest[2] += sf_taser_target_offset_8012fc5c[2];
        }
    } else if (taserSniperFlag) {
        *(SfTaserVec4 *)dest = *SniperGetTargetV(taserShooter, tmp);
    } else {
        *(SfTaserVec4 *)dest = *(SfTaserVec4 *)(*(uint8_t **)(taserShooter + 20) + 92);
    }
}