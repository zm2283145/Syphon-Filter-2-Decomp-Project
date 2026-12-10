#include "sf/recovered.h"

/* SF2 retail BIN/MENU.OVL +0x1790 (416 bytes). The January prototype MAP
 * names this iMenuBuildSlider. Its next entry, iMenuSelectSlider, is 416 bytes
 * later; the same boundary is present in SF2 retail. SF1 and SF3 share the
 * slider builder, with small version-specific layout differences. */
void iMenuBuildSlider(void *object, int32_t y, int32_t width, int32_t value)
{
    struct SfMenuLine { uint32_t tag; int16_t z; uint8_t pad06[9]; uint8_t code; uint8_t pad10[8]; };
    struct SfMenuQuad { uint32_t tag; int16_t z; uint8_t pad06[9]; uint8_t code; uint8_t pad10[16]; };
    struct SfMenuBox { struct SfMenuLine lines[2]; struct SfMenuQuad quads[2]; };
    extern void InterfacePlaceQuad(void *quad, void *display, int32_t pos, int32_t w, int32_t h);
    struct SfMenuBox *box = object;
    struct SfMenuQuad *quad = box->quads;
    struct SfMenuLine *line = box->lines;
    void *display = (void *)(uintptr_t)gTextCamera;
    int32_t i = 0;
    int32_t top = y << 16;
    int32_t half = width;
    int32_t xy0;
    int32_t x1;
    int32_t left;
    int32_t bottom;
    int32_t right;

    half /= 2;
    left = (-half - 0x39) & 0xFFFF;
    for (; i < 2; i++, line++) {
        xy0 = ((half - 0x39) & 0xFFFF) | top;
        if (i == 0)
            xy0 = left | top;
        x1 = value - half - 0x39;
        EGSDisplayBuildLineF(line, 0xC8826E, xy0, (x1 & 0xFFFF) | top);
        line->code |= 2;
        line->z = 2;
        EGSDisplayAddPoly(display, line);
    }
    for (i = 0; i < 2; i++, quad++) {
        right = x1 & 0xFFFF;
        bottom = y << 16;
        EGSDisplayBuildPoly4F(quad, 0xC8826E, 0, 0, 0, 0);
        quad->z = i;
        quad->code |= 2;
        EGSDisplayAddPoly(display, quad);
        InterfacePlaceQuad(quad, (void *)(uintptr_t)gTextCamera, right | bottom, i * 2 + 3, i + 1);
    }
}
