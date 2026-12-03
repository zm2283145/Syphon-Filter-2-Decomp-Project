#include "sf/recovered.h"

/* Name from the SF2 prototype SYPHON.MAP (same 504-byte size and three rand calls as SF2 0x800BC7BC).
   Plasma header bit-fields as in plasma_init.c. Seeds random hotspots inside the hotspot rectangle. */

void iPlasmaHotspot(SfPlasma *plasma)
{
    extern int rand(void);
    uint8_t *data = plasma->data;
    int32_t i;
    int32_t x, y, r, v;

    if (plasma->flag)
        data = plasma->data + plasma->width * plasma->height;
    for (i = 0; i < (int32_t)plasma->type; i++) {
        if (plasma->range_x_6) {
            do {
                r = rand();
                x = r % plasma->range_x_6;
                if (r & 0x4000)
                    x = -x;
                x += plasma->x_4;
            } while (x < 0 || x >= (int32_t)plasma->width);
        } else {
            x = plasma->x_4;
        }
        if (plasma->range_y_7) {
            do {
                r = rand();
                y = r % plasma->range_y_7;
                if (r & 0x4000)
                    y = -y;
                y += plasma->y_5;
            } while (y < 0 || y >= (int32_t)plasma->height);
        } else {
            y = plasma->y_5;
        }
        v = rand() % 256;
        data[y * plasma->width + x] = v;
    }
}