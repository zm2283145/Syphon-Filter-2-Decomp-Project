#include "sf/recovered.h"

/* ParticleDamageDelay: SYPHON.MAP name (ported from the SF3 main-a match) (ParticleStart, ParticleDamageDelay, ParticleTaserRetract in both
 * games; SF3 484 vs SF2 480 bytes, SF2 weapon numbers). Returns the hit delay (in frames) for game object id from the distance between its
 * weapon tip (WeaponGetTip) and pos: (distance - 512) >> 9, or distance >> 7 for object types 21 and 28, clamped at 0.
 * Returns 0 for type 8, for objects not in states 1/2 (+38), for non-player objects without bit 7 of their first
 * collision word, and for players in a vehicle/override mode (+516) using types 13, 14, 15, 16 or 32. */
/* Inline helper (name is a guess): weapon/damage types a player in mode +516 ignores. */


int32_t ParticleDamageDelay(int32_t id, int32_t *pos)
{
    auto inline uint8_t iParticleTypeIsShielded(int32_t type)
    {
        return (uint32_t)(type - 15) < 2 || (uint32_t)(type - 13) < 2 || type == 32;
    }
    extern uint8_t **gGobjArrayP __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info; /* authored name (second player info pointer) */
    extern void WeaponGetTip(uint8_t *gobj, int32_t *tip);
    uint8_t *gobj = gGobjArrayP[id];
    int32_t type;
    int32_t tip[4];
    int32_t dist;
    int32_t delay;

    if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info)
        type = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
    else
        type = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
    if ((gobj == gPlayerInfo || gobj == sf_gPlayer2Info) && *(int32_t *)(*(uint8_t **)(gobj + 32) + 516) != 0) {
        if (iParticleTypeIsShielded(type))
            return 0;
    }
    if (type == 8)
        return 0;
    if ((uint32_t)(gobj[38] - 1) >= 2)
        return 0;
    if (gobj != gPlayerInfo && gobj != sf_gPlayer2Info && !(**(uint32_t **)(gobj + 28) & 0x80))
        return 0;
    WeaponGetTip(gobj, tip);
    EGSGeometry_GetFuzzyDistancePoint2Point(tip, pos, &dist);
    if (type != 21 && type != 28)
        delay = (dist - 512) >> 9;
    else
        delay = dist >> 7;
    if (delay < 0)
        delay = 0;
    return delay;
}