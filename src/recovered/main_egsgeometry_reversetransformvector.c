#include "sf/recovered.h"

int EGSGeometry_ReverseTransformVector(void *source, void *dest)
{
    extern void sf_reverse_transform_vector_800f6644(void *dest, void *source);
    sf_reverse_transform_vector_800f6644(dest, source);
    return 0;
}
