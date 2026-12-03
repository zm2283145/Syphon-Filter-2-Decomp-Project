#include "sf/recovered.h"

/* PlasmaInitPalette: name from the SF2 prototype SYPHON.MAP (ported from SF3 main-b; callees DrawSync/LoadImage from the same MAP refs). Builds a 256-entry 15-bit CLUT by interpolating between colour keys {pos,r,g,b} and uploads it; mPlasmaPaletteRect (SF2 gp 0x8011F364, an 8-byte RECT) is an authored name. */

void PlasmaInitPalette(int32_t count, void *keys_)
{
    typedef struct SfPlKey { uint8_t pos, r, g, b; } SfPlKey;
    typedef struct SfPlRect { int16_t x, y, w, h; } SfPlRect;
    extern SfPlRect mPlasmaPaletteRect;
    extern void LoadImage(SfPlRect *rect, uint16_t *data);
    SfPlKey *keys = (SfPlKey *)keys_;
    uint16_t pal[256];
    SfPlRect rect;
    int32_t i;

    count--;
    for (i = 0; i < 256; i++) {
        int32_t r, g, b, span, w;
        uint32_t c;
        while (count > 0 && !(i < keys[1].pos)) {
            count--;
            keys++;
        }
        if (i < keys[0].pos) {
            span = keys[0].pos;
            r = keys[0].r * i;
            g = keys[0].g * i;
            b = keys[0].b * i;
        } else if (count > 0) {
            w = keys[1].pos - i;
            r = keys[0].r * w;
            g = keys[0].g * w;
            b = keys[0].b * w;
            w = i - keys[0].pos;
            r += keys[1].r * w;
            g += keys[1].g * w;
            b += keys[1].b * w;
            span = keys[1].pos - keys[0].pos;
        } else {
            w = 256 - i;
            r = keys[0].r * w;
            g = keys[0].g * w;
            b = keys[0].b * w;
            span = 256 - keys[0].pos;
        }
        r /= span;
        g /= span;
        b /= span;
        c = r | (g << 5) | (b << 10);
        if (c) {
            c |= 0x8000;
        }
        pal[i] = c;
    }
    DrawSync(0);
    rect = mPlasmaPaletteRect;
    LoadImage(&rect, pal);
}
