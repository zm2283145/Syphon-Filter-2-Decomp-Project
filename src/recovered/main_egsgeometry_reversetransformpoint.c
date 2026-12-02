#include "sf/recovered.h"

int EGSGeometry_ReverseTransformPoint(void *point)
{
    extern void sf_reverse_transform_point_80023220(void *point);
    sf_reverse_transform_point_80023220(point);
    return 0;
}
