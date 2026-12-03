#include "sf/recovered.h"

/* WeaponSelect: SYPHON.MAP name (port of SF3 main-a's match, SF2 shape). Selects weapon w for the object; 36 / 35 mean
 * previous / next. "Next" (when not quiet and more than one weapon is available) skips weapons that are not available
 * (gWeaponInfo[w] byte +12) or have no ammo. Unless quiet, updates the HUD, reloads and requests CAS action 38; the
 * weapon id is mirrored into the object info (+36 bits 0..5). */
void WeaponSelect(uint8_t *gobj, int w, int quiet)
{
    typedef struct {
        uint8_t pad0[36];
        uint16_t weapon : 6;
        uint16_t rest : 10;
        uint8_t pad38[38];
    } ObjectInfo76;
    typedef struct {
        uint8_t pad0[12];
        uint8_t available;
        uint8_t pad13[23];
    } WeaponInfo36;
    typedef struct {
        uint8_t pad0[8];
        uint16_t ammo[42][2];
    } WeaponInventory;
    extern ObjectInfo76 *gameObjectsInfo_l[] __asm__("gameObjectsInfo");
    extern WeaponInfo36 gWeaponInfo[];
    extern int WeaponGetPreviousID(uint8_t *gobj, int id);
    extern int WeaponGetNextID(uint8_t *gobj, int id);
    extern void InterfaceWeaponChange(int handle);
    extern void WeaponReload(uint8_t *gobj, int w);
    extern void CASRequestAction(int id, int action);
    uint8_t *mi;
    WeaponInventory *inv;

    mi = *(uint8_t **)(gobj + 32);
    inv = (WeaponInventory *)(mi + 60);

    if (w == 36) {
        w = WeaponGetPreviousID(gobj, *(int32_t *)(mi + 204));
    } else if (w == 35) {
        w = WeaponGetNextID(gobj, *(int32_t *)(mi + 204));
        if (!quiet && (int)WeaponNumAvailable(gobj) >= 2) {
            for (;;) {
                if (gWeaponInfo[w].available && (inv->ammo[w][1] != 0 || inv->ammo[w][0] != 0))
                    break;
                w = WeaponGetNextID(gobj, w);
            }
        }
        *(int32_t *)((uint8_t *)inv + 144) = w;
        goto done;
    }
    *(int32_t *)(mi + 204) = w;
done:
    if (!quiet) {
        InterfaceWeaponChange(*(int32_t *)(mi + 216));
        WeaponReload(gobj, w);
        CASRequestAction(*(int16_t *)(gobj + 2), 38);
    }
    gameObjectsInfo_l[0][*(int16_t *)(gobj + 2)].weapon = w;
}



