#include "sf/recovered.h"

void ObjectGetTransformedBoundingBox(uint8_t *object, int32_t *box)
{
    typedef struct { int32_t x, y, z, pad; } SfBoxVector;
    extern void EGSCollideGetTransformedBox(void *collide, int32_t mode, SfBoxVector *out);
    extern void EGSGeometry_GetBoundingBox(SfBoxVector *points, int32_t count, int32_t *box);
    SfBoxVector corner[8];
    SfBoxVector axes[4];

    EGSCollideGetTransformedBox(*(void **)(object + 8), 0, axes);
    corner[0] = axes[0];
    corner[1].x = axes[0].x + axes[1].x;
    corner[1].y = axes[0].y + axes[1].y;
    corner[1].z = axes[0].z + axes[1].z;
    corner[2].x = axes[0].x + axes[3].x;
    corner[2].y = axes[0].y + axes[3].y;
    corner[2].z = axes[0].z + axes[3].z;
    corner[3].x = axes[1].x + corner[2].x;
    corner[3].y = axes[1].y + corner[2].y;
    corner[3].z = axes[1].z + corner[2].z;
    corner[4].x = corner[0].x + axes[2].x;
    corner[4].y = corner[0].y + axes[2].y;
    corner[4].z = corner[0].z + axes[2].z;
    corner[5].x = corner[1].x + axes[2].x;
    corner[5].y = corner[1].y + axes[2].y;
    corner[5].z = corner[1].z + axes[2].z;
    corner[6].x = corner[2].x + axes[2].x;
    corner[6].y = corner[2].y + axes[2].y;
    corner[6].z = corner[2].z + axes[2].z;
    corner[7].x = corner[3].x + axes[2].x;
    corner[7].y = corner[3].y + axes[2].y;
    corner[7].z = corner[3].z + axes[2].z;
    EGSGeometry_GetBoundingBox(corner, 8, box);
}

