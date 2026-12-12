#include "sf/recovered.h"

/* Adapted from SF1 sub_80093AC0 (3def13d, demo_map_matches.c).
 * SF2 projects five joints through ApplyRotMatrixLV, uses different
 * limits on each side of the joint and builds only a four-point quad. */
uint8_t iShadowCalculateVertices(void *objArg, void *centerArg, void *pointsArg, int32_t count)
{
    typedef struct SfOlVec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } SfOlVec;
    typedef struct SfOlMat {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfOlMat;
    typedef struct SfOlModel {
        uint8_t pad00[40];
        uint32_t flags;
    } SfOlModel;
    typedef struct SfOlAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[3];
        SfOlMat *frame;
        SfOlModel *model;
        uint8_t pad14[4];
        SfOlMat **bones;
    } SfOlAnim;
    typedef struct SfOlObj {
        uint8_t pad00[8];
        SfOlAnim *anim;
        SfOlVec *pos;
        uint8_t pad10[22];
        uint8_t kind;
    } SfOlObj;
    extern const SfOlVec SfOlUp __asm__("D_8010B410");
    extern void SfOlNormal(SfOlVec *in, SfOlVec *out) __asm__("GTEMath_VectorNormal");
    extern void SfOlTranspose(SfOlMat *in, SfOlMat *out) __asm__("TransposeMatrix");
    extern void SfOlSetRot(SfOlMat *m) __asm__("SetRotMatrix");
    typedef struct { int8_t data[5]; } JointList;
    extern const JointList shadowJoints;
    extern const SfOlMat shadowZero;
    extern void SfOlApply(SfOlVec *in, SfOlVec *out) __asm__("ApplyRotMatrixLV");
#define SF_OL_FIX(x) ((x) / 4096)
#define SF_OL_HALF(x) ((x) / 2)
#define SF_OL_MIRROR(d, s) ((d)->vx = -(s)->vx, (d)->vy = (s)->vy, (d)->vz = -(s)->vz)
#define obj ((SfOlObj *)objArg)
#define center ((SfOlVec *)centerArg)
#define points ((SfOlVec *)pointsArg)
    int32_t i;

    if ((uint32_t)(obj->kind - 1) < 2) {
        if ((obj->anim->model->flags & 0x400000) && !(obj->anim->flags & 0x10) && obj->pos != 0) {
            struct ShadowBounds {
                SfOlVec box[2];
                SfOlMat basis;
                JointList joints;
                SfOlVec reach[5], plus[5];
            } bounds;
#define box bounds.box
#define basis bounds.basis
#define reach bounds.reach
#define plus bounds.plus
#define joints bounds.joints
            typedef struct { SfOlVec v[2]; } Pair;
            typedef struct { SfOlVec v[5]; } Limits;
            extern const Pair initialBounds;
            extern const Limits negativeReach, positiveReach;

            *(Pair *)box = initialBounds;
            basis = shadowZero;
            joints = shadowJoints;
            *(Limits *)reach = negativeReach;
            *(Limits *)plus = positiveReach;
            {
                SfOlVec origin;
                SfOlMat local = shadowZero;
                SfOlVec ahead, v, up;
                SfOlVec lo, hi;

                origin = *obj->pos;
                {

                    SfOlMat *frame;

                    up = SfOlUp;

                    frame = obj->anim->frame;
                    ahead.vx = frame->m[0][2];
                    ahead.vy = frame->m[1][2];
                    ahead.vz = frame->m[2][2];
                    ahead.vy = -ahead.vy;
                    if (ahead.vy != 0) {
                        ahead.vy = 0;
                        SfOlNormal(&ahead, &ahead);
                    }
                    v.vx = ahead.vz;
                    v.vy = 0;
                    v.vz = -ahead.vx;
                    basis.m[0][0] = v.vx;
                    basis.m[1][0] = v.vy;
                    basis.m[2][0] = v.vz;
                    basis.m[0][1] = up.vx;
                    basis.m[1][1] = up.vy;
                    basis.m[2][1] = up.vz;
                    basis.m[0][2] = ahead.vx;
                    basis.m[1][2] = ahead.vy;
                    basis.m[2][2] = ahead.vz;
                }
                SfOlTranspose(&basis, &local);
                local.t[0] = basis.t[0];
                local.t[1] = basis.t[1];
                local.t[2] = basis.t[2];
                SfOlSetRot(&local);
                {
                    for (i = 0; i < 5; i++) {
                        int32_t j = joints.data[i];

                        SfOlMat *bone = obj->anim->bones[j];
                        v.vx = bone->t[0];
                        v.vy = bone->t[1];
                        v.vz = bone->t[2];
                        v.vy = -v.vy;
                        v.vx -= origin.vx;
                        v.vy -= origin.vy;
                        v.vz -= origin.vz;
                        SfOlApply(&v, &v);
                        {
                            /* Reach arrays begin at +0x48 and +0x98 in ShadowBounds.
                             * Preserve the shared index and the retail load order. */
                            register uintptr_t off __asm__("$3") = (i << 4) + (uintptr_t)&bounds;
                            register int32_t vx __asm__("$5") = v.vx;
                            register int32_t px __asm__("$2") = ((SfOlVec *)(off + 0x98))->vx;
                            int32_t vz = v.vz;
                            int32_t nx = ((SfOlVec *)(off + 0x48))->vx;
                            int32_t highX = vx + px;

                            __asm__("" : : "r"(highX), "r"(vz), "r"(nx));
                            {
                                int32_t pz = ((SfOlVec *)(off + 0x98))->vz;
                                int32_t nz = ((SfOlVec *)(off + 0x48))->vz;
                                int32_t lowX = vx - nx;
                                hi.vx = highX;
                                lo.vx = lowX;
                                {
                                    int32_t highZ = vz + pz;
                                    int32_t lowZ = vz - nz;
                                    hi.vz = highZ;
                                    __asm__("" : : "r"(highZ), "r"(nx));
                                    lo.vz = lowZ;
                                }
                            }
                        }
                        if (box[1].vx < hi.vx) {
                            box[1].vx = hi.vx;
                        }
                        if (lo.vx < box[0].vx) {
                            box[0].vx = lo.vx;
                        }
                        if (box[1].vz < hi.vz) {
                            box[1].vz = hi.vz;
                        }
                        if (lo.vz < box[0].vz) {
                            box[0].vz = lo.vz;
                        }
                    }
                }

                /* The projected axes reuse the joint scratch vectors. */
#define ax up
#define az lo
#define ex hi
#define ez reach[0]
#define hx reach[1]
#define hz reach[2]
#define cx reach[3]
#define cz reach[4]
                {
                    ax.vx = basis.m[0][0];
                    ax.vy = basis.m[1][0];
                    ax.vz = basis.m[2][0];
                    az.vx = basis.m[0][2];
                    az.vy = basis.m[1][2];
                    az.vz = basis.m[2][2];
                    ex.vx = ax.vx * ((box[1].vx - box[0].vx) / 2);
                    ex.vy = ax.vy;
                    ex.vz = ax.vz * ((box[1].vx - box[0].vx) / 2);
                    ex.vx = SF_OL_FIX(ex.vx);
                    ex.vy = SF_OL_FIX(ex.vy);
                    ex.vz = SF_OL_FIX(ex.vz);
                    ez.vx = az.vx * ((box[1].vz - box[0].vz) / 2);
                    ez.vy = az.vy;
                    ez.vz = az.vz * ((box[1].vz - box[0].vz) / 2);
                    ez.vx = SF_OL_FIX(ez.vx);
                    ez.vy = SF_OL_FIX(ez.vy);
                    ez.vz = SF_OL_FIX(ez.vz);
                    cx.vx = ax.vx * ((box[1].vx + box[0].vx) / 2);
                    cx.vy = ax.vy;
                    cx.vz = ax.vz * ((box[1].vx + box[0].vx) / 2);
                    cx.vx = SF_OL_FIX(cx.vx);
                    cx.vy = SF_OL_FIX(cx.vy);
                    cx.vz = SF_OL_FIX(cx.vz);
                    cz.vx = az.vx * ((box[1].vz + box[0].vz) / 2);
                    cz.vy = az.vy;
                    cz.vz = az.vz * ((box[1].vz + box[0].vz) / 2);
                    cz.vx = SF_OL_FIX(cz.vx);
                    cz.vy = SF_OL_FIX(cz.vy);
                    cz.vz = SF_OL_FIX(cz.vz);
                }
                center->vx = cx.vx + cz.vx;
                center->vy = cx.vy + cz.vy;
                center->vz = cx.vz + cz.vz;
                hx.vx = SF_OL_HALF(ex.vx);
                hx.vy = ex.vy;
                hx.vz = SF_OL_HALF(ex.vz);
                hz.vx = SF_OL_HALF(ez.vx);
                hz.vy = ez.vy;
                hz.vz = SF_OL_HALF(ez.vz);
                switch (count) {
                case 4:
                    points[0].vx = ez.vx - ex.vx;
                    points[0].vy = ez.vy - ex.vy;
                    points[0].vz = ez.vz - ex.vz;
                    points[1].vx = ez.vx + ex.vx;
                    points[1].vy = ez.vy + ex.vy;
                    points[1].vz = ez.vz + ex.vz;
                    SF_OL_MIRROR(&points[2], &points[0]);
                    SF_OL_MIRROR(&points[3], &points[1]);
                    break;
                default:
                    return 0;
                }
                for (i = 0; i < count; i++) {
                    points[i].vx += center->vx;
                    points[i].vy += center->vy;
                    points[i].vz += center->vz;
                }
                return 1;
            }
        }
    }
    return 0;
#undef SF_OL_FIX
#undef SF_OL_HALF
#undef SF_OL_MIRROR
#undef ax
#undef az
#undef ex
#undef ez
#undef hx
#undef hz
#undef cx
#undef cz
#undef box
#undef basis
#undef joints
#undef reach
#undef plus
#undef obj
#undef center
#undef points
}
