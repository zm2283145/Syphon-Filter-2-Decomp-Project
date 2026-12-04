#include "sf/recovered.h"

/* sf_anim_face_unit_normal_80018010: AUTHORED name. A second copy of AnimFaceCalculateUnitNormal (the SYPHON.MAP
 * routine matched at 0x8009AE80) that the display code before iEGSDisplayGMDFind calls; SF3 keeps the same copy in
 * the same place. Same body as the MAP routine but with the two edge vectors passed to OuterProduct0 in the
 * opposite order (the normal points the other way). Computes a
 * face's unit normal from its three vertices (+0x18/+0x1C/+0x20) into the face normal (+8). */
void sf_anim_face_unit_normal_80018010(uint8_t *face)
{
    extern void OuterProduct0(int32_t *a, int32_t *b, int32_t *out);
    extern void LOSVectorNormal(int32_t *in, int32_t *out);
    int32_t a[4];
    int32_t b[4];
    int32_t n[4];
    int16_t *normal = *(int16_t **)(face + 8);
    a[0] = (*(int16_t **)(face + 0x20))[0] - (*(int16_t **)(face + 0x1C))[0];
    a[1] = (*(int16_t **)(face + 0x20))[1] - (*(int16_t **)(face + 0x1C))[1];
    a[2] = (*(int16_t **)(face + 0x20))[2] - (*(int16_t **)(face + 0x1C))[2];
    b[0] = (*(int16_t **)(face + 0x18))[0] - (*(int16_t **)(face + 0x1C))[0];
    b[1] = (*(int16_t **)(face + 0x18))[1] - (*(int16_t **)(face + 0x1C))[1];
    b[2] = (*(int16_t **)(face + 0x18))[2] - (*(int16_t **)(face + 0x1C))[2];
    OuterProduct0(b, a, n);
    LOSVectorNormal(n, n);
    normal[0] = n[0];
    normal[1] = n[1];
    normal[2] = n[2];
}