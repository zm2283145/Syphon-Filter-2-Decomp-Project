#include "sf/recovered.h"

void iGetTargetCursorPosition(uint8_t **target, int32_t *position)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[**(int16_t **)(*target + 20)];

    if (gobj[38] == 1 || gobj[38] == 2) {
        int32_t head[4];
        int32_t base[4];
        SfFrame *frame = **(SfFrame ***)(*(uint8_t **)(gobj + 8) + 24);
        head[0] = frame->x_14;
        head[1] = frame->y_18;
        head[2] = frame->z_1c;
        head[1] = -head[1];
        frame = (*(SfFrame ***)(*(uint8_t **)(gobj + 8) + 24))[13];
        base[0] = frame->x_14;
        base[1] = frame->y_18;
        base[2] = frame->z_1c;
        base[1] = -base[1];
        position[0] = (head[0] * 3 + base[0]) >> 2;
        position[1] = (head[1] * 3 + base[1]) >> 2;
        position[2] = (head[2] * 3 + base[2]) >> 2;
    } else {
        SfFrame *frame = *(SfFrame **)(*(uint8_t **)(gobj + 8) + 12);
        position[0] = frame->x_14;
        position[1] = frame->y_18;
        position[2] = frame->z_1c;
        position[1] = -position[1];
    }
}
