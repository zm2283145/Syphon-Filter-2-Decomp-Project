#include "sf/recovered.h"

/* DamageExplosion (SYPHON.MAP; WeaponDoFiredCallback, SysPlaySong, MultiPlayerDamageRadius, DamageRadius,
 * NPCSoundGobj, ParticleExplosion, ParticleFire, GameCameraShakeStart, npcGrenadeLandedCheck). A grenade/explosive
 * goes off: fired callback and bang for thrown explosives (radius 320 unless the owner is a player), radius damage
 * (multiplayer: 1200 for type 3 else 32767; single player: the explosive weapon's damage field, 1022 = -2),
 * explosion and fire particles, a camera shake for each player and the player's grenade-landed flag cleared.
 * Local names are authored. */

void DamageExplosion(int32_t owner, int32_t *position, uint8_t type)
{
    extern uint8_t *gPlayerGobj1[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayerGobj2[] __asm__("gPlayerInfo+0x55C");
    extern uint8_t *gPlayerCamera1[] __asm__("gPlayerInfo+0xE0");
    extern uint8_t *gPlayerCamera2[] __asm__("gPlayerInfo+0x63C");
    extern uint32_t gExplosiveDamageBits[] __asm__("gWeaponInfo+0x330");
    extern uint8_t npcGrenadeLandedCheck;
    extern void WeaponDoFiredCallback(int32_t owner, int32_t event);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t *position);
    extern void MultiPlayerDamageRadius(int16_t owner, int32_t *position, int32_t damage, int32_t inner, int32_t outer,
                                        int32_t type, int32_t flags);
    extern int32_t DamageRadius(int16_t owner, int32_t *position, int32_t damage, int32_t inner, int32_t outer,
                                int32_t type, int32_t flags);
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t *position, int32_t volume);
    extern void ParticleExplosion(int32_t owner, int32_t *position, int32_t *velocity, int32_t size, int32_t flags);
    extern void ParticleFire(int32_t owner, int32_t *position, int32_t size, int32_t color, int32_t a, int32_t b,
                             int32_t c);
    extern void GameCameraShakeStart(uint8_t *camera, int32_t a, int32_t b, int32_t c, int32_t *shake, int32_t d,
                                     int32_t *position);
    int32_t velocity[4] = {0, 0x1000, 0, 0};
    int32_t shake[4] = {3, 9, 3, 0};
    int32_t hits;
    int32_t inner;
    int32_t outer;
    int32_t damage;

    hits = 0;
    inner = 640;
    outer = 640;
    if (type) {
        WeaponDoFiredCallback(owner, 22);
        if (owner != -1) {
            if (owner == ((int16_t *)gPlayerGobj1[0])[1] ||
                (gMultiPlayerFlag && owner == ((int16_t *)gPlayerGobj2[0])[1])) {
                outer = 640;
            } else {
                inner = 320;
                outer = 320;
            }
        }
        SysPlaySong(1, 15, 0, position);
    }
    if (gMultiPlayerFlag) {
        damage = 0x7FFF;
        if (type == 3) damage = 1200;
        MultiPlayerDamageRadius(owner, position, damage, inner, outer, 18, 1);
    } else {
        damage = (gExplosiveDamageBits[0] >> 6) & 0x3FF;
        if (damage == 1022) damage = -2;
        hits = DamageRadius(owner, position, damage, inner, outer, 18, 1);
    }
    NPCSoundGobj(1, owner, position, 32000);
    if (hits > 0 || !type)
        ParticleExplosion(666, position, velocity, 4096, 1);
    else
        ParticleExplosion(-1, position, velocity, 4096, 1);
    if (hits > 0) ParticleFire(-1, position, 4096, -1, 0, 0, 20);
    GameCameraShakeStart(gPlayerCamera1[0], 0, 5, 1, shake, 0, position);
    if (gMultiPlayerFlag) GameCameraShakeStart(gPlayerCamera2[0], 0, 5, 1, shake, 0, position);
    if (type) {
        uint8_t check = npcGrenadeLandedCheck;
        if (owner == ((int16_t *)gPlayerGobj1[0])[1] ||
            (gMultiPlayerFlag && owner == ((int16_t *)gPlayerGobj2[0])[1])) {
            npcGrenadeLandedCheck = check & ~1;
        } else {
            npcGrenadeLandedCheck = check & ~2;
        }
    }
}