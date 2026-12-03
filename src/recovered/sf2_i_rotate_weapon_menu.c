#include "sf/recovered.h"

void iRotateWeaponMenu(uint8_t *iface, int rot)
{
    typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite;
    typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
    extern void iDestroyWeaponMenuSprites(uint8_t *iface);
    extern void iMakeWeaponMenuSprites(uint8_t *iface);
    extern void SpriteSetMultiXY_l(MenuSprite *sprite, int x, int y) __asm__("SpriteSetMultiXY");
    WeaponMenu *menu = (WeaponMenu *)(iface + 2600);
    int i;

    iDestroyWeaponMenuSprites(iface);
    iMakeWeaponMenuSprites(iface);
    for (i = 0; i < 7; i++) {
        int slot = i - 3;
        SpriteSetMultiXY_l(&menu->items[i], (slot + rot) * 96, *(int32_t *)(iface + 16) + 20);
    }
}
