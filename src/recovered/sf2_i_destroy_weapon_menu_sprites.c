#include "sf/recovered.h"

void iDestroyWeaponMenuSprites(uint8_t *iface)
{
    typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite;
    typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
    extern void SpriteHideMulti(void *display, MenuSprite *sprite);
    extern void SpriteDisposeTemporary(void *temp);
    extern void SpriteDestroyMulti_l(MenuSprite *sprite) __asm__("SpriteDestroyMulti");
    WeaponMenu *menu = (WeaponMenu *)(iface + 2600);
    int i;

    for (i = 0; i < 7; i++) {
        MenuSprite *s = &menu->items[i];
        SpriteHideMulti(*(void **)(iface + 28), s);
        SpriteDisposeTemporary(s->temp);
        SpriteDestroyMulti_l(s);
    }
}
