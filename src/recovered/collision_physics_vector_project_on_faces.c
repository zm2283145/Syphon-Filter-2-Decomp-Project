#include "sf/recovered.h"

/* iCollisionPhysicsVectorProjectOnFaces (SYPHON.MAP, between CollisionGobjBasicUpdate_Floor's helpers; EGSMathFIXMul,
 * EGSMath_VectorModulus). count 1: removes the component of the vector along the first face's normal (+0x44);
 * count 2: keeps only the component along the given direction; count 3: zero. The optional modulus receives the
 * result's length. The dot products are stored through a pointer (addressable locals, retail keeps them on the
 * stack); the direction is a struct so its loads may pass the dot store, as in retail. */

void iCollisionPhysicsVectorProjectOnFaces(int32_t *vector, uint8_t **faces, int32_t count, SfLosVector *direction,
                                           int32_t *result, int32_t *modulus)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
#define VECTOR_DOT(a, b, d) ({ int32_t *d_ = (d); *d_ = EGSMathFIXMul((a)[0], (b)[0]) + EGSMathFIXMul((a)[1], (b)[1]) + EGSMathFIXMul((a)[2], (b)[2]); })
    int32_t proj[3];
    int32_t dot;
    int32_t dot2;

    if (count == 1) {
        VECTOR_DOT(vector, (int32_t *)(*faces + 0x44), &dot);
        proj[0] = EGSMathFIXMul(*(int32_t *)(*faces + 0x44), dot);
        proj[1] = EGSMathFIXMul(*(int32_t *)(*faces + 0x48), dot);
        proj[2] = EGSMathFIXMul(*(int32_t *)(*faces + 0x4C), dot);
        result[0] = vector[0] - proj[0];
        result[1] = vector[1] - proj[1];
        result[2] = vector[2] - proj[2];
        if (modulus) {
            EGSMath_VectorModulus(result, modulus);
        }
    } else if (count == 2) {
        VECTOR_DOT(vector, &direction->vx, &dot2);
        result[0] = EGSMathFIXMul(direction->vx, dot2);
        result[1] = EGSMathFIXMul(direction->vy, dot2);
        result[2] = EGSMathFIXMul(direction->vz, dot2);
        if (modulus) {
            *modulus = dot2 < 0 ? -dot2 : dot2;
        }
    } else if (count == 3) {
        result[0] = 0;
        result[1] = 0;
        result[2] = 0;
        if (modulus) {
            *modulus = 0;
        }
    }
#undef VECTOR_DOT
}
