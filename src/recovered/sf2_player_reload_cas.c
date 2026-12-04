#include "sf/recovered.h"

/* PlayerReloadCAS: SYPHON.MAP name (ported from the SF3 main-a match) (PlayerChangeSniperWpnCAS area: PlayerReloadCAS, PlayerReinit;
 * 280 bytes in both games; SF2 retail differs from the prototype, placed positionally at the gap start). CAS callback for the reload animation of game object id: event 100 plays the reload
 * sound; otherwise (when SniperModeHasScope) it reloads the current weapon (+204 of the object info) and, if
 * that worked or the weapon is one of types 8/21/28, requests action 6 when the CAS state is 6 and then action 85
 * (types 8/21/28) or 62. */
void PlayerReloadCAS(int16_t id, int32_t event)
{
    extern uint8_t **gGobjArrayP __asm__("gGobjArray");
    extern void WeaponPlayReloadSndCASAnimCB(short id, int unused, int empty);

    extern uint8_t WeaponReload(uint8_t *gobj, int weapon);
    extern void CASRequestAction(int16_t id, int32_t action);
    uint8_t *gobj = gGobjArrayP[id];
    int32_t weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
    uint8_t special;

    if (event == 100) {
        WeaponPlayReloadSndCASAnimCB(id, 100, 1);
        return;
    }
    if ((uint8_t)SniperModeHasScope((const SfSniperOwner *)gobj)) {
        special = 0;
        if (weapon == 8 || weapon == 21 || weapon == 28)
            special = 1;
        if (WeaponReload(gobj, weapon) || special) {
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 56) == 6)
                CASRequestAction(*(int16_t *)(gobj + 2), 6);
            if (!special)
                CASRequestAction(*(int16_t *)(gobj + 2), 62);
            else
                CASRequestAction(*(int16_t *)(gobj + 2), 85);
        }
    }
}