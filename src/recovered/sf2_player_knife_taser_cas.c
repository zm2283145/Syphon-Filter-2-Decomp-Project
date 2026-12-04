#include "sf/recovered.h"

/* PlayerKnifeTaserCAS: SYPHON.MAP name (SF2 0x8003D89C, 360 bytes; SF3 384). Knife / taser hit step for gobj 'id':
 * on event 119 (taser) fires the gun flash and the taser sound; if the player has a target, damages it (taser: -2 with
 * type 89 and sound 40; knife: 32767 with type 121, sound 8 on event 117 else 9, and in multiplayer counts the hit
 * in the player's record), otherwise plays the weapon's miss sound. */
void PlayerKnifeTaserCAS(int16_t id, int32_t event)
{
    extern SfAddress sf_taser_flash_8012F8F0;
    extern uint8_t gWeaponInfo[];
    extern void EGSAnimGunFlash2(SfAddress anim, int32_t kind, SfAddress flash);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t *position);
    extern void DamageGOBJ(int32_t source, int32_t weapon, int16_t target, int16_t damage, int16_t type);
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t *position, int32_t volume);
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
    uint8_t *info = *(uint8_t **)(gobj + 32);

    if (event == 119) {
        EGSAnimGunFlash2(*(SfAddress *)(gobj + 8), 3, sf_taser_flash_8012F8F0);
        SysPlaySong(1, 13, 0, 0);
    }
    if (*(int32_t *)(info + 20) != -1) {
        if (event == 119) {
            DamageGOBJ(id, id, *(int32_t *)(info + 20), -2, 89);
            SysPlaySong(1, 40, 0, 0);
        } else {
            if (gMultiPlayerFlag)
                (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 1324) + 24))++;
            DamageGOBJ(id, id, *(int32_t *)(info + 20), 32767, 121);
            if (event == 117)
                SysPlaySong(1, 8, 0, 0);
            else
                SysPlaySong(1, 9, 0, 0);
        }
    } else {
        NPCSoundGobj(2, id, 0, *(int16_t *)(gWeaponInfo + *(int32_t *)(*(uint8_t **)(gobj + 32) + 204) * 36 + 20));
    }
}