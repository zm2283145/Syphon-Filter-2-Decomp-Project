#include "sf/recovered.h"

/* iMakeWeaponMenuSprites: SYPHON.MAP name (port of SF3's match; SF2 menu at +2600, current weapon at +204). Builds the seven
 * weapon-menu sprites centred on the current weapon, 96 pixels apart. */
void iMakeWeaponMenuSprites(uint8_t *iface)
{
    typedef struct { uint8_t pad0[36]; int32_t a; int32_t b; } SpriteTemp;
    typedef struct { uint8_t pad0[8]; void *temp; } MenuSprite;
    typedef struct { uint8_t pad0[252]; MenuSprite items[7]; } WeaponMenu;
    typedef struct { uint16_t count; uint16_t id; uint8_t pad[32]; } WeaponSpriteInfo;
    extern WeaponSpriteInfo gWeaponSpriteInfo[];
    extern int WeaponGetPreviousID(int owner, int weapon);
    extern int WeaponGetNextID(int owner, int weapon);
    extern SpriteTemp *SpriteGetTemporary_l(int count) __asm__("SpriteGetTemporary");
    extern void SpriteGetMulti_l(int id, int count, SpriteTemp *sprites) __asm__("SpriteGetMulti");
    extern void SpriteCreateMulti_l(MenuSprite *sprite, int count, SpriteTemp *sprites) __asm__("SpriteCreateMulti");
    extern void SpriteShowMulti_l(void *display, MenuSprite *sprite) __asm__("SpriteShowMulti");
    extern void SpriteSetMultiXY_l(MenuSprite *sprite, int x, int y) __asm__("SpriteSetMultiXY");
    WeaponMenu *menu = (WeaponMenu *)(iface + 2600);
    uint8_t *info = *(uint8_t **)(iface + 32);
    int owner = *(int32_t *)info;
    int weapon = *(int32_t *)(info + 204);
    int i;
    int x;

    for (i = 2; i != -1; i--)
        weapon = WeaponGetPreviousID(owner, weapon);
    for (i = 0, x = -288; i < 7; i++, x += 96) {
        int count = gWeaponSpriteInfo[weapon].count;
        SpriteTemp *sprites = SpriteGetTemporary_l(count);
        int j;
        SpriteGetMulti_l(gWeaponSpriteInfo[weapon].id, count, sprites);
        for (j = 0; j < count; j++) {
            sprites[j].a = 0;
            sprites[j].b = 0;
        }
        SpriteCreateMulti_l(&menu->items[i], j, sprites);
        SpriteShowMulti_l(*(void **)(iface + 28), &menu->items[i]);
        SpriteSetMultiXY_l(&menu->items[i], x, *(int32_t *)(iface + 16) + 20);
        weapon = WeaponGetNextID(owner, weapon);
    }
}
