#include "sf/recovered.h"

/* iInterfaceWeaponPlace: SYPHON.MAP name. Positions the weapon-menu sprite strip (+2736) and its name string (+2844):
 * the strip is centred on the client centre (+20) using the width of the current weapon's icon run (gWeaponInfo[w].+8
 * icons, 44-byte sprites from +2604) and slides in while the interface (+40, 0..12) scrolls; parked at x 400 when hidden. */
void iInterfaceWeaponPlace(uint8_t *iface)
{
    extern uint8_t gWeaponInfo[];
    extern void TextMoveString_l(int32_t string, int32_t x, int32_t y) __asm__("TextMoveString");
    int32_t n = *(uint16_t *)(gWeaponInfo + *(int32_t *)(iface + 2600) * 36 + 8);
    int32_t k = *(int32_t *)(iface + 40);
    int32_t x = 400;
    int32_t y;
    int32_t ox, oy;

    if (n > 0 && k > 0) {
        struct { int32_t pad; int16_t x; int16_t y; uint16_t w; uint8_t rest[34]; } *spr = (void *)(iface + 2604);
        int32_t width;
        k = 12 - k;
        width = spr[n - 1].w + (spr[n - 1].x - spr[0].x);
        if (k != 0) {
            x = ((width + 22) * k) / 12;
            x += *(int32_t *)(iface + 20) - width / 2;
        } else {
            x = *(int32_t *)(iface + 20) - width / 2;
        }
    }
    y = *(int32_t *)(iface + 24);
    y -= 10;
    SpriteSetMultiXY((SfSpriteMulti *)(iface + 2736), x, y);
    ox = *(int32_t *)(iface + 4) - 18;
    oy = *(int32_t *)(iface + 8) + 3;
    TextMoveString_l(*(int32_t *)(iface + 2844), x + ox, y + oy);
}
