#include "sf/recovered.h"

/* iShadowGetColor: SYPHON.MAP name (SF2 shadow module order). Shadow colour from the model's bounding box size (clamped, *9/16 grey) and, above a height, the light record's tint (multiplied or replaced). The clamped level is reassigned to size (shares retail's register). Compiler gcc-2.7.2-psx. */

uint8_t iShadowGetColor(uint8_t *gobj, uint8_t *color)
{
    uint8_t *model = *(uint8_t **)(gobj + 8);
    int32_t pos[4];
    uint8_t *light;
    int16_t *box;
    int32_t size;
    int32_t m;
    int32_t level;

    if (*(uint32_t *)(*(uint8_t **)(model + 16) + 40) & 0x400000) {
        int32_t a, b, c;
        box = *(int16_t **)(model + 28);
        light = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344);
        a = box[3]; b = box[4]; c = box[2];
        if (a < b) {
            a = b;
        }
        size = c;
        if (size < a) {
            size = a;
        }
        size /= 16;
        level = 255;
        if (size < 255) {
            level = size;
        }
        {
            uint8_t shade;
            size = ({ int32_t m_ = -(level > 0); level & m_; });
            shade = size * 9 / 16;
            color[2] = shade;
            color[1] = shade;
            color[0] = shade;
        }
        pos[0] = *(int16_t *)(light + 374);
        pos[1] = *(int16_t *)(light + 380);
        pos[2] = *(int16_t *)(light + 386);
        if (pos[1] >= 3957) {
            if (light[407] == 1) {
                color[0] = color[0] * light[404] / 255;
                color[1] = color[1] * light[405] / 255;
                color[2] = color[2] * light[406] / 255;
            } else {
                color[0] = light[404];
                color[1] = light[405];
                color[2] = light[406];
            }
        }
        return 1;
    }
    return 0;
}