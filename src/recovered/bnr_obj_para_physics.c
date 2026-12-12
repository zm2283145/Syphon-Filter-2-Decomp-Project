#include "sf/recovered.h"

/* AUTHORED name: OBJ_PARA.BNR +0x08C0. The update at +0x0450 calls
 * this routine to accumulate linear and angular motion for the chute. */
void OBJ_PARA_08C0(uint8_t *chute, uint8_t *rider)
{
    typedef struct { int32_t x, y, z, pad; } V;
    typedef struct { int16_t m[9], pad; int32_t t[3]; } M;
    typedef struct { int16_t x, y, z, pad; } S;
    typedef struct { int32_t a, x, y, z; } Q;
    struct {
        V input, right, up, forward, velocity, force, angle, spin, correction;
        union { M basis; struct { V scaled, desired; } vectors; } motion;
        int32_t speed, factor, lengths[3], pad;
        V actualUp, targetUp, axis;
        M orientation;
        V rotation, yaw, turn, flat;
        int32_t requested, current;
        union { M matrix; struct { Q rotation, axis; } pair; V torque; int32_t cosine; } u;
        union { V normal; struct { S angle, temp; } angles; } v;
        int32_t dot;
    } w;
    extern const V OBJ_PARA_D_2A88, OBJ_PARA_D_2A98;
    extern void OBJ_PARA_1980(uint8_t *, uint8_t *, int32_t *);
    extern void EGSMathFIX_VectorScaleToLength(V *, int32_t, V *);
    extern void EGSMathFIX_VectorClipToLength(V *, int32_t, V *);
    extern int16_t gSysInfo;
    extern uint8_t gMissionFailed;
    extern void CASRequestAction(int32_t, int32_t);
    extern void EGSQuatFromAngleAxis(Q *, Q *);
    extern void EGSQuatToMatrixRot(Q *, M *);
    extern void EGSGeometry_VectorRotateYXZ(V *, V *, V *);
    extern void OuterProduct12(V *, V *, V *);
    extern void RotMatrixYXZ(S *, M *);
    uint8_t guided = 0;
    M *frame;

#define DESIRED w.motion.vectors.desired
#define SCALED w.motion.vectors.scaled
#define PHYS (*(uint8_t **)(chute + 12))
#define VEC(offset) (*(V *)(PHYS + (offset)))
#define FRAME (*(M **)(*(uint8_t **)(chute + 8) + 12))
#define CONTROL (*(uint8_t **)(*(uint8_t **)(rider + 32) + 220))
#define READ_MATRIX(dst, src) { \
    (dst).m[0] = (src)->m[0]; (dst).m[1] = -(src)->m[1]; (dst).m[2] = (src)->m[2]; \
    (dst).m[3] = -(src)->m[3]; (dst).m[4] = (src)->m[4]; (dst).m[5] = -(src)->m[5]; \
    (dst).m[6] = (src)->m[6]; (dst).m[7] = -(src)->m[7]; (dst).m[8] = (src)->m[8]; \
}
#define COLUMN(dst, src, n) { \
    (dst).x = (src).m[n]; (dst).y = (src).m[(n) + 3]; (dst).z = (src).m[(n) + 6]; \
}
#define DOT(a, b) (EGSMathFIXMul((a).x, (b).x) + EGSMathFIXMul((a).y, (b).y) + EGSMathFIXMul((a).z, (b).z))
#define SUM(d, a, b) { (d).x = (a).x + (b).x; (d).y = (a).y + (b).y; (d).z = (a).z + (b).z; }
#define SCALE(d, a, f) { \
    (d).x = EGSMathFIXMul((a).x, (f)); \
    (d).y = EGSMathFIXMul((a).y, (f)); \
    (d).z = EGSMathFIXMul((a).z, (f)); \
}
#define ACCEL(a) { SCALE(SCALED, a, w.factor); SUM(w.force, w.force, SCALED); }
#define NORMALIZE(a) GTEMath_VectorNormal((uint32_t *)&(a), (uint32_t *)&(a))
#define WRAP(n) { w.angle.n = (VEC(192).n + SCALED.n) & 4095; if (w.angle.n > 2048) w.angle.n -= 4096; }
/* The retail clamp writes back even for in-range values. */
#define CLAMP(a, b, r) { \
    register int high __asm__(r) = (b); \
    if ((a) > high) (a) = high; \
    else if ((a) < -(b)) (a) = -(b); \
    else (a) = (a); \
}

    if (rider) guided = rider[38] == 2;
    w.input = OBJ_PARA_D_2A88;
    w.force = OBJ_PARA_D_2A88;
    if (guided) OBJ_PARA_1980(rider, chute, &w.input.x);

    /* Extract the three axes before reusing the matrix space for vectors. */
    {
        M *first = FRAME;
        READ_MATRIX(w.motion.basis, first);
        COLUMN(w.right, w.motion.basis, 0);
        COLUMN(w.up, w.motion.basis, 1);
        COLUMN(w.forward, w.motion.basis, 2);
    }
    SUM(w.velocity, VEC(96), VEC(112));
    {
        int speed = DOT(w.velocity, w.forward);
        int temp = VEC(208).x;
        w.speed = speed;
        SCALED.x = temp / 4096;
    }
    SCALED.y = VEC(208).y / 4096;
    SCALED.z = VEC(208).z / 4096;
    WRAP(x);
    WRAP(y);
    WRAP(z);
    SUM(w.spin, VEC(224), VEC(240));

    if (rider) {
        /* Resolve drag along each axis and lift along the local up vector. */
        w.factor = DOT(w.velocity, w.right);
        w.factor = -w.factor/16;
        ACCEL(w.right);
        w.factor = DOT(w.velocity, w.up);
        w.factor = -w.factor/4;
        ACCEL(w.up);
        w.factor = -w.speed/1024;
        ACCEL(w.forward);
        w.factor = abs(w.speed)/32;
        ACCEL(w.up);
        if (guided) {
            DESIRED.x = w.input.x * 131;
            DESIRED.y = w.input.y * 131;
            DESIRED.z = w.input.z * 131;
            w.lengths[0] = abs(DESIRED.x);
            w.lengths[1] = abs(DESIRED.y);
            w.lengths[2] = abs(DESIRED.z);
            if (w.lengths[0] < w.lengths[1]) iCollisionSwap(&w.lengths[0], &w.lengths[1], 4);
            if (w.lengths[0] < w.lengths[2]) iCollisionSwap(&w.lengths[0], &w.lengths[2], 4);
            if (w.lengths[0] + ((w.lengths[1] + w.lengths[2]) >> 2) < 131072)
                EGSMathFIX_VectorScaleToLength(&w.input, 131072, &DESIRED);
            w.correction.x = DESIRED.x - w.velocity.x;
            w.correction.y = DESIRED.y - w.velocity.y;
            w.correction.z = DESIRED.z - w.velocity.z;
            EGSMathFIX_VectorClipToLength(&w.correction, 0x4cc0, &w.correction);
            SUM(w.force, w.force, w.correction);
        }
    } else {
        SCALE(w.force, w.velocity, -512);
    }
    SUM(VEC(112), VEC(112), w.force);

    /* Turn the chute toward the rider input or the guidance vector. */
    if (rider) {
        frame = FRAME;
        w.targetUp = OBJ_PARA_D_2A98;
        w.yaw = OBJ_PARA_D_2A88;
        if (guided) {
            w.turn = OBJ_PARA_D_2A88;
            w.flat = w.forward;
            if (w.flat.y) {
                w.flat.y = 0;
                NORMALIZE(w.flat);
            }
            w.requested = DOT(w.input, w.flat);
            w.current = DOT(w.velocity, w.flat);
            EGSFrameTransformVector((uint32_t *)&w.input, 0, (SfFrame *)frame, (uint32_t *)&DESIRED);
            {
                int r = ratan2(DESIRED.x, DESIRED.z);
                __asm__ ("" : "=r"(r) : "0"(r));
                w.turn.y = r;
            }
            CLAMP(w.turn.y, 1024, "$4");
            memset(&w.v.angles.temp, 0, 8);
            w.v.angles.temp.x = w.turn.x;
            w.v.angles.temp.y = w.turn.y;
            w.v.angles.temp.z = w.turn.z;
            w.v.angles.angle = w.v.angles.temp;
            RotMatrixYXZ(&w.v.angles.angle, &w.u.matrix);
            COLUMN(DESIRED, w.u.matrix, 2);
            if (w.current * 10 > w.requested * 4096 || w.input.y > -704) {
                DESIRED.z = -4096;
                NORMALIZE(DESIRED);
            }
        } else DESIRED = **(V **)(CONTROL + 592);
        READ_MATRIX(w.u.matrix, frame);
        COLUMN(w.actualUp, w.u.matrix, 1);
        if (!guided) {
            if (!gSysInfo && gMissionFailed) CONTROL[20] = 1;
            if ((!DESIRED.x && !DESIRED.y && !DESIRED.z) || w.speed < 0) DESIRED.z = 4096;
            else if (w.speed < 65536) {
                register int z __asm__("$3") = DESIRED.z;
                int mask = z > 0;
                __asm__ ("" : "=r"(mask) : "0"(mask));
                DESIRED.z = z & -mask;
            }
        }
        if (DESIRED.x > 1060) CASRequestAction(*(int16_t *)(rider + 2), 10);
        else if (DESIRED.x < -1060) CASRequestAction(*(int16_t *)(rider + 2), 9);
        else {
            CASRequestAction(*(int16_t *)(rider + 2), 134);
            CASRequestAction(*(int16_t *)(rider + 2), 6);
        }
        w.axis.x = DESIRED.z * 284;
        w.axis.y = 0;
        w.axis.z = -DESIRED.x * 284;
        {
            register Q *rotation __asm__("$17") = &w.u.pair.rotation;
            register Q *axis __asm__("$16") = &w.u.pair.axis;
            axis->a = (int32_t)EGSMath_VectorGetModulusAndNormalize((SfOffset4 *)&w.axis, (uint32_t *)&w.v.normal) / 4096;
            axis->x = w.v.normal.x;
            axis->y = w.v.normal.y;
            axis->z = w.v.normal.z;
            EGSQuatFromAngleAxis(axis, rotation);
            EGSQuatToMatrixRot(rotation, &w.orientation);
            /* GCC 2.7 must recompute the stack address at the next call. */
            __asm__ volatile ("" : : : "$fp");
        }
        ApplyMatrixLV((uint8_t *)&w.orientation, (uint32_t *)&w.targetUp, (uint32_t *)&w.targetUp);
        w.rotation = VEC(128);
        w.yaw.y = w.rotation.y;
        EGSGeometry_VectorRotateYXZ(&w.targetUp, &w.yaw, &w.targetUp);
        {
            int d = DOT(w.actualUp, w.targetUp);
            __asm__ ("" : "=r"(d) : "0"(d));
            w.dot = d;
        }
        w.u.cosine = w.dot;
        CLAMP(w.u.cosine, 4096, "$3");
        {
            int square = w.u.cosine * w.u.cosine / 4096;
            int clipped = 4096;
            int magnitude;
            if (square < 4096) clipped = square;
            magnitude = ratan2(SquareRoot12(4096 - clipped), w.u.cosine);
            OuterProduct12(&w.actualUp, &w.targetUp, &w.axis);
            NORMALIZE(w.axis);
            magnitude *= 102;
            SCALE(w.axis, w.axis, magnitude);
        }
        SUM(VEC(240), VEC(240), w.axis);
        w.u.torque = OBJ_PARA_D_2A88;
        w.u.torque.y = -w.rotation.z * 409;
        SUM(VEC(240), VEC(240), w.u.torque);
    }

    /* Apply angular damping even when the chute is empty. */
    w.rotation = VEC(160);
    SCALE(w.u.torque, w.rotation, -2048);
    SUM(VEC(240), VEC(240), w.u.torque);
    PHYS[257] = 7;

#undef DESIRED
#undef SCALED
#undef PHYS
#undef VEC
#undef FRAME
#undef CONTROL
#undef READ_MATRIX
#undef COLUMN
#undef DOT
#undef SUM
#undef SCALE
#undef ACCEL
#undef NORMALIZE
#undef WRAP
#undef CLAMP
}
