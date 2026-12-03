#include "sf/recovered.h"

int32_t PathObjectIsAtClosestPoint(uint8_t *path, uint8_t *object, int16_t first, int16_t second, uint8_t fallback)
{
#define PATH_DISTANCE(from, to) ({ int32_t to_ = (to), from_ = (from), d_; if (from_ < to_) d_ = to_ - from_; else d_ = from_ - to_; d_; })
    extern void PathGetPoint(uint8_t *path, int16_t index, int32_t *point);
    int32_t here[4], point_a[4], point_b[4], there[4];
    int32_t d1, d2, d3, d4;
    SfFrame *frame = *(SfFrame **)(*(uint8_t **)(path + 8) + 12);

    here[0] = frame->x_14;
    here[1] = frame->y_18;
    here[2] = frame->z_1c;
    here[1] = -here[1];
    PathGetPoint(path, first, point_a);
    PathGetPoint(path, second, point_b);
    if (here[1] != point_a[1] && here[1] != point_b[1])
        return fallback;
    frame = *(SfFrame **)(*(uint8_t **)(object + 8) + 12);
    there[0] = frame->x_14;
    there[1] = frame->y_18;
    there[2] = frame->z_1c;
    there[1] = -there[1];
    d1 = PATH_DISTANCE(here[1], point_a[1]);
    d2 = PATH_DISTANCE(here[1], point_b[1]);
    d3 = PATH_DISTANCE(there[1], point_a[1]);
    d4 = PATH_DISTANCE(there[1], point_b[1]);
    return (d1 >= d2) != (d3 < d4);
#undef PATH_DISTANCE
}


