#include "sf/recovered.h"

/* Scale the limbs, shift groups around their pivots, then correct bone 14.
 * The quaternion and undo-rotation temporaries share the same stack space. */
void iGameSysGobjForceFemaleSkeletonHackStep2(uint8_t *gobj)
{
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        int16_t x, y, z, pad;
    } ShortVec;
    typedef struct {
        int16_t m[3][3];
        int32_t x, y, z;
    } Matrix;
    typedef struct {
        Matrix mat;
        uint8_t pad[12];
        uint8_t dirty;
    } Frame;
    typedef struct {
        Matrix mat;
        Frame *frame;
    } Bone;
    typedef struct {
        int32_t data[10];
        uint32_t flags;
        int32_t ref[4], t, amount;
    } Slerp;
    extern uint8_t mBonesModArmLength[][4];
    extern int16_t mBonesModButtSwayClamp[];
    extern const Vec bonesTilt, bonesTurn, bonesUndoTilt;
    extern int32_t iBonesModGetSkeletonType(uint8_t *);
    extern void EGSGeometry_VectorRotateYXZ(Vec *, Vec *, Vec *);
    extern void EGSQuatFromYXZ(int32_t *, int32_t *);
    extern void sf_func_80029194(uint8_t *, int32_t *, int32_t *);
    extern void EGSQuatSlerp(void *, int32_t *);
    extern void EGSQuatToMatrixRot(int32_t *, Matrix *);
    extern void RotMatrixYXZ(ShortVec *, Matrix *);
    extern void MulMatrix0(Matrix *, Matrix *, Matrix *);
    extern void iBonesModRotateLegsAndArms(uint8_t *);
    register uint8_t *model __asm__("$18") = *(uint8_t **)(gobj + 8);
    int type = iBonesModGetSkeletonType(gobj);
    Bone *bone;
    int male = type == 4;
    int i, axis, row;
    Frame *frame;
    Vec tilt, pos, rotated, delta, temp;
    Slerp blend;
    Vec turn;
    Matrix local, world;
    uint8_t adjust;
    register int32_t *anglesIn __asm__("$4");
    union {
        struct {
            Vec q, target;
        } quat;
        struct {
            Vec undo;
            Matrix rotation;
            ShortVec angles;
        } rot;
    } work;
#define BONE(n) (*(Bone ***)(model + 24))[n]
#define SCALE(n, amount, divisor)                                                                          \
    bone = BONE(n);                                                                                        \
    for (row = 0; row < 3; ++row)                                                                          \
        bone->mat.m[row][axis] = bone->mat.m[row][axis] * (amount) / (divisor);                            \
    bone->frame->dirty = 1
#define SHIFT(n, match)                                                                                    \
    bone = BONE(n);                                                                                        \
    frame = bone->frame;                                                                                   \
    pos.x = frame->mat.x;                                                                                  \
    pos.y = frame->mat.y;                                                                                  \
    pos.z = frame->mat.z;                                                                                  \
    EGSGeometry_VectorRotateYXZ(&pos, &tilt, &rotated);                                                    \
    delta.x = rotated.x - pos.x;                                                                           \
    delta.y = rotated.y - pos.y;                                                                           \
    delta.z = rotated.z - pos.z;                                                                           \
    EGSFrameTransformVector((uint32_t *)&delta, *(SfFrame **)(model + 12), 0, (uint32_t *)&delta);         \
    for (i = 0; i < 15; ++i) {                                                                             \
        if (match) {                                                                                       \
            bone = BONE(i);                                                                                \
            temp.x = bone->mat.x;                                                                          \
            temp.y = bone->mat.y;                                                                          \
            temp.z = bone->mat.z;                                                                          \
            temp.x += delta.x;                                                                             \
            temp.y += delta.y;                                                                             \
            temp.z += delta.z;                                                                             \
            bone->mat.x = temp.x;                                                                          \
            bone->mat.y = temp.y;                                                                          \
            bone->mat.z = temp.z;                                                                          \
        }                                                                                                  \
    }
#define FLIP(mtx)                                                                                          \
    (mtx).m[0][1] = -(mtx).m[0][1];                                                                        \
    (mtx).m[1][0] = -(mtx).m[1][0];                                                                        \
    (mtx).m[1][2] = -(mtx).m[1][2];                                                                        \
    (mtx).m[2][1] = -(mtx).m[2][1]
    axis = 1;
    if (!male) {
        SCALE(5, mBonesModArmLength[type][0], 31);
        SCALE(11, mBonesModArmLength[type][1], 34);
        SCALE(3, mBonesModArmLength[type][2], 29);
        SCALE(9, mBonesModArmLength[type][3] - 2, 28);
    }
    if (!gMultiPlayerFlag) {
        tilt = bonesTilt;
        SHIFT(13, i == 13 || i == 0 || i == 5 || i == 11 || i == 3 || i == 9 || i == 2 || i == 8);
        SHIFT(6, i == 6 || i == 4 || i == 1);
        SHIFT(12, i == 12 || i == 10 || i == 7);
    }
    turn = bonesTurn;
    {
        uint8_t *state = *(uint8_t **)(gobj + 16);
        register uint8_t active __asm__("$6") = 0;
        if (state[12] == 1) {
            uint32_t *words = (uint32_t *)state;
            int bit = 3;
            int tag = (uintptr_t)words & 3;
            int word;
            uint32_t mask;
            if (tag) {
                bit += tag << 3;
                words = (uint32_t *)((uintptr_t)words & ~3u);
            }
            word = bit >> 5;
            mask = 1u << (bit & 31);
            if (words[word] & mask)
                active = 1;
        }
        {
            register uint8_t enabled __asm__("$19") = active;
            __asm__("" : "=r"(enabled) : "0"(enabled));
            adjust = enabled;
        }
    }
    type = mBonesModButtSwayClamp[type];
    anglesIn = &temp.x;
    if (adjust) {
        int limit;
        register int32_t *result __asm__("$16");
        register int32_t *end __asm__("$6");
        register Slerp *record __asm__("$4");
        register int32_t *start __asm__("$5");
        __asm__ volatile("" : : "r"(anglesIn) : "memory");
        temp.x = -(*(int16_t **)(model + 36))[56];
        temp.y = (*(int16_t **)(model + 36))[57];
        temp.z = -(*(int16_t **)(model + 36))[58];
        EGSQuatFromYXZ(anglesIn, &work.quat.q.x);
        EGSQuatFromYXZ(&turn.x, &work.quat.target.x);
        /* Retail recomputes these stack addresses instead of saving them across calls. */
        record = &blend;
        __asm__("la %0,%1" : "=r"(result) : "m"(work.quat.q), "r"(record));
        start = result;
        __asm__("la %0,%1" : "=r"(end) : "m"(work.quat.target), "r"(start));
        /* Preserve the incoming stack word except for the reference-quaternion bit. */
        __asm__("" : "=m"(blend.flags));
        blend.flags &= ~2;
        sf_func_80029194((uint8_t *)record, start, end);
        start = result;
        __asm__("" : : "r"(start));
        limit = 4096;
        blend.t = 0;
        blend.amount = type;
        blend.t = type;
        if (type > limit)
            blend.t = limit;
        else if (type < -4096)
            blend.t = -4096;
        else
            blend.t = type;
        EGSQuatSlerp(&blend, start);
        /* Retail reloads both fields but discards them before converting the result. */
        {
            register int step __asm__("$3") = blend.amount;
            register int current __asm__("$4");
            __asm__("" : : "r"(step));
            current = blend.t;
            __asm__("" : : "r"(step), "r"(current));
        }
        {
            register int32_t *quat __asm__("$4");
            __asm__("la %0,%1" : "=r"(quat) : "m"(work.quat.q));
            EGSQuatToMatrixRot(quat, &local);
        }
        FLIP(local);
    }
    __asm__ volatile("" : : : "$4");
    bone = BONE(14);
    {
#define undo work.rot.undo
#define rotation work.rot.rotation
#define angles work.rot.angles
        register Matrix *base __asm__("$4");
        undo = bonesUndoTilt;
        {
            ShortVec v;
            memset(&v, 0, sizeof(v));
            v.x = undo.x;
            v.y = undo.y;
            v.z = undo.z;
            angles = v;
        }
        RotMatrixYXZ(&angles, &rotation);
        base = &local;
        if (!adjust) {
            register Matrix *r __asm__("$5");
            base = &bone->mat;
            __asm__("la %0,%1" : "=r"(r) : "m"(rotation), "r"(base));
            MulMatrix0(base, r, &bone->mat);
        } else {
            Matrix *m;
            register Matrix *r __asm__("$5");
            __asm__("la %0,%1" : "=r"(r) : "m"(rotation), "r"(base));
            MulMatrix0(base, r, &bone->mat);
            m = *(Matrix **)(*(uint8_t **)(gobj + 8) + 12);
            world.m[0][0] = m->m[0][0];
            world.m[0][1] = -m->m[0][1];
            world.m[0][2] = m->m[0][2];
            world.m[1][0] = -m->m[1][0];
            world.m[1][1] = m->m[1][1];
            world.m[1][2] = -m->m[1][2];
            world.m[2][0] = m->m[2][0];
            world.m[2][1] = -m->m[2][1];
            world.m[2][2] = m->m[2][2];
            world.x = m->x;
            world.y = -m->y;
            world.z = m->z;
            FLIP(world);
            MulMatrix0(&world, &bone->mat, &bone->mat);
        }
    }
    bone->frame->dirty = 1;
    iBonesModRotateLegsAndArms(gobj);
#undef BONE
#undef SCALE
#undef SHIFT
#undef FLIP
#undef undo
#undef rotation
#undef angles
}
