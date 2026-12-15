#include "sf/recovered.h"

/* iGameSysGobjForceFemaleSkeletonHackStep1: SYPHON.MAP name (SF2 counterpart by size 336 and references iBonesModGetSkeletonType, mBonesModShoulderWidth, mBonesModArmLength). Writes per-skeleton shoulder width and arm lengths into the bone frames. The comparison kept in a boolean local reproduces retail's xori/beqz. */
void iGameSysGobjForceFemaleSkeletonHackStep1(uint8_t *gobj)
{
    extern uint8_t mBonesModShoulderWidth[];
    extern uint8_t mBonesModArmLength[][4];
    extern int32_t iBonesModGetSkeletonType(uint8_t *gobj);
    uint8_t *model = *(uint8_t **)(gobj + 8);
    int32_t type = iBonesModGetSkeletonType(gobj);
    SfBone *bone;

    int32_t male = type == 4;
    if (male)
        return;
    bone = (*(SfBone ***)(model + 0x18))[5];
    bone->frame_20->x_14 = mBonesModShoulderWidth[type];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[11];
    bone->frame_20->x_14 = -mBonesModShoulderWidth[type];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[3];
    bone->frame_20->y_18 = mBonesModArmLength[type][0];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[9];
    bone->frame_20->y_18 = mBonesModArmLength[type][1];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[2];
    bone->frame_20->y_18 = mBonesModArmLength[type][2];
    bone->frame_20->dirty_2c = 1;
    bone = (*(SfBone ***)(model + 0x18))[8];
    bone->frame_20->y_18 = mBonesModArmLength[type][3];
}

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

/* iShrinkPlayerWhenCrawling (SYPHON.MAP; gPlayerInfo, EGSFrameGetPosition, EGSFrameSetPositionParent,
 * EGSMathFIXMul). For a player game object in a crawl-capable state (model flag bit 36 set, animation slot 0
 * free) it saves the 15 skeleton frame positions (work +0x110) on entering the crawl and sets them to a quarter
 * (FIX 0x400) while crawling; leaving the crawl restores the saved positions. The crawl flag lives at work +0x10C.
 * The first scaled component is written through an integer-cast address (a non-aggregate store, so the next
 * load may pass it as in retail). */
void iShrinkPlayerWhenCrawling(uint8_t *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern struct { uint8_t *gobj_000; uint8_t pad_004[0x558]; uint8_t *gobj_55c; } gPlayerInfo;
    extern void EGSFrameSetPositionParent(uint8_t *frame, int32_t *position);
    uint8_t *work;
    uint8_t *crawl;
    SfLosVector *saved;
    uint8_t *anim;
    uint8_t *info;
    uint8_t shrink;
    int32_t *pos;
    int32_t i;
    int32_t scaled[3];

    if (gobj == gPlayerInfo.gobj_000 || gobj == gPlayerInfo.gobj_55c) {
        work = *(uint8_t **)(gobj + 32);
        if (gobj != 0) {
            info = *(uint8_t **)(gobj + 8);
            if (info != 0 && (uint8_t)(gobj[38] - 1) < 2 && (*(uint32_t *)(*(uint8_t **)(info + 16) + 40) & 0x400000)
                && !(info[8] & 0x10) && *(int32_t *)(gobj + 12) != 0) {
                shrink = 0;
                crawl = work + 268;
                saved = (SfLosVector *)(work + 272);
                anim = info;
                if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 36) && *(int32_t *)anim == 0) {
                    shrink = 1;
                }
                if (*crawl == 0) {
                    if (shrink) {
                        for (i = 0, pos = (int32_t *)saved; i < 15; i++) {
                            uint8_t *frame = (*(uint8_t ***)(anim + 24))[i];
                            EGSFrameGetPosition((SfFrame *)frame, *(SfFrame **)(*(uint8_t **)(frame + 32) + 32), (uint32_t *)pos);
                            pos += 4;
                        }
                    }
                } else if (!shrink) {
                    for (i = 0, pos = (int32_t *)saved; i < 15; i++) {
                        EGSFrameSetPositionParent((*(uint8_t ***)(anim + 24))[i], pos);
                        pos += 4;
                    }
                }
                if (shrink) {
                    for (i = 0; i < 15; i++) {
                        *(int32_t *)((uint32_t)scaled + 0) = EGSMathFIXMul(saved[i].vx, 1024);
                        scaled[1] = EGSMathFIXMul(saved[i].vy, 1024);
                        scaled[2] = EGSMathFIXMul(saved[i].vz, 1024);
                        EGSFrameSetPositionParent((*(uint8_t ***)(anim + 24))[i], scaled);
                    }
                }
                *crawl = shrink;
            }
        }
    }
#undef BIT_ARRAY_TEST
}

/* BonesMod* sequence (SYPHON.MAP names), ported from SF3 main-b; gate helper iBonesModApplies in sf/recovered.h. */
void BonesModLengths(uint8_t *gobj)
{
    void iGameSysGobjForceFemaleSkeletonHackStep1(uint8_t *gobj);
    void iShrinkPlayerWhenCrawling(uint8_t *gobj);
    if (iBonesModApplies(gobj)) {
        iGameSysGobjForceFemaleSkeletonHackStep1(gobj);
        iShrinkPlayerWhenCrawling(gobj);
    }
}

void BonesModScalesAndAngles(uint8_t *gobj)
{
    void iGameSysGobjForceFemaleSkeletonHackStep2(uint8_t *gobj);
    if (iBonesModApplies(gobj)) {
        iGameSysGobjForceFemaleSkeletonHackStep2(gobj);
    }
}

void BonesModUndo(uint8_t *gobj)
{
    void EGSFrameUpdateHierarchy(SfAddress frame);
    if (iBonesModApplies(gobj)) {
        EGSFrameUpdateHierarchy(*(SfAddress *)(*(uint8_t **)(gobj + 8) + 0xc));
    }
}

void MATRIX_180_AROUND_Y(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[0][0];
    m[3] = v[0][1];
    m[6] = v[0][2];
    m[1] = v[1][0];
    m[4] = v[1][1];
    m[7] = v[1][2];
    m[2] = v[2][0];
    m[5] = v[2][1];
    m[8] = v[2][2];
}

void LEGS_MATRIX_TRANSFORM_AFTER_GET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[0][0];
    m[3] = v[0][1];
    m[6] = v[0][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

void LEGS_MATRIX_TRANSFORM_BEFORE_SET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[0][0];
    m[3] = v[0][1];
    m[6] = v[0][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

void RUARM_MATRIX_TRANSFORM_AFTER_GET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    m[0] = v[2][0];
    m[3] = v[2][1];
    m[6] = v[2][2];
    m[1] = v[0][0];
    m[4] = v[0][1];
    m[7] = v[0][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

void RUARM_MATRIX_TRANSFORM_BEFORE_SET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}

void LUARM_MATRIX_TRANSFORM_AFTER_GET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[1][0] = -v[1][0];
    v[1][1] = -v[1][1];
    v[1][2] = -v[1][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[2][0];
    m[3] = v[2][1];
    m[6] = v[2][2];
    m[1] = v[0][0];
    m[4] = v[0][1];
    m[7] = v[0][2];
    m[2] = v[1][0];
    m[5] = v[1][1];
    m[8] = v[1][2];
}

void LUARM_MATRIX_TRANSFORM_BEFORE_SET(int16_t *m)
{
    int32_t v[3][4];
    v[0][0] = m[0];
    v[0][1] = m[3];
    v[0][2] = m[6];
    v[1][0] = m[1];
    v[1][1] = m[4];
    v[1][2] = m[7];
    v[2][0] = m[2];
    v[2][1] = m[5];
    v[2][2] = m[8];
    v[0][0] = -v[0][0];
    v[0][1] = -v[0][1];
    v[0][2] = -v[0][2];
    v[2][0] = -v[2][0];
    v[2][1] = -v[2][1];
    v[2][2] = -v[2][2];
    m[0] = v[1][0];
    m[3] = v[1][1];
    m[6] = v[1][2];
    m[1] = v[2][0];
    m[4] = v[2][1];
    m[7] = v[2][2];
    m[2] = v[0][0];
    m[5] = v[0][1];
    m[8] = v[0][2];
}

uint32_t iBonesModGetSkeletonState(uint8_t a0, uint8_t a1, uint8_t a2,
                                   uint8_t a3, uint8_t a4, uint8_t a5)
{
    uint32_t state = a0 != 0;
    if (a1) state = 2;
    if (a2) state = 3;
    if (a3) state = 4;
    if (a4) state = 5;
    if (a5) state = 6;
    return state;
}

void iBonesModRotateLeg(uint8_t *input_skeleton, int32_t side, const int32_t *axis,
                       int32_t tilt_amount, int32_t bend_amount, int32_t alternate_tilt,
                       int32_t alternate_bend, const uint8_t *input_flags)
{
    typedef struct LegMatrix {
        uint16_t rotation[9];
        uint16_t pad;
        int32_t position[3];
    } LegMatrix;
    typedef struct LegBone {
        LegMatrix matrix;
        uint8_t *frame;
    } LegBone;
    typedef union LegRotationScratch {
        LegMatrix matrix;
        struct {
            int32_t angle[4];
            uint32_t normal[4];
        } tilt;
    } LegRotationScratch;
    extern void EGSQuatFromAngleAxis(int32_t *angle_axis, int32_t *quat);
    extern void EGSQuatToMatrixRot(int32_t *quat, uint16_t *rotation);
    extern void MulMatrix0(const LegMatrix *left, const LegMatrix *right, LegMatrix *out);
    extern void CompMatrixLV(const LegMatrix *left, const LegMatrix *right, LegMatrix *out);
    struct {
        LegMatrix upper;
        LegMatrix lower;
        int32_t knee[4];
        int32_t hip[4];
        int32_t foot[4];
        LegMatrix combined;
        int32_t tilt_axis[4];
        int32_t shared_axis[4];
        LegRotationScratch rotation;
        int32_t final_origin[4];
        int32_t final_angle[4];
        uint32_t final_normal[4];
    } scratch;
    register uint8_t *skeleton __asm__("$8");
    register const uint8_t *flags __asm__("$7");
    register int32_t alt_tilt __asm__("$10");
    register int32_t alt_bend __asm__("$9");
    register uint8_t *bones __asm__("$5");
    register LegBone *upper_bone __asm__("$17");
    register LegBone *lower_bone __asm__("$18");
    register LegBone *foot_bone __asm__("$20");
    register const int32_t *bend_axis __asm__("$23");
    register int32_t tilt_scale __asm__("$19");
    register int32_t bend_scale __asm__("$21");
    register int32_t sign __asm__("$22");
    register uint8_t tilt;
    register int32_t *normalized_axis __asm__("$16");
    register int32_t upper_index __asm__("$2");
    register int32_t lower_index __asm__("$4");
    register int32_t foot_index __asm__("$3");
    int32_t magnitude;
    register int32_t mirror_x __asm__("$6");
    register int32_t mirror_y __asm__("$5");
    register int32_t mirror_z __asm__("$4");

#define KEEP_INT(value) __asm__("" : "=r"(value) : "0"(value))
#define READ_WORD(value, field) __asm__ volatile ("lw %0,%1" : "=r"(value) : "m"(field))
#define STORE_WORD(field, value) __asm__ volatile ("sw %1,%0" : "=m"(field) : "r"(value))
#define COPY_MIRRORED_ROT(dst, src) do {                       \
    (dst).rotation[0] = (src).rotation[0];                    \
    (dst).rotation[1] = -(src).rotation[1];                   \
    (dst).rotation[2] = (src).rotation[2];                    \
    (dst).rotation[3] = -(src).rotation[3];                   \
    (dst).rotation[4] = (src).rotation[4];                    \
    (dst).rotation[5] = -(src).rotation[5];                   \
    (dst).rotation[6] = (src).rotation[6];                    \
    (dst).rotation[7] = -(src).rotation[7];                   \
    (dst).rotation[8] = (src).rotation[8];                    \
} while (0)
#define COPY_MIRRORED_POS(dst, src) do {                      \
    register int32_t y __asm__("$2");                          \
    register int32_t z __asm__("$3");                          \
    READ_WORD(y, (src)[0]);                                    \
    STORE_WORD((dst)[0], y);                                   \
    READ_WORD(y, (src)[1]);                                    \
    STORE_WORD((dst)[1], y);                                   \
    READ_WORD(z, (src)[2]);                                    \
    y = -y;                                                   \
    STORE_WORD((dst)[1], y);                                   \
    STORE_WORD((dst)[2], z);                                   \
} while (0)
    tilt_scale = tilt_amount;
    KEEP_INT(tilt_scale);
    flags = input_flags;
    KEEP_INT(flags);
    bend_scale = bend_amount;
    alt_tilt = alternate_tilt;
    __asm__("" : "=r"(bend_scale), "=r"(alt_tilt) : "0"(bend_scale), "1"(alt_tilt));
    skeleton = input_skeleton;
    KEEP_INT(skeleton);
    bend_axis = axis;
    KEEP_INT(bend_axis);
    __asm__("" : : : "$30");
    {
        register unsigned bits __asm__("$2");
        __asm__ volatile ("lbu %0,%2\n\tlw %1,%3" : "=r"(bits), "=r"(alt_bend)
                          : "m"(flags[1]), "m"(alternate_bend));
        if (bits & 0x80) {
            bits = flags[0] & 4;
            KEEP_INT(bits);
            bits = bits == 0;
            KEEP_INT(bits);
            tilt = bits;
        } else {
            tilt = 0;
        }
    }
    __asm__("" : "=r"(tilt), "=r"(alt_bend) : "0"(tilt), "1"(alt_bend));
    if (side == 1) {
        upper_index = 12;
        lower_index = 10;
        foot_index = 7;
        sign = 1;
    } else {
        upper_index = 6;
        lower_index = 4;
        foot_index = 1;
        sign = -1;
    }
    upper_index <<= 2;
    lower_index <<= 2;
    __asm__("" : "=r"(upper_index), "=r"(lower_index), "=r"(sign)
            : "0"(upper_index), "1"(lower_index), "2"(sign));
    bones = *(uint8_t **)(skeleton + 24);
    KEEP_INT(bones);
    foot_index <<= 2;
    __asm__("addu %0,%0,%3\n\taddu %1,%1,%3\n\taddu %2,%2,%3"
            : "=r"(upper_index), "=r"(lower_index), "=r"(foot_index)
            : "r"(bones), "0"(upper_index), "1"(lower_index), "2"(foot_index));
    upper_bone = *(LegBone **)(uintptr_t)upper_index;
    lower_bone = *(LegBone **)(uintptr_t)lower_index;
    foot_bone = *(LegBone **)(uintptr_t)foot_index;
    __asm__("" : "=r"(upper_bone), "=r"(lower_bone), "=r"(foot_bone)
            : "0"(upper_bone), "1"(lower_bone), "2"(foot_bone));
    scratch.upper.rotation[0] = upper_bone->matrix.rotation[0];
    {
        register int32_t half __asm__("$2") = upper_bone->matrix.rotation[1];
        KEEP_INT(half);
        mirror_x = -half;
    }
    KEEP_INT(mirror_x);
    scratch.upper.rotation[1] = mirror_x;
    scratch.upper.rotation[2] = upper_bone->matrix.rotation[2];
    scratch.upper.rotation[3] = -upper_bone->matrix.rotation[3];
    mirror_y = upper_bone->matrix.rotation[4];
    KEEP_INT(mirror_y);
    scratch.upper.rotation[4] = mirror_y;
    scratch.upper.rotation[5] = -upper_bone->matrix.rotation[5];
    scratch.upper.rotation[6] = upper_bone->matrix.rotation[6];
    {
        register int32_t half __asm__("$2") = upper_bone->matrix.rotation[7];
        KEEP_INT(half);
        mirror_z = -half;
    }
    KEEP_INT(mirror_z);
    scratch.upper.rotation[7] = mirror_z;
    scratch.upper.rotation[8] = upper_bone->matrix.rotation[8];
    COPY_MIRRORED_ROT(scratch.lower, lower_bone->matrix);
    scratch.lower.position[0] = lower_bone->matrix.position[0];
    scratch.lower.position[1] = -lower_bone->matrix.position[1];
    scratch.lower.position[2] = lower_bone->matrix.position[2];
    COPY_MIRRORED_POS(scratch.knee, upper_bone->matrix.position);
    COPY_MIRRORED_POS(scratch.hip, lower_bone->matrix.position);
    COPY_MIRRORED_POS(scratch.foot, foot_bone->matrix.position);
    if (flags[2] & 2) {
        register int32_t x __asm__("$2") = (int16_t)mirror_x;
        register int32_t y __asm__("$3") = (int16_t)mirror_y;
        register int32_t z __asm__("$4") = (int16_t)mirror_z;
        KEEP_INT(x);
        KEEP_INT(y);
        KEEP_INT(z);
        ((volatile int32_t *)scratch.tilt_axis)[0] = x;
        x = -x;
        KEEP_INT(x);
        ((volatile int32_t *)scratch.tilt_axis)[1] = y;
        y = -y;
        KEEP_INT(y);
        ((volatile int32_t *)scratch.tilt_axis)[2] = z;
        z = -z;
        KEEP_INT(z);
        ((volatile int32_t *)scratch.tilt_axis)[0] = x;
        STORE_WORD(scratch.tilt_axis[1], y);
        scratch.tilt_axis[2] = z;
        if (y > 0) {
            bend_scale = -alt_bend;
            tilt_scale = -alt_tilt;
        }
    }
    if (tilt) {
        register int32_t *angle_data __asm__("$16");
        register int32_t *quat_data __asm__("$19");
        tilt_scale *= sign;
        /* Keep the multiply in the tilt branch's delay slot. */
        KEEP_INT(sign);
        normalized_axis = scratch.tilt_axis;
        KEEP_INT(normalized_axis);
        scratch.tilt_axis[0] = scratch.hip[0] - scratch.knee[0];
        scratch.tilt_axis[1] = scratch.hip[1] - scratch.knee[1];
        scratch.tilt_axis[2] = scratch.hip[2] - scratch.knee[2];
        GTEMath_VectorNormal((const uint32_t *)normalized_axis, (uint32_t *)normalized_axis);
        scratch.tilt_axis[0] = EGSMathFIXMul(scratch.tilt_axis[0], tilt_scale);
        scratch.tilt_axis[1] = EGSMathFIXMul(scratch.tilt_axis[1], tilt_scale);
        scratch.tilt_axis[2] = EGSMathFIXMul(scratch.tilt_axis[2], tilt_scale);
        magnitude = EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)normalized_axis, scratch.rotation.tilt.normal);
        quat_data = scratch.shared_axis;
        KEEP_INT(quat_data);
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = scratch.rotation.tilt.angle;
        KEEP_INT(angle_data);
        scratch.rotation.tilt.angle[0] = magnitude >> 12;
        scratch.rotation.tilt.angle[1] = scratch.rotation.tilt.normal[0];
        scratch.rotation.tilt.angle[2] = scratch.rotation.tilt.normal[1];
        scratch.rotation.tilt.angle[3] = scratch.rotation.tilt.normal[2];
        EGSQuatFromAngleAxis(angle_data, quat_data);
        EGSQuatToMatrixRot(quat_data, scratch.combined.rotation);
    }
    {
        register int32_t negative_sign __asm__("$2") = -sign;
        KEEP_INT(negative_sign);
        bend_scale *= negative_sign;
    }
    scratch.shared_axis[0] = EGSMathFIXMul(bend_axis[0], bend_scale);
    {
        register int32_t result __asm__("$2") = EGSMathFIXMul(bend_axis[1], bend_scale);
        STORE_WORD(scratch.shared_axis[1], result);
    }
    {
        register int32_t component __asm__("$4") = bend_axis[2];
        KEEP_INT(component);
        scratch.shared_axis[2] = EGSMathFIXMul(component, bend_scale);
    }
    magnitude = EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)scratch.shared_axis, scratch.final_normal);
    {
        register int32_t *angle_data __asm__("$16");
        register int32_t *quat_data __asm__("$19") = scratch.final_origin;
        KEEP_INT(quat_data);
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = scratch.final_angle;
        KEEP_INT(angle_data);
        scratch.final_angle[0] = magnitude >> 12;
        scratch.final_angle[1] = scratch.final_normal[0];
        scratch.final_angle[2] = scratch.final_normal[1];
        scratch.final_angle[3] = scratch.final_normal[2];
        EGSQuatFromAngleAxis(angle_data, quat_data);
        EGSQuatToMatrixRot(quat_data, scratch.rotation.matrix.rotation);
    }
    KEEP_INT(tilt);
    {
        register unsigned use_tilt __asm__("$2") = tilt;
        register LegMatrix *rotation_src __asm__("$4");
        register uint8_t *frame __asm__("$29");
        KEEP_INT(use_tilt);
        __asm__("" : "=r"(frame) : "r"(use_tilt));
        /* The rotation scratch starts at sp+192 in the retail frame. */
        rotation_src = (LegMatrix *)(frame + 192);
        if (use_tilt) {
            MulMatrix0(rotation_src, &scratch.combined, &scratch.combined);
        } else {
            scratch.combined = scratch.rotation.matrix;
        }
    }

    scratch.final_origin[0] = -scratch.knee[0];
    scratch.final_origin[1] = -scratch.knee[1];
    scratch.final_origin[2] = -scratch.knee[2];
    ApplyMatrixLV((const uint8_t *)&scratch.combined, (const uint32_t *)scratch.final_origin,
                  (uint32_t *)scratch.final_origin);
    {
        register int32_t x __asm__("$7");
        register int32_t z __asm__("$2");
        register int32_t y __asm__("$3");
        register int32_t delta_x __asm__("$2");
        register int32_t delta_y __asm__("$8");
        register int32_t delta_z __asm__("$9");
        register LegMatrix *multiply_left __asm__("$4") = &scratch.combined;
        register LegMatrix *multiply_right __asm__("$5") = &scratch.upper;
        register LegMatrix *multiply_out __asm__("$6");
        KEEP_INT(multiply_right);
        multiply_out = multiply_right;
        __asm__("" : "=r"(multiply_left), "=r"(multiply_right), "=r"(multiply_out)
                : "0"(multiply_left), "1"(multiply_right), "2"(multiply_out));
        __asm__ volatile ("lw %0,%5\n\tlw %1,%6\n\tlw %2,%7\n\tlw %3,%8\n\tlw %4,%9"
                          : "=r"(x), "=r"(delta_x), "=r"(y), "=r"(delta_y), "=r"(delta_z)
                          : "m"(scratch.knee[0]), "m"(scratch.final_origin[0]), "m"(scratch.knee[1]),
                            "m"(scratch.final_origin[1]), "m"(scratch.final_origin[2]));
        x += delta_x;
        KEEP_INT(x);
        READ_WORD(z, scratch.knee[2]);
        y += delta_y;
        scratch.final_origin[0] = x;
        scratch.final_origin[1] = y;
        scratch.combined.position[0] = x;
        STORE_WORD(scratch.combined.position[1], y);
        z += delta_z;
        scratch.final_origin[2] = z;
        scratch.combined.position[2] = z;
        MulMatrix0(multiply_left, multiply_right, multiply_out);
    }
    CompMatrixLV(&scratch.combined, &scratch.lower, &scratch.lower);
    ApplyMatrixLV((const uint8_t *)&scratch.combined, (const uint32_t *)scratch.foot,
                  (uint32_t *)scratch.foot);
    {
        register int32_t first __asm__("$3");
        register int32_t second __asm__("$2");
        register int32_t y __asm__("$5");
        register int32_t tx __asm__("$3");
        register int32_t ty __asm__("$4");
        register int32_t tz __asm__("$4");
#define READ_HALF(value, field) __asm__ volatile ("lhu %0,%1" : "=r"(value) : "m"(field))
        __asm__ volatile ("lw %0,%4\n\tlw %1,%5\n\tlw %2,%6\n\tlw %3,%7"
                          : "=r"(second), "=r"(tx), "=r"(y), "=r"(ty)
                          : "m"(scratch.foot[0]), "m"(scratch.combined.position[0]),
                            "m"(scratch.foot[1]), "m"(scratch.combined.position[1]));
        second += tx;
        y += ty;
        ((volatile int32_t *)scratch.foot)[0] = second;
        __asm__ volatile ("lw %0,%2\n\tlw %1,%3" : "=r"(second), "=r"(tz)
                          : "m"(scratch.foot[2]), "m"(scratch.combined.position[2]));
        READ_HALF(first, scratch.upper.rotation[1]);
        ((volatile int32_t *)scratch.foot)[1] = y;
        y = -y;
        KEEP_INT(y);
        ((volatile int32_t *)scratch.foot)[1] = y;
        __asm__ volatile("" : "=m"(scratch.foot[1]) : "m"(scratch.foot[1]), "r"(second), "r"(tz));
        ((volatile int32_t *)scratch.foot)[2] = second + tz;
        READ_HALF(second, scratch.upper.rotation[3]);
        first = -first;
        scratch.upper.rotation[1] = first;
        READ_HALF(first, scratch.upper.rotation[5]);
        second = -second;
        scratch.upper.rotation[3] = second;
        READ_HALF(second, scratch.upper.rotation[7]);
        first = -first;
        scratch.upper.rotation[5] = first;
        READ_HALF(first, scratch.lower.rotation[1]);
        second = -second;
        scratch.upper.rotation[7] = second;
        READ_HALF(second, scratch.lower.rotation[3]);
        first = -first;
        scratch.lower.rotation[1] = first;
        READ_HALF(first, scratch.lower.rotation[5]);
        second = -second;
        scratch.lower.rotation[3] = second;
        READ_HALF(second, scratch.lower.rotation[7]);
        first = -first;
        scratch.lower.rotation[5] = first;
        first = scratch.lower.position[1];
        KEEP_INT(first);
        second = -second;
        scratch.lower.rotation[7] = second;
        READ_HALF(second, scratch.upper.rotation[0]);
        scratch.lower.position[1] = -first;
        upper_bone->matrix.rotation[0] = second;
#undef READ_HALF
    }
    upper_bone->matrix.rotation[1] = scratch.upper.rotation[1];
    upper_bone->matrix.rotation[2] = scratch.upper.rotation[2];
    upper_bone->matrix.rotation[3] = scratch.upper.rotation[3];
    upper_bone->matrix.rotation[4] = scratch.upper.rotation[4];
    upper_bone->matrix.rotation[5] = scratch.upper.rotation[5];
    upper_bone->matrix.rotation[6] = scratch.upper.rotation[6];
    upper_bone->matrix.rotation[7] = scratch.upper.rotation[7];
    upper_bone->matrix.rotation[8] = scratch.upper.rotation[8];
    lower_bone->matrix = scratch.lower;
    foot_bone->matrix.position[0] = scratch.foot[0];
    foot_bone->matrix.position[1] = scratch.foot[1];
    foot_bone->matrix.position[2] = scratch.foot[2];
    upper_bone->frame[44] = 1;
    lower_bone->frame[44] = 1;
    foot_bone->frame[44] = 1;
#undef COPY_MIRRORED_POS
#undef COPY_MIRRORED_ROT
#undef STORE_WORD
#undef READ_WORD
#undef KEEP_INT
}

void iBonesModRotateArm(uint8_t *input_skeleton, int32_t side, const int32_t *axis,
                       int32_t amplitude, int32_t input_alternate, const uint8_t *input_flags)
{
    typedef struct ArmMatrix {
        uint16_t rotation[9];
        uint16_t pad;
        int32_t position[3];
    } ArmMatrix;
    typedef struct ArmBone {
        ArmMatrix matrix;
        uint8_t *frame;
    } ArmBone;
    extern void EGSQuatFromAngleAxis(int32_t *angle_axis, int32_t *quat);
    extern void EGSQuatToMatrixRot(int32_t *quat, uint16_t *rotation);
    extern void MulMatrix0(const ArmMatrix *left, const ArmMatrix *right, ArmMatrix *out);
    extern void CompMatrixLV(const ArmMatrix *left, const ArmMatrix *right, ArmMatrix *out);
    ArmMatrix upper;
    ArmMatrix lower;
    int32_t shoulder[4];
    int32_t wrist[4];
    volatile int32_t bend[4];
    ArmMatrix rotate;
    int32_t scaled[4];
    int32_t origin[4];
    int32_t angle_axis[4];
    int32_t unit[4];
    register uint8_t *skeleton __asm__("$8");
    register int32_t alternate __asm__("$9");
    register const uint8_t *flags __asm__("$10");
    register uint8_t *bones __asm__("$5");
    register ArmBone *upper_bone __asm__("$17");
    register ArmBone *lower_bone __asm__("$19");
    register ArmBone *wrist_bone __asm__("$20");
    register int32_t blend __asm__("$16");
    register const int32_t *axis_data __asm__("$18");
    register int32_t sign __asm__("$7");
    register ArmMatrix *upper_result __asm__("$21");
    int32_t magnitude;
    register int32_t wrist_index __asm__("$3");
    register int32_t lower_index __asm__("$4");
    register int32_t upper_index __asm__("$2");
    register int32_t mirrored_x __asm__("$5");
    register int32_t mirrored_y __asm__("$6");
    register int32_t mirrored_z __asm__("$4");

#define KEEP_INT(value) __asm__("" : "=r"(value) : "0"(value))
#define COPY_MIRRORED_ROT(dst, src) do {                       \
    (dst).rotation[0] = (src).rotation[0];                    \
    (dst).rotation[1] = -(src).rotation[1];                   \
    (dst).rotation[2] = (src).rotation[2];                    \
    (dst).rotation[3] = -(src).rotation[3];                   \
    (dst).rotation[4] = (src).rotation[4];                    \
    (dst).rotation[5] = -(src).rotation[5];                   \
    (dst).rotation[6] = (src).rotation[6];                    \
    (dst).rotation[7] = -(src).rotation[7];                   \
    (dst).rotation[8] = (src).rotation[8];                    \
} while (0)
    alternate = input_alternate;
    flags = input_flags;
    __asm__("" : "=r"(alternate), "=r"(flags) : "0"(alternate), "1"(flags));
    skeleton = input_skeleton;
    KEEP_INT(skeleton);
    axis_data = axis;
    KEEP_INT(axis_data);
    blend = amplitude;
    KEEP_INT(blend);
    if (!alternate)
        return;
    if (side == 1) {
        upper_index = 11;
        lower_index = 9;
        wrist_index = 8;
        sign = 1;
    } else {
        upper_index = 5;
        lower_index = 3;
        wrist_index = 2;
        sign = -1;
    }
    upper_index <<= 2;
    lower_index <<= 2;
    __asm__("" : "=r"(lower_index), "=r"(upper_index), "=r"(sign)
            : "0"(lower_index), "1"(upper_index), "2"(sign));
    bones = *(uint8_t **)(skeleton + 24);
    __asm__("" : "=r"(bones) : "0"(bones));
    wrist_index <<= 2;
    __asm__("addu %0,%0,%3\n\taddu %1,%1,%3\n\taddu %2,%2,%3"
            : "=r"(upper_index), "=r"(lower_index), "=r"(wrist_index)
            : "r"(bones), "0"(upper_index), "1"(lower_index), "2"(wrist_index));
    upper_bone = *(ArmBone **)(uintptr_t)upper_index;
    lower_bone = *(ArmBone **)(uintptr_t)lower_index;
    wrist_bone = *(ArmBone **)(uintptr_t)wrist_index;
    __asm__("" : "=r"(upper_bone), "=r"(lower_bone), "=r"(wrist_bone), "=r"(blend)
            : "0"(upper_bone), "1"(lower_bone), "2"(wrist_bone), "3"(blend));
    upper.rotation[0] = upper_bone->matrix.rotation[0];
    mirrored_x = -(int32_t)upper_bone->matrix.rotation[1];
    upper.rotation[1] = mirrored_x;
    upper.rotation[2] = upper_bone->matrix.rotation[2];
    upper.rotation[3] = -upper_bone->matrix.rotation[3];
    mirrored_y = upper_bone->matrix.rotation[4];
    upper.rotation[4] = mirrored_y;
    upper.rotation[5] = -upper_bone->matrix.rotation[5];
    upper.rotation[6] = upper_bone->matrix.rotation[6];
    mirrored_z = -(int32_t)upper_bone->matrix.rotation[7];
    upper.rotation[7] = mirrored_z;
    upper.rotation[8] = upper_bone->matrix.rotation[8];
    COPY_MIRRORED_ROT(lower, lower_bone->matrix);
    lower.position[0] = lower_bone->matrix.position[0];
    upper_result = &upper;
    __asm__("" : "=r"(upper_result) : "0"(upper_result));
    {
        register int32_t tmp __asm__("$2");
        register int32_t last __asm__("$3");
/* The shifts fill the translation loads' delay slots on the retail compiler. */
#define LOAD_SHIFT(value, field, half, shift) \
        __asm__ volatile ("lw %0,%2\n\t" shift " %1,%1,16" \
                          : "=r"(value), "=r"(half) : "m"(field), "1"(half))
        LOAD_SHIFT(tmp, lower_bone->matrix.position[1], mirrored_x, "sll");
        lower.position[1] = -tmp;
        LOAD_SHIFT(tmp, lower_bone->matrix.position[2], mirrored_x, "sra");
        lower.position[2] = tmp;

        LOAD_SHIFT(tmp, upper_bone->matrix.position[0], mirrored_y, "sll");
        shoulder[0] = tmp;
        LOAD_SHIFT(tmp, upper_bone->matrix.position[1], mirrored_y, "sra");
        ((volatile int32_t *)shoulder)[1] = tmp;
        last = upper_bone->matrix.position[2];
        KEEP_INT(last);
        shoulder[1] = -tmp;
        shoulder[2] = last;

        LOAD_SHIFT(tmp, wrist_bone->matrix.position[0], mirrored_z, "sll");
        wrist[0] = tmp;
        LOAD_SHIFT(tmp, wrist_bone->matrix.position[1], mirrored_z, "sra");
#undef LOAD_SHIFT
        ((volatile int32_t *)wrist)[1] = tmp;
        last = wrist_bone->matrix.position[2];
        KEEP_INT(last);
        tmp = -tmp;
        KEEP_INT(tmp);
        bend[0] = mirrored_x;
        bend[1] = mirrored_y;
        bend[2] = mirrored_z;
        mirrored_x = -mirrored_x;
        mirrored_y = -mirrored_y;
        mirrored_z = -mirrored_z;
        wrist[1] = tmp;
        bend[0] = mirrored_x;
        bend[1] = mirrored_y;
        bend[2] = mirrored_z;
        wrist[2] = last;
        if (mirrored_y > 0)
            blend = -alternate;
        if (mirrored_y >= 0 && !(flags[2] & 1))
            return;
    }

    {
        register int32_t negative_sign __asm__("$2") = -sign;
        KEEP_INT(negative_sign);
        blend *= negative_sign;
    }
    scaled[0] = EGSMathFIXMul(axis_data[0], blend);
    {
        register int32_t y_scale __asm__("$2") = EGSMathFIXMul(axis_data[1], blend);
        __asm__ volatile ("sw %1,%0" : "=m"(scaled[1]) : "r"(y_scale));
    }
    {
        register int32_t component __asm__("$4") = axis_data[2];
        KEEP_INT(component);
        scaled[2] = EGSMathFIXMul(component, blend);
    }
    magnitude = EGSMath_VectorGetModulusAndNormalize((const SfOffset4 *)scaled, (uint32_t *)unit);
    {
        register int32_t *angle_data __asm__("$16");
        axis_data = origin;
        KEEP_INT(axis_data);
        if (magnitude < 0)
            magnitude += 4095;
        angle_data = angle_axis;
        KEEP_INT(angle_data);
        angle_axis[0] = magnitude >> 12;
        angle_axis[1] = unit[0];
        angle_axis[2] = unit[1];
        angle_axis[3] = unit[2];
        EGSQuatFromAngleAxis(angle_data, (int32_t *)axis_data);
        EGSQuatToMatrixRot((int32_t *)axis_data, rotate.rotation);
    }
    {
        register ArmMatrix *rotate_matrix __asm__("$16");
        register int32_t x __asm__("$7");
        register int32_t y __asm__("$3");
        register int32_t z __asm__("$2");
        register int32_t x_offset __asm__("$2");
        register int32_t y_offset __asm__("$8");
        register int32_t z_offset __asm__("$9");
        register ArmMatrix *multiply_left __asm__("$4");
        register ArmMatrix *multiply_right __asm__("$5");
        register ArmMatrix *multiply_out __asm__("$6");
        __asm__("la %0,%1" : "=r"(rotate_matrix) : "m"(rotate));
        origin[0] = -shoulder[0];
        origin[1] = -shoulder[1];
        origin[2] = -shoulder[2];
        ApplyMatrixLV((const uint8_t *)rotate_matrix, (const uint32_t *)axis_data, (uint32_t *)axis_data);
        multiply_left = rotate_matrix;
        multiply_right = upper_result;
        KEEP_INT(multiply_right);
        multiply_out = multiply_right;
        __asm__("" : "=r"(multiply_left), "=r"(multiply_right), "=r"(multiply_out)
                : "0"(multiply_left), "1"(multiply_right), "2"(multiply_out));
        __asm__ volatile ("lw %0,%5\n\tlw %1,%6\n\tlw %2,%7\n\tlw %3,%8\n\tlw %4,%9"
                          : "=r"(x), "=r"(x_offset), "=r"(y), "=r"(y_offset), "=r"(z_offset)
                          : "m"(shoulder[0]), "m"(origin[0]), "m"(shoulder[1]),
                            "m"(origin[1]), "m"(origin[2]));
        x += x_offset;
        z = shoulder[2];
        y += y_offset;
        z += z_offset;
        origin[0] = x;
        origin[1] = y;
        rotate.position[0] = x;
        rotate.position[1] = y;
        origin[2] = z;
        rotate.position[2] = z;
        MulMatrix0(multiply_left, multiply_right, multiply_out);
        CompMatrixLV(rotate_matrix, &lower, &lower);
        {
            register const uint8_t *matrix_arg __asm__("$4") = (const uint8_t *)rotate_matrix;
            register uint32_t *wrist_arg __asm__("$5");
            __asm__("la %0,%1" : "=r"(wrist_arg) : "m"(wrist[0]), "r"(matrix_arg));
            ApplyMatrixLV(matrix_arg, wrist_arg, wrist_arg);
        }
    }
    {
        register int32_t first __asm__("$3");
        register int32_t second __asm__("$2");
        register int32_t y __asm__("$5");
        register int32_t tx __asm__("$3");
        register int32_t ty __asm__("$4");
        register int32_t tz __asm__("$4");
#define READ_HALF(value, field) __asm__ volatile ("lhu %0,%1" : "=r"(value) : "m"(field))
        __asm__ volatile ("lw %0,%4\n\tlw %1,%5\n\tlw %2,%6\n\tlw %3,%7"
                          : "=r"(second), "=r"(tx), "=r"(y), "=r"(ty)
                          : "m"(wrist[0]), "m"(rotate.position[0]),
                            "m"(wrist[1]), "m"(rotate.position[1]));
        second += tx;
        y += ty;
        ((volatile int32_t *)wrist)[0] = second;
        __asm__ volatile ("lw %0,%2\n\tlw %1,%3" : "=r"(second), "=r"(tz)
                          : "m"(wrist[2]), "m"(rotate.position[2]));
        READ_HALF(first, upper.rotation[1]);
        ((volatile int32_t *)wrist)[1] = y;
        y = -y;
        KEEP_INT(y);
        ((volatile int32_t *)wrist)[1] = y;
        __asm__ volatile("" : "=m"(wrist[1]) : "m"(wrist[1]), "r"(second), "r"(tz));
        ((volatile int32_t *)wrist)[2] = second + tz;
        READ_HALF(second, upper.rotation[3]);
        first = -first;
        upper.rotation[1] = first;
        READ_HALF(first, upper.rotation[5]);
        second = -second;
        upper.rotation[3] = second;
        READ_HALF(second, upper.rotation[7]);
        first = -first;
        upper.rotation[5] = first;
        READ_HALF(first, lower.rotation[1]);
        second = -second;
        upper.rotation[7] = second;
        READ_HALF(second, lower.rotation[3]);
        first = -first;
        lower.rotation[1] = first;
        READ_HALF(first, lower.rotation[5]);
        second = -second;
        lower.rotation[3] = second;
        READ_HALF(second, lower.rotation[7]);
        first = -first;
        lower.rotation[5] = first;
        first = lower.position[1];
        KEEP_INT(first);
        second = -second;
        lower.rotation[7] = second;
        READ_HALF(second, upper.rotation[0]);
        lower.position[1] = -first;
        upper_bone->matrix.rotation[0] = second;
#undef READ_HALF
    }
    upper_bone->matrix.rotation[1] = upper.rotation[1];
    upper_bone->matrix.rotation[2] = upper.rotation[2];
    upper_bone->matrix.rotation[3] = upper.rotation[3];
    upper_bone->matrix.rotation[4] = upper.rotation[4];
    upper_bone->matrix.rotation[5] = upper.rotation[5];
    upper_bone->matrix.rotation[6] = upper.rotation[6];
    upper_bone->matrix.rotation[7] = upper.rotation[7];
    upper_bone->matrix.rotation[8] = upper.rotation[8];
    lower_bone->matrix = lower;
    wrist_bone->matrix.position[0] = wrist[0];
    wrist_bone->matrix.position[1] = wrist[1];
    wrist_bone->matrix.position[2] = wrist[2];
    upper_bone->frame[44] = 1;
    lower_bone->frame[44] = 1;
    wrist_bone->frame[44] = 1;
#undef COPY_MIRRORED_ROT
#undef KEEP_INT
}

void iBonesModRotateLegsAndArms(uint8_t *input_actor)
{
    typedef struct SkeletonFlags {
        unsigned char rotate_arms : 1;
        unsigned char type_five : 1;
        unsigned char type_two : 1;
        unsigned char type_one : 1;
        unsigned char type_three : 1;
        unsigned char type_zero : 1;
        unsigned char type_four : 1;
        unsigned char movement_one : 1;
        unsigned char moving_left : 1;
        unsigned char moving_right : 1;
        unsigned char moving_forward : 1;
        unsigned char no_legs : 1;
        unsigned char no_arms : 1;
        unsigned char left_override : 1;
        unsigned char right_override : 1;
        unsigned char forward_override : 1;
        unsigned char arms_max : 1;
        unsigned char limbs_override : 1;
        unsigned char limbs_forward : 1;
        unsigned char special_arms : 1;
        unsigned char arms_direction : 1;
        unsigned char movement_two : 1;
        unsigned char movement_side : 1;
    } SkeletonFlags;
    extern int32_t iBonesModGetSkeletonType(uint8_t *);
    extern void iBonesModRotateLeg(uint8_t *, int32_t, const int32_t *, int32_t,
                                  int32_t, int32_t, int32_t, const uint8_t *);
    extern void iBonesModRotateArm(uint8_t *, int32_t, const int32_t *, int32_t,
                                  int32_t, const uint8_t *);
    extern int32_t mBonesModLegRotateAmount[6][7];
    extern int32_t mBonesModLegTwistAmount[6];
    extern int16_t mBonesModArmRotateAmount[6];
    extern uint8_t *bonesActorOne;
    extern uint8_t *bonesActorTwo;
    extern uint8_t *bonesObjectInfo;
    extern uint32_t bonesWeaponTable[][9];
    register uint8_t *actor __asm__("$20") = input_actor;
    register uint8_t *skeleton __asm__("$23");
    register int32_t type __asm__("$21");
    register int32_t *axis_arg __asm__("$22");
    register int32_t left __asm__("$19");
    register int32_t right __asm__("$17");
    register int32_t tilt __asm__("$18");
    register SkeletonFlags *flags_arg __asm__("$16");
    register uint32_t bit_one __asm__("$7");
    register uint8_t first_flags __asm__("$8");
    register uint8_t second_flags __asm__("$6");
    register unsigned initial_left __asm__("$6");
    register unsigned previous_byte __asm__("$2");
    int32_t axis[4];
    SkeletonFlags flags;
    int16_t *basis;
    unsigned state, index;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define MOVEMENT (*(uint8_t *volatile *)(actor + 16))
#define BIT_SET(p, n, one, base_reg, bit_reg, mask_reg, word_reg, first) __extension__ ({ \
    register uintptr_t base __asm__(base_reg) = (uintptr_t)(p);              \
    register int32_t bit __asm__(bit_reg);                                    \
    register int32_t quotient __asm__("$2");                                 \
    register unsigned misalignment __asm__("$2");                           \
    register uint32_t mask __asm__(mask_reg);                                 \
    register uint32_t word __asm__(word_reg);                                 \
    KEEP(base);                                                             \
    misalignment = base & 3;                                                \
    KEEP(misalignment);                                                     \
    bit = (n);                                                              \
    if (misalignment) {                                                     \
        register unsigned offset __asm__("$2") = misalignment << 3;         \
        __asm__("addiu %0,%1,%2" : "=r"(bit) : "r"(offset), "i"(n));        \
        base &= ~(uintptr_t)3;                                               \
    }                                                                       \
    if ((n) == 19)                                                           \
        __asm__("move %0,$0" : "=r"(initial_left) : "r"(bit), "r"(base));     \
    quotient = bit >> 5;                                                     \
    if (__builtin_constant_p(one)) {                                        \
        __asm__("andi %0,%0,31\n\taddiu %1,$0,1" : "=r"(bit), "=r"(mask)    \
                : "0"(bit), "r"(quotient));                                 \
    } else                                                                  \
        bit &= 31;                                                          \
    __asm__("" : "=r"(quotient), "=r"(bit) : "0"(quotient), "1"(bit));         \
    quotient <<= 2;                                                         \
    quotient += base;                                                       \
    KEEP(quotient);                                                         \
    if (first) {                                                             \
        mask = (__builtin_constant_p(one) ? mask : (one)) << bit;             \
        KEEP(mask);                                                         \
        __asm__("lw %0,%2\n\tlbu %1,%3" : "=r"(word), "=r"(previous_byte)  \
                : "m"(*(const uint32_t *)(uintptr_t)quotient),              \
                  "m"(((uint8_t *)&flags)[1]));                             \
    } else {                                                                \
        word = *(const uint32_t *)(uintptr_t)quotient;                       \
        KEEP(word);                                                         \
        mask = (__builtin_constant_p(one) ? mask : (one)) << bit;             \
    }                                                                       \
    if (first) {                                                            \
        word &= mask;                                                       \
        KEEP(word);                                                         \
        mask = -1;                                                          \
    }                                                                       \
    (word & mask) != 0;                                                      \
})
    KEEP(actor);
    {
        register uint8_t *type_arg __asm__("$4") = input_actor;
        KEEP(type_arg);
        skeleton = *(uint8_t **)(actor + 8);
        KEEP(skeleton);
        type = iBonesModGetSkeletonType(type_arg);
    }
    KEEP(type);
    flags.rotate_arms = type != 4;
    flags.type_five = type == 5;
    flags.type_two = type == 2;
    flags.type_one = type == 1;
    flags.type_three = type == 3;
    flags.type_zero = type == 0;
    flags.type_four = type == 4;
    {
        register unsigned mode __asm__("$3");
        register uint8_t previous __asm__("$2") = ((uint8_t *)&flags)[0];
        __asm__ volatile ("lw %0,%3\n\tli %1,1\n\tlbu %0,12(%0)\n\tandi %2,%2,127"
                          : "=&r"(mode), "=&r"(bit_one), "=r"(previous)
                          : "m"(MOVEMENT), "2"(previous));
        mode ^= 1;
        KEEP(mode);
        mode = mode == 0;
        KEEP(mode);
        mode <<= 7;
        __asm__("" : "=r"(mode), "=r"(previous) : "0"(mode), "1"(previous));
        first_flags = previous | mode;
        KEEP(first_flags);
        ((uint8_t *)&flags)[0] = first_flags;
    }
    {
        register unsigned first_enabled __asm__("$3");
        register uint8_t old __asm__("$5");
        register unsigned filtered __asm__("$3");
        register unsigned combined __asm__("$3");
        register unsigned enabled __asm__("$2");
        register uint8_t *current __asm__("$2");
        first_enabled = BIT_SET(MOVEMENT, 1, bit_one, "$3", "$4", "$4", "$3", 1);
        KEEP(first_enabled);
        __asm__("andi %0,%0,0xfe\n\tor %1,%0,%2"
                : "=r"(previous_byte), "=r"(old) : "r"(first_enabled), "0"(previous_byte));
        ((uint8_t *)&flags)[1] = old;
        enabled = BIT_SET(MOVEMENT, 2, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(enabled);
        enabled <<= 1;
        __asm__("andi %1,%0,0xfd\n\tor %0,%1,%2"
                : "=r"(old), "=&r"(filtered) : "r"(enabled), "0"(old));
        ((uint8_t *)&flags)[1] = old;
        enabled = BIT_SET(MOVEMENT, 3, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(enabled);
        enabled <<= 2;
        __asm__("andi %0,%1,0xfb\n\tor %0,%0,%2"
                : "=&r"(combined) : "r"(old), "r"(enabled));
        ((uint8_t *)&flags)[1] = combined;
        current = MOVEMENT;
        __asm__("" : "=r"(current) : "0"(current), "m"(((uint8_t *)&flags)[1]));
        __asm__("lbu %0,%2\n\tandi %1,%1,0xf7"
                : "=r"(enabled), "=r"(combined) : "m"(current[12]), "1"(combined));
        enabled = enabled == 6;
        KEEP(enabled);
        old = combined | (enabled << 3);
        KEEP(old);
        ((uint8_t *)&flags)[1] = old;
    }
    {
        register uint8_t old __asm__("$5") = ((uint8_t *)&flags)[1];
        register unsigned filtered __asm__("$3");
        register unsigned updated __asm__("$2");
        register unsigned lean __asm__("$5");
        updated = BIT_SET(MOVEMENT, 19, bit_one, "$4", "$3", "$3", "$2", 0);
        KEEP(updated);
        updated <<= 4;
        __asm__("andi %1,%2,0xef\n\tor %0,%1,%0"
                : "=r"(updated), "=&r"(filtered) : "r"(old), "0"(updated));
        __asm__("andi %0,%1,128" : "=r"(lean)
                : "r"(first_flags), "r"(updated));
        ((uint8_t *)&flags)[1] = updated;
        if (lean)
            initial_left = updated & 1;
        {
            register unsigned shifted __asm__("$3") = initial_left << 5;
            register unsigned byte __asm__("$4");
            register unsigned test __asm__("$2");
            register unsigned result __asm__("$3");
            __asm__("andi %0,%0,0xdf\n\tor %1,%0,%2"
                    : "=r"(updated), "=r"(byte) : "r"(shifted), "0"(updated));
            ((uint8_t *)&flags)[1] = byte;
            test = 0;
            if (lean) {
                test = byte & 2;
                KEEP(test);
                test = test != 0;
                KEEP(test);
            }
            __asm__("sll %0,%1,6\n\tandi %1,%2,0xbf\n\tor %0,%1,%0"
                    : "=&r"(result), "=r"(test) : "r"(byte), "1"(test));
            ((uint8_t *)&flags)[1] = result;
        }
        flags.forward_override = lean && flags.moving_forward;
    }
    {
        register uint8_t *current __asm__("$3") = MOVEMENT;
        register unsigned action __asm__("$2");
        KEEP(current);
        action = current[12];
        KEEP(action);
        flags.arms_max = (unsigned)(action - 7) < 2 ||
            BIT_SET(current, 13, bit_one, "$4", "$3", "$3", "$2", 0);
    }
    {
        register uint8_t *current __asm__("$4") = MOVEMENT;
        register unsigned action __asm__("$3");
        register unsigned override __asm__("$6");
        register unsigned prior __asm__("$2");
        register unsigned bits __asm__("$3");
        register unsigned byte __asm__("$4");
        register unsigned forward __asm__("$5");
        register unsigned trigger __asm__("$2");
        KEEP(current);
        action = current[12];
        KEEP(action);
        if (action == 9)
            goto enable_limbs;
        override = 0;
        KEEP(override);
        {
            register uint8_t *aligned __asm__("$5");
            unsigned enabled;
            __asm__("move %0,%1" : "=r"(aligned) : "r"(current));
            enabled = BIT_SET(aligned, 10, 1, "$5", "$4", "$3", "$2", 0);
            forward = 0;
            if (enabled) {
enable_limbs:
                override = 1;
                KEEP(override);
                forward = 0;
                KEEP(forward);
            }
        }
        __asm__("lbu %0,%2\n\tsll %1,%3,1"
                : "=r"(prior), "=r"(bits) : "m"(((uint8_t *)&flags)[2]), "r"(override), "r"(forward));
        __asm__("andi %0,%0,0xfd\n\tor %1,%0,%2"
                : "=r"(prior), "=r"(byte) : "r"(bits), "0"(prior));
        trigger = byte & 2;
        ((uint8_t *)&flags)[2] = byte;
        if (trigger) {
            register unsigned mask __asm__("$2") = ((uint8_t *)&flags)[1] & 4;
            KEEP(mask);
            forward = mask != 0;
        }
        __asm__("sll %0,%3,2\n\tandi %1,%2,0xfb\n\tor %1,%1,%0"
                : "=&r"(bits), "=r"(prior) : "r"(byte), "r"(forward));
        ((uint8_t *)&flags)[2] = prior;
    }
    {
        register uint8_t *current __asm__("$4") = MOVEMENT;
        register unsigned action __asm__("$3");
        KEEP(current);
        action = current[12];
        KEEP(action);
        flags.special_arms = action == 4 || BIT_SET(current, 12, 1, "$5", "$4", "$3", "$2", 0);
    }
    flags.arms_direction = flags.special_arms && BIT_SET(MOVEMENT, 32, 1, "$5", "$4", "$3", "$2", 0);
    flags.movement_two = MOVEMENT[12] == 2;
    flags.movement_side = flags.movement_two && (flags.moving_right || flags.moving_forward);
    if (!flags.rotate_arms && !(flags.type_four && flags.forward_override))
        return;

    {
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$3");
        basis = *(int16_t **)(skeleton + 12);
        KEEP(basis);
        second_flags = ((uint8_t *)&flags)[1];
        KEEP(second_flags);
        axis[0] = basis[2];
        __asm__("lh %0,%2\n\tla %1,%3" : "=r"(y), "=r"(axis_arg)
                : "m"(basis[5]), "m"(axis[0]));
        __asm__ volatile ("sw %1,%0" : "=m"(axis[1]) : "r"(y));
        z = basis[8];
        KEEP(z);
        KEEP(axis_arg);
        axis[1] = -y;
        axis[2] = z;
    }
    if (!(second_flags & 8)) {
        state = iBonesModGetSkeletonState((second_flags >> 5) & 1, (second_flags >> 6) & 1,
                                        second_flags >> 7, flags.limbs_forward,
                                        flags.movement_two, flags.arms_max);
        {
            register const int32_t (*amounts)[7] __asm__("$4");
            register int32_t *row __asm__("$3");
            register int32_t scaled __asm__("$3");
            register int32_t reciprocal __asm__("$5") = (int32_t)0xb60b0000u;
            register uint32_t typeOffset __asm__("$2");
            register int32_t twist __asm__("$4");
            register int32_t high __asm__("$8");
            register int32_t temp __asm__("$2");
            register int32_t correction __asm__("$3");
            register int32_t twistHigh __asm__("$5");
            register int32_t twistValue __asm__("$3");
            register int32_t isMoving __asm__("$2");
            KEEP(reciprocal);
            amounts = mBonesModLegRotateAmount;
            __asm__("" : "=r"(amounts) : "0"(amounts), "r"(reciprocal));
            {
                register uint32_t rowOffset __asm__("$3") = type * sizeof(*amounts);
                __asm__("addu %0,%1,%2" : "=r"(row) : "r"(rowOffset), "r"(amounts));
            }
            __asm__("lw %0,%2\n\tori %1,%1,0x60b7"
                    : "=r"(scaled), "=r"(reciprocal) : "m"(row[state]), "1"(reciprocal));
            scaled = (uint32_t)scaled << 12;
            __asm__ volatile ("mult %0,%1" : : "r"(scaled), "r"(reciprocal) : "hi", "lo");
            typeOffset = (uint32_t)type << 2;
            __asm__("lw %0,%1" : "=r"(twist)
                    : "m"(*(int32_t *)((uint8_t *)mBonesModLegTwistAmount + typeOffset)));
            __asm__ volatile ("mfhi %0" : "=r"(high) : "r"(twist));
            twist = (uint32_t)twist << 12;
            __asm__ volatile ("nop\n\tmult %0,%1" : : "r"(twist), "r"(reciprocal), "r"(high) : "hi", "lo");
            temp = high + scaled;
            temp >>= 8;
            KEEP(temp);
            correction = scaled >> 31;
            right = temp - correction;
            __asm__("lbu %0,%2\n\tmove %1,%3" : "=r"(isMoving), "=r"(left)
                    : "m"(((uint8_t *)&flags)[2]), "r"(right));
            isMoving &= 32;
            KEEP(isMoving);
            __asm__ volatile ("mfhi %0" : "=r"(twistHigh) : "r"(isMoving));
            twistValue = (twistHigh + twist) >> 8;
            KEEP(twistValue);
            twist >>= 31;
            KEEP(twist);
            tilt = twistValue - twist;
            if (!isMoving) {
                right += 11650;
                left -= 23300;
            }
        }
        {
            register uint8_t *arg0 __asm__("$4") = skeleton;
            register int32_t arg1 __asm__("$5") = 1;
            register int32_t *arg2 __asm__("$6") = axis_arg;
            register int32_t arg3 __asm__("$7") = tilt;
            __asm__("" : "=r"(arg0), "=r"(arg1), "=r"(arg2), "=r"(arg3)
                    : "0"(arg0), "1"(arg1), "2"(arg2), "3"(arg3));
            flags_arg = &flags;
            __asm__("" : "=r"(flags_arg)
                    : "0"(flags_arg), "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3));
            iBonesModRotateLeg(arg0, arg1, arg2, arg3, left, tilt, right, (const uint8_t *)flags_arg);
        }
        iBonesModRotateLeg(skeleton, 0, axis_arg, tilt, left, tilt, right, (const uint8_t *)flags_arg);
    }
    if (!flags.rotate_arms || flags.no_arms)
        return;
    if (actor == bonesActorOne || actor == bonesActorTwo)
        index = *(uint32_t *)(*(uint8_t **)(actor + 32) + 204);
    else
        index = *(uint16_t *)(bonesObjectInfo + *(int16_t *)(actor + 2) * 76 + 36) & 63;
    if (((bonesWeaponTable[index][0] >> 27) & 7) == 2)
        return;
    if (!flags.left_override && !flags.right_override && !flags.forward_override)
        return;
    if (flags.forward_override)
        goto forward_arm;
    if (flags.arms_max) {
        right = 0x88888;
        goto rotate_arms;
    }
    if (flags.left_override) {
        register int32_t reciprocal __asm__("$3") = (int32_t)0xb60b0000u;
        register uint32_t typeOffset __asm__("$2") = type * sizeof(*mBonesModArmRotateAmount);
        register int32_t swing __asm__("$2");
        register int32_t high __asm__("$9");
        register int32_t quotient __asm__("$3");
        KEEP(typeOffset);
        __asm__("lh %0,%2\n\tori %1,%1,0x60b7"
                : "=r"(swing), "=r"(reciprocal)
                : "m"(*(int16_t *)((uint8_t *)mBonesModArmRotateAmount + typeOffset)), "1"(reciprocal));
        swing = (uint32_t)swing << 12;
        __asm__ volatile ("mult %1,%2\n\tmfhi %0" : "=r"(high)
                : "r"(swing), "r"(reciprocal) : "hi", "lo");
        quotient = (high + swing) >> 8;
        KEEP(quotient);
        swing >>= 31;
        KEEP(swing);
        right = quotient - swing;
        goto rotate_arms;
    }
    right = 0x44444;
    goto rotate_arms;
forward_arm:
    right = 0x88888;
rotate_arms:
    {
        register uint8_t *arg0 __asm__("$4") = skeleton;
        register int32_t arg1 __asm__("$5") = 1;
        register int32_t *arg2 __asm__("$6") = axis;
        register int32_t arg3 __asm__("$7") = right;
        __asm__("" : "=r"(arg0), "=r"(arg1), "=r"(arg2), "=r"(arg3)
                : "0"(arg0), "1"(arg1), "2"(arg2), "3"(arg3));
        flags_arg = &flags;
        __asm__("" : "=r"(flags_arg)
                : "0"(flags_arg), "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3));
        iBonesModRotateArm(arg0, arg1, arg2, arg3, right, (const uint8_t *)flags_arg);
    }
    iBonesModRotateArm(skeleton, 0, axis, right, right, (const uint8_t *)flags_arg);
#undef BIT_SET
#undef MOVEMENT
#undef KEEP
}
