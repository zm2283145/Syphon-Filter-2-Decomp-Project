#include "sf/recovered.h"

/* InterfaceWeaponDisplayUpdate: SYPHON.MAP name. Rebuilds the weapon rounds string for the interface owner's current
 * weapon (+204 of its info) and replaces the weapon rounds text (+2844) with it. */
void InterfaceWeaponDisplayUpdate(uint8_t *iface)
{
    extern void WeaponMakeRoundsString(int32_t owner, int32_t weapon, char *buf);
    extern int32_t TextReplaceString(int32_t handle, char *text);
    char buf[16];
    uint8_t *info = *(uint8_t **)(iface + 32);
    int32_t handle = *(int32_t *)(iface + 2844);

    WeaponMakeRoundsString(*(int32_t *)info, *(int32_t *)(info + 204), buf);
    handle = TextReplaceString(handle, buf);
    *(int32_t *)(iface + 2844) = handle;
}
