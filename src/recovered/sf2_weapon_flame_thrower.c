#include "sf/recovered.h"

/* WeaponFlameThrower: SYPHON.MAP name. Tells the flamethrower overlay (FlamethrowerActivate) the new state; turning it on
 * clears the player flag byte (gPlayerInfo+512), remembers the current weapon in wpnID (a function-local static of this
 * routine in the MAP), adds and selects weapon 31, resets the sniper mode and plays CAS actions 118/43; turning it off removes
 * the weapon, reselects the remembered one and plays action 118. Ported from the SF3 match (SF2: weapon 31, +204). */
void WeaponFlameThrower(uint8_t *gobj, uint8_t on)
{
    extern uint8_t gPlayerInfo[];
    extern int32_t wpnID;
    extern void FlamethrowerActivate(int on);
    extern void WeaponAdd(uint8_t *gobj, int weapon, int flag);
    extern void WeaponRemove(uint8_t *gobj, int weapon);
    extern void WeaponSelect(uint8_t *gobj, int weapon, int quiet);
    extern void SniperSetMode(uint8_t *gobj, int mode);
    extern void CASRequestAction(int id, int action);
    int cur;

    FlamethrowerActivate(on);
    if (on) {
        gPlayerInfo[512] = 0;
        cur = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
        if (cur == 31)
            return;
        wpnID = cur;
        WeaponAdd(gobj, 31, 0);
        WeaponSelect(gobj, 31, 0);
        SniperSetMode(gobj, 0);
        SniperSetMode(gobj, 1);
        CASRequestAction(*(int16_t *)(gobj + 2), 118);
        CASRequestAction(*(int16_t *)(gobj + 2), 43);
    } else {
        gPlayerInfo[512] = 1;
        if (*(int32_t *)(*(uint8_t **)(gobj + 32) + 204) != 31)
            return;
        WeaponRemove(gobj, 31);
        WeaponSelect(gobj, wpnID, 0);
        SniperSetMode(gobj, 0);
        SniperSetMode(gobj, 0);
        CASRequestAction(*(int16_t *)(gobj + 2), 118);
    }
}