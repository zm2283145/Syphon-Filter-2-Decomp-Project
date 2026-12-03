#include "sf/recovered.h"

/* PlayerGrenadeStartCASAnimCB: SYPHON.MAP name. Starts the grenade throw and, for either player, arms the throw (player
 * info +52: set 0x10, clear 0x20) and queues iPlayerCheckGrenadeThrowInterruptionCallback two frames later.
 * sf_gPlayer2Info is an AUTHORED name (second player record). */
void PlayerGrenadeStartCASAnimCB(int16_t id)
{
    extern uint8_t *gPlayerInfo_p[] __asm__("gPlayerInfo");
    extern uint8_t *sf_gPlayer2Info[];
    extern void WeaponStartThrowGrenade(uint8_t *gobj);
    extern void iPlayerCheckGrenadeThrowInterruptionCallback(uint8_t *gobj);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    WeaponStartThrowGrenade(gobj);
    if (gobj == gPlayerInfo_p[0] || gobj == sf_gPlayer2Info[0]) {
        uint8_t *info = *(uint8_t **)(gobj + 32);
        *(uint32_t *)(info + 52) = (*(uint32_t *)(info + 52) | 0x10) & ~0x20;
        EGSDisplayQueueInterrupt((SfAddress)iPlayerCheckGrenadeThrowInterruptionCallback, 2, (uint32_t)gobj);
    }
}