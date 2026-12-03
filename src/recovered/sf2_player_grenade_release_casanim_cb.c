#include "sf/recovered.h"

/* PlayerGrenadeReleaseCASAnimCB: SYPHON.MAP name. Works out the grenade's initial position and velocity, throws it and,
 * for either player, marks the throw as released (player info +52: clear 0x10, set 0x20). sf_gPlayer2Info is an
 * AUTHORED name (second player record). */
void PlayerGrenadeReleaseCASAnimCB(int16_t id)
{
    typedef struct { int32_t w[4]; } SfVec16;
    extern uint8_t *gPlayerInfo_p[] __asm__("gPlayerInfo");
    extern uint8_t *sf_gPlayer2Info[];
    extern void PlayerDetermineGrenadeInitialConditions(uint8_t *gobj, SfVec16 *pos, SfVec16 *vel);
    extern void WeaponThrowGrenade(uint8_t *gobj, SfVec16 *pos, SfVec16 *vel);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    SfVec16 pos;
    SfVec16 vel;

    PlayerDetermineGrenadeInitialConditions(gobj, &pos, &vel);
    WeaponThrowGrenade(gobj, &pos, &vel);
    if (gobj == gPlayerInfo_p[0] || gobj == sf_gPlayer2Info[0]) {
        uint8_t *info = *(uint8_t **)(gobj + 32);
        *(uint32_t *)(info + 52) = (*(uint32_t *)(info + 52) & ~0x10) | 0x20;
    }
}