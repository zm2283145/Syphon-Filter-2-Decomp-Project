#include "sf/recovered.h"

/* PickupObjectIsNotMaxed (SYPHON.MAP; port of SF3 main-b): refuses a pickup the player cannot use - weapon ammo already\n * at maximum, or armour already at 600 - and shows the 'take' message for it. SF2 uses message types 30 (armour) and\n * 34 (taken). gWeaponPickupAmmo (gWeaponInfo+0xC) is the SF3 project's authored name. */

uint8_t PickupObjectIsNotMaxed(int32_t id, int32_t pickupId)
{
    extern int32_t mScriptedCamInUse;
    extern SfWeaponPickupView gWeaponPickupAmmo[];
    extern int32_t iPickupHandleMatchedWeaponID(int32_t id, int32_t weapon);
    extern uint8_t WeaponHasMaxAmmo(uint8_t *gobj, int32_t weapon);
    extern void iPickupObjectTakenMsg(int32_t id, SfAddress msg, int32_t type);
    extern void sf_pickup_complete_notify(uint8_t *, int32_t);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *pickup = (uint8_t *)gGobjArray[pickupId];
    uint16_t item;
    uint16_t weapon_;
    SfAddress msg = 0;
    uint8_t result = 1;
    int32_t weapon;
    int32_t match;

    if (mScriptedCamInUse != 0 || *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0) {
        return 0;
    }
    PickupSetDataIDs(pickup[1], &item, &weapon_);
    weapon = (int16_t)weapon_;
    match = iPickupHandleMatchedWeaponID(id, weapon);
    if (match != 0 && WeaponHasMaxAmmo(gobj, match)) {
        StringTakeObjectMsg(id, &msg, gWeaponPickupAmmo[weapon].ammo_00 * ((gWeaponPickupAmmo[weapon].clips_03 & 7) + 1),
                            gWeaponPickupAmmo[weapon].message_10, 3);
        result = 0;
    }
    if ((int16_t)item == 1 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 6) >= 600) {
        StringTakeObjectMsg(id, &msg, 1, 30, 3);
        result = 0;
    }
    if (result == 0) {
        iPickupObjectTakenMsg(id, msg, 34);
        sf_pickup_complete_notify(pickup, gameObjectsInfo[*(int16_t *)(pickup + 2) * 76 + 42]);
    }
    return result;
}
