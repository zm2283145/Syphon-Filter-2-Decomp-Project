#include "sf/recovered.h"

/* iCollisionCopy_tEGSAnimFace_To_tEGSFace: SYPHON.MAP name (SF2 counterpart at the same position, same 372-byte size). Copies an animated face (vertex pointers + normal pointer) into a flat face, reversing the winding and negating the normal when flip is set. gcc-2.7.2-cdk; the unused 8-byte local reproduces the empty frame. */

void iCollisionCopy_tEGSAnimFace_To_tEGSFace(SfAnimFace *src, SfFace *dst, uint8_t flip)
{
    int32_t unused[2];
    int32_t i, j;

    dst->count_00 = src->count_14;
    if (!flip) {
        for (i = 0; i < src->count_14; i++) {
            dst->vertex_04[i].x = src->vertex_18[i][0];
            dst->vertex_04[i].y = src->vertex_18[i][1];
            dst->vertex_04[i].z = src->vertex_18[i][2];
        }
        dst->normal_44[0] = src->normal_08[0];
        dst->normal_44[1] = src->normal_08[1];
        dst->normal_44[2] = src->normal_08[2];
    } else {
        for (j = 0, i = src->count_14 - 1; i >= 0; j++, i--) {
            dst->vertex_04[i].x = src->vertex_18[j][0];
            dst->vertex_04[i].y = src->vertex_18[j][1];
            dst->vertex_04[i].z = src->vertex_18[j][2];
        }
        dst->normal_44[0] = -src->normal_08[0];
        dst->normal_44[1] = -src->normal_08[1];
        dst->normal_44[2] = -src->normal_08[2];
    }
    dst->valid_54 = 1;
}
