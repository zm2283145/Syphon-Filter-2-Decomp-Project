#include "sf/recovered.h"

/* PlasmaInit: SYPHON.MAP name; ported from SF3 main-b (plasma header as bit-fields type:8 flag:1 mode:7 width:8 height:8). gcc-2.7.2-psx. */

void PlasmaInit(uint8_t *plasma_, int32_t width, int32_t height, int32_t type)
{
    typedef struct SfPlasma {
        uint32_t type : 8;
        uint32_t flag : 1;
        uint32_t mode : 7;
        uint32_t width : 8;
        uint32_t height : 8;
        uint8_t b4;
        uint8_t b5;
        uint8_t b6;
        uint8_t b7;
        int32_t speed;
        uint8_t data[1];
    } SfPlasma;

    SfPlasma *plasma = (SfPlasma *)plasma_;
    if (plasma) {
        plasma->type = type;
        plasma->b4 = 0;
        plasma->b6 = 0;
        plasma->b5 = 0;
        plasma->b7 = 0;
        plasma->speed = 0xFD7;
        plasma->flag = 0;
        plasma->mode = 0;
        plasma->width = width;
        plasma->height = height;
        EGSMiscMemset((uint32_t *)plasma->data, 0, (uint32_t)(height * (width << 3)) >> 2);
    }
}
