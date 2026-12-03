#include "sf/recovered.h"

/* Authored name: retail-only shadow helper (no SYPHON.MAP counterpart); sets the shadow colour and its code byte. */
void sf_shadow_set_color(uint8_t *gobj, uint8_t *color, int32_t code)
{
    typedef struct { uint8_t r, g, b, cd; } SfColor;
    uint8_t *shadow;
    if (gobj == 0) return;
    gobj = *(uint8_t **)(gobj + 0xC);
    if (gobj == 0) return;
    shadow = *(uint8_t **)(gobj + 0x158);
    if (shadow == 0) return;
    *(SfColor *)(shadow + 0x194) = *(SfColor *)color;
    shadow[0x197] = code;
}
