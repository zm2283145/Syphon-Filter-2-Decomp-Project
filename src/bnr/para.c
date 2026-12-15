#include "sf/recovered.h"

/* AUTHORED name: OBJ_PARA.BNR +0x0000 (no SYPHON.MAP symbol). PARA message dispatcher: kill (9), init (0xF), spawn/update and player-contact messages for objects not of type 0x6C. */
void OBJ_PARA_0000(uint8_t *msg)
{
    extern uint8_t D_80120900[];
    extern void sf_func_80012CD4(uint8_t *list, int32_t id);
    extern void sf_func_80012D70(uint8_t *list, int32_t id);
    extern void sf_func_80042CF4(int16_t id, int32_t sound);
    extern void sf_func_8015BB50(int16_t id, int32_t value);
    extern void OBJ_PARA_01D4(uint8_t *gobj);
    extern void OBJ_PARA_025C(uint8_t *gobj);
    extern void OBJ_PARA_02D4(uint8_t *gobj);
    extern void OBJ_PARA_0450(uint8_t *gobj);
    extern void OBJ_PARA_21A0(uint8_t *msg);
    int32_t value = *(int32_t *)(msg + 8);
    uint8_t *gobj = (uint8_t *)gGobjArray[value];
    int32_t type;
    uint8_t *q;

    if (gameObjectsInfo[value * 76 + 0x2A] != 0x6C) {
    type = *(uint16_t *)msg;
    if (type == 9) {
        SF_SCRATCHPAD_ASM_CALL1(OBJ_PARA_0450, gobj);
        SysPostMessage(9, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), 0, 0, 0, 0);
    } else if (type == 0xF) {
        OBJ_PARA_02D4(gobj);
    } else if (type == 5) {
        gobj[0x27] = (gobj[0x27] | 1) & ~2;
        sf_func_80012CD4(D_80120900, *(int32_t *)(gobj + 8));
        OBJ_PARA_025C(gobj);
    } else if (type == 4) {
        gobj[0x27] = (gobj[0x27] | 2) & ~1;
        sf_func_80012D70(D_80120900, *(int32_t *)(gobj + 8));
    } else if (type == 0x10) {
        q = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x188);
        if (q)
            sf_func_80042CF4(*(int16_t *)(q + 2), 0x73);
    } else if (type == 2) {
        gobj[0x26] = 0;
        sf_func_8015BB50(*(int16_t *)(gobj + 2), 0);
        gobj[0x25] = 0xFF;
        gobj[0x27] |= 2;
        OBJ_PARA_01D4(gobj);
    }
    } else
        OBJ_PARA_21A0(msg);
}

/* OBJ_PARA.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_para_* section symbols. */

/* AUTHORED name: OBJ_PARA.BNR +0x01BC (no SYPHON.MAP symbol). Clears two MAIN globals; bal caller +0x2358. */
void OBJ_PARA_01BC(void)
{
    extern SfAddress D_8011F67C;
    extern SfAddress D_8011F644;
    D_8011F67C = 0;
    D_8011F644 = 0;
}

/* AUTHORED name: OBJ_PARA.BNR +0x01D4 (no SYPHON.MAP symbol). Chute init: state reset (via +0x2A8), movement/physics init, list add; bal caller +0x190. */
void OBJ_PARA_01D4(uint8_t *chute)
{
    extern SfAddress D_8011F644;
    extern void OBJ_PARA_02A8(uint8_t *chute, int32_t state);
    extern void MovementGobjInit(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void PhysicsGobjBasicInit(uint8_t *gobj, int32_t a, int32_t b);
    chute[1] &= 0x7F;
    OBJ_PARA_02A8(chute, 0);
    *(int32_t *)(chute + 4) = *(int32_t *)(*(uint8_t **)(chute + 8) + 16);
    *(int32_t *)(chute + 12) = 0;
    MovementGobjInit(chute, 0, 0, 0, 0);
    PhysicsGobjBasicInit(chute, 0x1000, 1);
    (*(uint8_t **)(chute + 12))[0x102] = 0;
    EGSListAdd(&D_8011F644, (uint32_t)(uintptr_t)chute);
}

/* AUTHORED name: OBJ_PARA.BNR +0x025C (no SYPHON.MAP symbol). Hides the chute anim and resets its state (via +0x2A8); bal caller +0xF4. */
void OBJ_PARA_025C(uint8_t *chute)
{
    extern void EGSAnimHideDetailDef(uint8_t *anim);
    extern void OBJ_PARA_02A8(uint8_t *chute, int32_t state);
    *(int32_t *)(*(uint8_t **)(chute + 8) + 16) = *(int32_t *)(chute + 4);
    EGSAnimHideDetailDef(*(uint8_t **)(chute + 8));
    OBJ_PARA_02A8(chute, 0);
}

/* AUTHORED name: OBJ_PARA.BNR +0x02A8 (no SYPHON.MAP symbol). Sets the chute state (low 7 bits) and its frame from mChuteStateFrames; bal callers +0x1F0, +0x28C, +0x37C. */
void OBJ_PARA_02A8(uint8_t *chute, int32_t state)
{
    extern int32_t mChuteStateFrames[];
    chute[1] = (chute[1] & 0x80) | (state & 0x7F);
    chute[0] = mChuteStateFrames[state];
}

/* AUTHORED name: OBJ_PARA.BNR +0x02D4 (no SYPHON.MAP symbol). Parachute stage step: countdown, stage change via +0x2A8 with the plane's anim frame, message 15, or release via +0x1F8C; bal caller +0xBC. */
void OBJ_PARA_02D4(uint8_t *chute)
{
    extern int32_t D_8011F6EC;
    extern uint8_t *gameObjectsModelInfo;
    extern void EGSAnimShowDetailDef(uint8_t *anim);
    extern void OBJ_PARA_02A8(uint8_t *chute, int32_t state);
    extern void OBJ_PARA_1F8C(uint8_t *chute);
    int32_t stage;
    uint8_t *plane;
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + D_8011F6EC * 76) * 20 + 4) != 0) {
        if (chute[0] == 0) {
            stage = (chute[1] & 0x7F) + 1;
            plane = (uint8_t *)(uintptr_t)gGobjArray[D_8011F6EC];
            OBJ_PARA_02A8(chute, stage);
            if (stage == 1) {
                *(int32_t *)(*(uint8_t **)(chute + 8) + 0x10) = *(int32_t *)(*(uint8_t **)(plane + 8) + 0x10);
            } else if (stage == 2) {
                *(int32_t *)(*(uint8_t **)(chute + 8) + 0x10) = *(int32_t *)(*(uint8_t **)(plane + 8) + 0x10);
                if ((*(uint8_t **)(chute + 8))[0xA] & 8)
                    EGSAnimShowDetailDef(*(uint8_t **)(chute + 8));
            }
            if (stage < 3)
                SysPostMessage(15, 4, *(int16_t *)(chute + 2), *(int16_t *)(chute + 2), 0, 0, 0, 0);
            else
                OBJ_PARA_1F8C(chute);
        } else {
            chute[0]--;
            SysPostMessage(15, 4, *(int16_t *)(chute + 2), *(int16_t *)(chute + 2), 0, 0, 0, 0);
        }
    } else {
        OBJ_PARA_1F8C(chute);
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x0450 (no SYPHON.MAP symbol). Parachute update: rider action via +0x5B8, drift by the module vector static +0x2A78 ($s7 base) when riderless, then +0x8C0; arms itself when a player boards; bal caller +0x78. */
void OBJ_PARA_0450(uint8_t *chute)
{
    extern const SfOffset4 OBJ_PARA_D_2A78;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern void CASRequestAction(int32_t id, int32_t action);
    extern void MovementAddGobj(uint8_t *gobj);
    extern uint8_t OBJ_PARA_05B8(uint8_t *rider);
    extern void OBJ_PARA_08C0(uint8_t *chute, uint8_t *rider);
    int32_t flags;
    uint8_t *rider;
    SfOffset4 drift;
    flags = chute[1];
    rider = *(uint8_t **)(*(uint8_t **)(chute + 0xC) + 0x188);
    if (flags & 0x80) {
        if (OBJ_PARA_05B8(rider))
            CASRequestAction(*(int16_t *)(rider + 2), 0x73);
        if (rider == 0) {
            drift = OBJ_PARA_D_2A78;
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x70) += drift.word[0];
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x74) += drift.word[1];
            *(int32_t *)(*(uint8_t **)(chute + 0xC) + 0x78) += drift.word[2];
        }
        OBJ_PARA_08C0(chute, rider);
    } else if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(chute + 2) * 76 + 0x4A) == 0
               && rider != 0 && (rider == gPlayerInfo || rider == sf_gPlayer2Info)) {
        chute[1] = flags | 0x80;
        MovementAddGobj(chute);
    }
}

int32_t OBJ_PARA_05B8(uint8_t *actor)
{
    struct Scratch {
        SfMatrixRotation32View inverse;
        volatile int32_t facing[3];
        uint32_t unused3c;
        volatile int32_t rotated[3];
        uint32_t unused4c;
        volatile int32_t distance;
        uint32_t unused54;
        uint16_t vertex[4];
        uint32_t gteScratch[4];
    } scratch;
    extern uint8_t *ParaActor0_8012A574;
    extern uint8_t *ParaActor1_8012AAD0;
    extern void ParaSetRotation_800FEF18(SfMatrixRotation32View *);
    extern void ParaSetTranslation_800FEEC8(SfMatrixRotation32View *);
    extern void ParaProjectVertex_800FEE98(uint16_t *, volatile int32_t *, uint32_t *);
    extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(uint8_t);
    extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
    register uint8_t *subject __asm__("$17") = actor;
    register int32_t result __asm__("$22") = 0;
    uint8_t *animation;
    uint8_t *physics;
    register uint8_t *face __asm__("$18");
    register const volatile SfMatrixRotation32View *transform __asm__("$3");
    register SfMatrixRotation32View *copy __asm__("$16");

    __asm__ ("" : "=r"(subject), "=r"(result) : "0"(subject), "1"(result));
    if (subject == 0)
        return result;
    if (subject != ParaActor0_8012A574 && subject != ParaActor1_8012AAD0)
        return result;
    physics = *(uint8_t **)(subject + 0xc);
    if (*(int16_t *)(physics + 0x106) >= *(int16_t *)(physics + 0x10a) - 0xc0)
        goto visible;
    if ((*(uint32_t *)(physics + 0x154) & 0x00100000) == 0)
        goto inspect;
visible:
    result = 1;
    goto done;
inspect:
    copy = &scratch.inverse;
    __asm__ ("" : "=r"(copy) : "0"(copy));
    animation = *(uint8_t **)(subject + 8);
    transform = *(SfMatrixRotation32View **)(animation + 0xc);
    __asm__ ("" : "=r"(transform) : "0"(transform));
#define COPY_TRANSFORM(type, index, sign) do { \
    register type value __asm__("$2") = ((const volatile type *)transform)[index]; \
    __asm__ ("" : "=r"(value) : "0"(value)); \
    ((volatile type *)&scratch.inverse)[index] = sign value; \
    __asm__ ("" ::: "memory"); \
} while (0)
    COPY_TRANSFORM(uint16_t, 0, +);
    COPY_TRANSFORM(uint16_t, 1, -);
    COPY_TRANSFORM(uint16_t, 2, +);
    COPY_TRANSFORM(uint16_t, 3, -);
    COPY_TRANSFORM(uint16_t, 4, +);
    COPY_TRANSFORM(uint16_t, 5, -);
    COPY_TRANSFORM(uint16_t, 6, +);
    COPY_TRANSFORM(uint16_t, 7, -);
    COPY_TRANSFORM(uint16_t, 8, +);
    COPY_TRANSFORM(uint32_t, 5, +);
    {
        register uint32_t value __asm__("$2") = ((const volatile uint32_t *)transform)[6];
        register SfMatrixRotation32View *input __asm__("$4") = copy;
        __asm__ ("" : "=r"(value), "=r"(input) : "0"(value), "1"(input));
        value = -value;
        __asm__ ("" : "=r"(value) : "0"(value));
        ((volatile uint32_t *)&scratch.inverse)[6] = value;
        value = ((const volatile uint32_t *)transform)[7];
        ((uint32_t *)&scratch.inverse)[7] = value;
        EGSMath_MatrixInvert((SfMatrixTranslation32View *)input, (SfMatrixTranslation32View *)copy);
    }
#undef COPY_TRANSFORM
    ParaSetRotation_800FEF18(copy);
    ParaSetTranslation_800FEEC8(copy);

    scratch.facing[0] = (int16_t)scratch.inverse.rotation[2];
    scratch.facing[1] = (int16_t)scratch.inverse.rotation[5];
    ((int32_t *)scratch.facing)[2] = (int16_t)scratch.inverse.rotation[8];
    FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
    animation = *(uint8_t **)(subject + 8);
    face = *(uint8_t **)(animation + 0x28);
    if (face == 0)
        goto revert;
    do {
        register int32_t front __asm__("$5");
        register int32_t up __asm__("$4");
        register int32_t normal __asm__("$3");
        register int32_t facing __asm__("$2");
        register int32_t depth __asm__("$3");
        register int32_t dot __asm__("$2");
        register int32_t left __asm__("$20") = 0;
        register int32_t right __asm__("$19") = 0;
        register int32_t count __asm__("$21");
        register const uint16_t **vertices __asm__("$16");
        register const uint16_t **first __asm__("$3");
        register int32_t i __asm__("$17");
        normal = *(int16_t *)(face + 0x14);
        facing = scratch.facing[0];
        __asm__ ("" : "=r"(normal), "=r"(facing) : "0"(normal), "1"(facing));
        front = normal * facing;
        normal = *(int16_t *)(face + 0x16);
        __asm__ ("" : "=r"(normal), "=r"(front) : "0"(normal), "1"(front) : "memory");
        facing = scratch.facing[1];
        __asm__ ("" : "=r"(facing) : "0"(facing));
        up = normal * facing;
        normal = *(int16_t *)(face + 0x18);
        __asm__ ("" : "=r"(normal), "=r"(up) : "0"(normal), "1"(up) : "memory");
        facing = scratch.facing[2];
        __asm__ ("" : "=r"(facing) : "0"(facing));
        depth = normal * facing;
        __asm__ ("" : "=r"(left), "=r"(right), "=r"(depth)
                    : "0"(left), "1"(right), "2"(depth));
        dot = front + up + depth;
        scratch.distance = dot;
        count = *(int32_t *)(face + 0x1c);
        __asm__ ("" : "=r"(count) : "0"(count));
        first = (const uint16_t **)(face + 0x20);
        if (dot < 0) {
            dot += 0xfff;
            __asm__ ("" : "=r"(dot) : "0"(dot));
        }
        dot >>= 12;
        *(int32_t *)&scratch.distance = dot;
        if (dot < 0) {
            i = 0;
            if (count <= 0)
                goto next_face;
            __asm__ ("" : "=r"(first) : "0"(first));
            vertices = first;
            do {
                int32_t x;
                scratch.vertex[0] = (*vertices)[0];
                scratch.vertex[1] = (*vertices)[1];
                scratch.vertex[2] = (*vertices)[2];
                ParaProjectVertex_800FEE98(scratch.vertex, scratch.rotated, scratch.gteScratch);
                if (scratch.rotated[1] > 0 && scratch.rotated[2] > 0) {
                    x = scratch.rotated[0];
                    if (x <= 64)
                        left = 1;
                    if (x >= -64)
                        right = 1;
                    if ((uint8_t)left != 0 && (uint8_t)right != 0) {
                        result = 1;
                        break;
                    }
                }
                ++vertices;
            } while (++i < count);
        }
next_face:
        __asm__ ("" : : "m"(*(int32_t *)&scratch.distance));
        face = *(uint8_t **)(face + 4);
    } while (face != 0 && (uint8_t)result == 0);
revert:
    FriendlyRevertPlayerAndCameraFaceListsAfterUse();
done:
    return result;
}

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

/* AUTHORED name: OBJ_PARA.BNR +0x1980 (no SYPHON.MAP symbol). Proximity test: checks the object lies within a 0xE0-unit box around the anchor point and writes the result point. */
void OBJ_PARA_1980(uint8_t *gobj, uint8_t *o, int32_t *out)
{
    typedef struct { int32_t x, y, z, pad; } ParaVec;
    extern uint8_t OBJ_PARA_246C(uint8_t *o, int32_t a, int32_t b);
    extern uint8_t OBJ_PARA_292C(uint8_t *o, int32_t a, int32_t b);
    extern void OBJ_PARA_29F4(uint8_t *o, ParaVec *v);
    extern int32_t OBJ_PARA_2A24(uint8_t *o);
    extern uint8_t OBJ_PARA_2A38(uint8_t *o);
    ParaVec c;
    ParaVec s;
    ParaVec e;
    uint8_t *q;

    s = **(ParaVec **)(o + 0xC);
    OBJ_PARA_292C(o, 2, 5);
    OBJ_PARA_29F4(o, &c);
    c.y += 0x180;
    if (OBJ_PARA_246C(o, 2, 5) && OBJ_PARA_2A38(o)
        && (uint32_t)(s.x - c.x + 0x70) < 0xE1
        && (uint32_t)(s.y - c.y + 0x70) < 0xE1
        && (uint32_t)(s.z - c.z + 0x70) < 0xE1) {
        SysPostMessage(0x18, 4, *(int16_t *)(gobj + 2), *(int16_t *)(gobj + 2), OBJ_PARA_2A24(o), 0, 0, 0);
        OBJ_PARA_29F4(o, &e);
        q = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158);
        *(int32_t *)(q + 0x40) = (*(int32_t *)(q + 0x40) | 0x40) & ~0x80;
        *(ParaVec *)(q + 0x44) = e;
        *(ParaVec *)(q + 0x54) = e;
    }
    out[0] = c.x - s.x;
    out[1] = c.y - s.y;
    out[2] = c.z - s.z;
}

void OBJ_PARA_1B74(uint8_t *object, int32_t activate)
{
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
#define OBJECT_RECORD(id) (gameObjectsInfo + (id) * 76)
#define MOVE(obj) (*(uint8_t **)((obj) + 12))
#define FRAME(obj) (*(SfFrame **)(*(uint8_t **)((obj) + 8) + 12))
    typedef struct ParaListNode {
        uint8_t *object;
        uint32_t previous;
        struct ParaListNode *next;
    } ParaListNode;
    typedef struct {
        int32_t x, y, z, pad;
    } ParaTransform;
    extern SfAddress D_8011F644, D_8011F67C;
    extern uint8_t *gPlayerInfo, *sf_gPlayer2Info;
    extern void MovementGobjTeleport(uint8_t *, int *);
    extern void movementExecuteResetFunction_ByRotation(void (*)(char *, void *), char *, int *, int *);
    extern void MovementGobjAttachToParent(uint8_t *, uint8_t *);
    extern void MovementAddGobj(uint8_t *);
    extern void EGSFrameUpdateHierarchy(SfFrame *);
    extern void JoystickCameraRequestCutToBehind(char *);
    extern void OBJ_PARA_2524(uint8_t *, int32_t, uint8_t);
    register uint8_t *actor __asm__("$19") = object;
    register int32_t enable __asm__("$20");
    register uint8_t *chute __asm__("$18");
    ParaTransform position, rotation;
    register ParaListNode *chosen __asm__("$5");
    register uint8_t *owner __asm__("$2");
    register ParaListNode *node __asm__("$4");

    __asm__ ("" : "=r"(actor) : "0"(actor));
    if (!MOVE(actor))
        return;
    enable = activate;
    __asm__ ("" : "=r"(enable) : "0"(enable));
    owner = 0;
    __asm__ ("" : "=r"(owner) : "0"(owner) : "memory");
    node = (ParaListNode *)(uintptr_t)D_8011F644;
    __asm__ ("" : "=r"(node) : "0"(node));
    chosen = 0;
    for (; node; node = node->next) {
        int32_t link;
        if (owner == actor)
            break;
        link = *(int32_t *)(OBJECT_RECORD(OBJECT_ID(node->object)) + 48);
        owner = link == -1 ? 0 : (uint8_t *)(uintptr_t)gGobjArray[link];
        if (owner == actor || (!owner && !chosen))
            chosen = node;
    }
    if (!chosen)
        return;

    chute = chosen->object;
    EGSListRemove(&D_8011F644, (SfListNode *)chosen);
    EGSListAdd(&D_8011F67C, (SfAddress)(uintptr_t)chute);

    if (*(int32_t *)(OBJECT_RECORD(OBJECT_ID(chute)) + 48) == -1) {
        register void (*teleport)(char *, void *) __asm__("$16") =
            (void (*)(char *, void *))MovementGobjTeleport;
        __asm__ ("" : "=r"(teleport) : "0"(teleport));
        movementExecuteResetFunction_ByRotation(teleport, (char *)actor, 0, 0);
        position.x = 0;
        position.y = 288;
        position.z = 0;
        EGSFrameTransformPoint((uint32_t *)&position, FRAME(actor), 0, (uint32_t *)&position);
        rotation = *(const ParaTransform *)(MOVE(actor) + 128);
        movementExecuteResetFunction_ByRotation(teleport, (char *)chute, &position.x, &rotation.x);
    } else {
        register void (*teleport)(char *, void *) __asm__("$17");
        movementExecuteResetFunction_ByRotation((void (*)(char *, void *))MovementGobjTeleport,
                                               (char *)chute, 0, 0);
        rotation = *(const ParaTransform *)(MOVE(chute) + 128);
        if (actor == gPlayerInfo || actor == sf_gPlayer2Info)
            rotation.x = 284;
        teleport = (void (*)(char *, void *))MovementGobjTeleport;
        __asm__ ("" : "=r"(teleport) : "0"(teleport));
        movementExecuteResetFunction_ByRotation(teleport, (char *)chute, 0, &rotation.x);
        position.x = 0;
        position.y = -288;
        position.z = 0;
        EGSFrameTransformPoint((uint32_t *)&position, FRAME(chute), 0, (uint32_t *)&position);
        movementExecuteResetFunction_ByRotation(teleport, (char *)actor, &position.x, &rotation.x);
        if (actor == gPlayerInfo || actor == sf_gPlayer2Info)
            JoystickCameraRequestCutToBehind((char *)actor);
    }

    MovementGobjAttachToParent(actor, chute);
    EGSFrameUpdateHierarchy(FRAME(chute));
    {
        register uint32_t flags __asm__("$2");
        register uint32_t mask __asm__("$3");
        register uint8_t *movement __asm__("$4") = MOVE(actor);
        __asm__ volatile ("" : "=r"(movement) : "0"(movement) : "memory");
        flags = *(volatile uint32_t *)(movement + 260);
        __asm__ volatile ("" : "=r"(flags) : "0"(flags) : "memory");
        mask = ~0x200u;
        __asm__ ("" : "=r"(mask) : "0"(mask), "r"(flags));
        flags &= mask;
        __asm__ ("" : "=r"(flags) : "0"(flags));
        *(uint32_t *)(movement + 260) = flags;
        __asm__ ("" : : : "memory");
    }
    {
        register uint32_t shouldActivate __asm__("$2") = (uint8_t)enable;
        __asm__ ("" : "=r"(shouldActivate) : "0"(shouldActivate) : "memory");
        if (shouldActivate) {
            chute[1] |= 0x80;
            MovementAddGobj(chute);
        } else {
            chute[1] &= ~0x80;
        }
    }
    {
        int32_t id = OBJECT_ID(chute);
        SysPostMessage(5, 4, id, id, 0, 0, 0, 0);
        id = OBJECT_ID(chute);
        SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    }
    if (actor[38] == 2) {
        uint8_t *records = gameObjectsInfo;
        *(int32_t *)(records + OBJECT_ID(chute) * 76 + 44) =
            *(int32_t *)(records + OBJECT_ID(actor) * 76 + 44);
        *(int16_t *)(records + OBJECT_ID(chute) * 76 + 40) = 64;
        OBJ_PARA_2524(chute, 2, 0);
    }
#undef FRAME
#undef MOVE
#undef OBJECT_RECORD
#undef OBJECT_ID
}

/* AUTHORED name: OBJ_PARA.BNR +0x1F8C (no SYPHON.MAP symbol). Moves a chute from the active to the idle list and posts message 4; bal caller +0x42C. */
void OBJ_PARA_1F8C(uint8_t *chute)
{
    extern SfAddress D_8011F67C;
    extern SfAddress D_8011F644;
    extern void MovementRemoveGobj(uint8_t *gobj);
    SfAddress *list = &D_8011F67C;
    uint8_t *node = EGSListFind((uint8_t *)list, 0, (uint32_t)(uintptr_t)chute);
    if (node) {
        int32_t index;
        EGSListRemove(list, (SfListNode *)node);
        EGSListAdd(&D_8011F644, (uint32_t)(uintptr_t)chute);
        MovementRemoveGobj(chute);
        chute[1] &= 0x7F;
        index = *(int16_t *)(chute + 2);
        SysPostMessage(4, 4, index, index, 0, 0, 0, 0);
    }
}

/* OBJ_PARA.BNR +0x2028: detaches the object if it has a parent. */
void OBJ_PARA_2028(uint8_t *gobj)
{
    extern void MovementGobjDetachFromParent(uint8_t *gobj);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern int16_t SysPlaySong(int32_t type, int32_t song, int32_t source, int32_t *position);
    register int32_t stackAddress __asm__("$29");
    uint8_t *data;
    uint8_t *parent;
    int32_t id;

    {
        register uint8_t *objectData __asm__("$2") = *(uint8_t **)(gobj + 12);
        __asm__("" : "=r"(objectData) : "0"(objectData));
        parent = *(uint8_t **)(objectData + 0x184);
    }
    if (parent) {
        id = *(int16_t *)(parent + 2);
        SysPostMessage(15, 4, id, id, 0, 0, 0, 0);
        MovementGobjDetachFromParent(gobj);
        data = *(uint8_t **)(gobj + 12);
        *(uint32_t *)(data + 0x104) |= 0x200;
        SysPostMessage(1, 2, 0xffff, 0xffff, 0x170000 | *(uint16_t *)(gobj + 2), 0, 0, 0);
        CASRequestAction(*(int16_t *)(gobj + 2), 134);
        if (stackAddress < 0) {
            /* Keep argument setup out of the retail stack-address guard's delay slot. */
            __asm__ volatile("" : : : "$4");
            SysPlaySong(0, 36, (int32_t)(uintptr_t)gobj, 0);
        }
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x20F4 (no SYPHON.MAP symbol). Transforms the module offset static +0x2A88 ($s7 base) through the attached object's frame; bal caller +0x223C. */
void OBJ_PARA_20F4(uint8_t *gobj)
{
    extern const SfOffset4 OBJ_PARA_D_2A88;
    uint8_t *attached;
    SfOffset4 offset;
    attached = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x184);
    offset = OBJ_PARA_D_2A88;
    if (attached != 0) {
        offset.word[2] = 0x16F20;
        offset.word[1] = -0x2000;
        EGSFrameTransformVector((uint32_t *)&offset, *(SfFrame **)(*(uint8_t **)(attached + 8) + 0xC), 0, (uint32_t *)&offset);
        *(SfOffset4 *)(*(uint8_t **)(attached + 0xC) + 0x60) = offset;
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x21A0 (no SYPHON.MAP symbol). PARA attach/detach handler: on 0x10/0x11 attaches the player (or partner) to the chute, switches joystick mode and queues the camera callback. */
void OBJ_PARA_21A0(uint8_t *msg)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *D_8012AAD0;
    extern uint8_t *D_8011F59C;
    extern int32_t D_8011F6EC;
    extern void OBJ_PARA_01BC(void);
    extern void OBJ_PARA_1B74(uint8_t *g, int32_t f);
    extern void OBJ_PARA_2028(uint8_t *g);
    extern void OBJ_PARA_20F4(uint8_t *g);
    extern void sf_func_80056530(uint8_t *g, int32_t a, int32_t b);
    extern void sf_func_80041920();
    extern void sf_func_80013610(void (*fn)(), int32_t a, uint8_t *g);
    extern void sf_func_8015BB50(int32_t id, int32_t a);
    int32_t type = *(uint16_t *)msg;
    uint8_t *g;
    if (type == 0x10) {
        g = (uint8_t *)gGobjArray[*(int32_t *)(msg + 4)];
        if (g == gPlayerInfo || g == D_8012AAD0) {
            OBJ_PARA_1B74(g, 0);
            sf_func_80056530(g, 1, 0);
            sf_func_80013610(sf_func_80041920, 1, g);
        } else
            OBJ_PARA_1B74(g, 1);
        OBJ_PARA_20F4(g);
    } else if (type == 0x11) {
        g = (uint8_t *)gGobjArray[*(int32_t *)(msg + 4)];
        OBJ_PARA_2028(g);
        if (g == gPlayerInfo || g == D_8012AAD0)
            sf_func_80056530(g, 0, 0);
    } else if (type == 2) {
        int32_t id = *(int32_t *)(msg + 8);
        uint8_t *p = *(uint8_t **)(D_8011F59C + *(int32_t *)(gameObjectsInfo + id * 76) * 20 + 4);
        D_8011F6EC = id;
        if (*p) {
            g = (uint8_t *)gGobjArray[id];
            g[0x26] = 0;
            sf_func_8015BB50(*(int16_t *)(g + 2), 0);
            (*(uint8_t **)(g + 8))[8] |= 8;
            OBJ_PARA_01BC();
        }
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x2374 (no SYPHON.MAP symbol). Same body as OBJ_HELI_07D4; bal callers +0x2740, +0x2754, +0x28B8. */
void OBJ_PARA_2374(uint8_t *path, int32_t mode, int32_t index, int32_t *out)
{
    switch (mode) {
    case 1:
        out[0] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8);
        out[1] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8 + 2);
        out[2] = *(int16_t *)(*(uint8_t **)(path + 4) + index * 8 + 4);
        break;
    case 2:
        out[0] = *(int16_t *)(path + index * 12);
        out[1] = *(int16_t *)(path + index * 12 + 2);
        out[2] = *(int16_t *)(path + index * 12 + 4);
        break;
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x2410 (no SYPHON.MAP symbol). Same body as OBJ_HELI_0870; bal caller +0x271C. */
int32_t OBJ_PARA_2410(uint8_t *path, int32_t mode, int32_t index)
{
    switch (mode) {
    case 1:
        if (index == *(int32_t *)path - 1)
            return -1;
        return index + 1;
    case 2:
        return *(int8_t *)(path + index * 12 + 8);
    }
    return -1;
}

/* AUTHORED name: OBJ_PARA.BNR +0x246C (no SYPHON.MAP symbol). Same body as OBJ_HELI_08CC; bal callers +0x19F8, +0x29A0. */
uint8_t OBJ_PARA_246C(uint8_t *gobj, int32_t mode, int32_t value)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    int32_t count;
    uint8_t *points;
    uint8_t *data;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &points);
    data = *(uint8_t **)(gobj + 12);
    switch (mode) {
    case 1:
        return value == *(int32_t *)(data + 0x124);
    case 2:
        if (value == 0)
            return 0;
        return value == (*(uint16_t *)(points + *(int32_t *)(data + 0x124) * 12 + 6) & 0xF);
    }
    return 0;
}

void OBJ_PARA_2524(uint8_t *gobj, int32_t mode, uint8_t updateVelocity)
{
    extern int32_t OBJ_PARA_26C0(uint8_t *gobj, int32_t mode, uint8_t restart);
    extern uint8_t OBJ_PARA_292C(uint8_t *gobj, int32_t mode, int32_t selector);
    extern void OBJ_PARA_29F4(uint8_t *gobj, SfOffset4 *out);
    SfOffset4 current, target, velocity;

    OBJ_PARA_26C0(gobj, mode, 1);
    if (updateVelocity) {
        OBJ_PARA_292C(gobj, mode, -(mode == 1));
        current = **(SfOffset4 **)(gobj + 12);
        OBJ_PARA_29F4(gobj, &target);
        velocity.word[0] = target.word[0] - current.word[0];
        velocity.word[1] = target.word[1] - current.word[1];
        velocity.word[2] = target.word[2] - current.word[2];
        GTEMath_VectorNormal(velocity.word, velocity.word);
        {
            int32_t x = EGSMathFIXMul(velocity.word[0],
                *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 40));
            register int32_t id __asm__("$5") = *(int16_t *)(gobj + 2);
            register int32_t y __asm__("$4") = velocity.word[1];
            int32_t factor;
            /* The retail schedule stores the scaled X in the second call's delay slot. */
            __asm__("" : "=r"(id), "=r"(y) : "0"(id), "1"(y));
            factor = *(int16_t *)(gameObjectsInfo + id * 76 + 40);
            velocity.word[0] = x;
            velocity.word[1] = EGSMathFIXMul(y, factor);
        }
        velocity.word[2] = EGSMathFIXMul(velocity.word[2],
            *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 40));
        *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 96) = velocity;
    }
}

/* AUTHORED name: OBJ_PARA.BNR +0x26C0 (no SYPHON.MAP symbol). Path segment setup (twin of OBJ_HELI_0B20; callees +0x2410/+0x2374); bal callers +0x2544, +0x29B8. */
int32_t OBJ_PARA_26C0(uint8_t *gobj, int32_t mode, uint8_t restart)
{
    extern void LevelGetPathInfo(int32_t id, int32_t *count, uint8_t **points);
    extern int32_t EGSMath_VectorModulus(void *vector, int32_t *length);
    extern int32_t OBJ_PARA_2410(uint8_t *path, int32_t mode, int32_t index);
    extern void OBJ_PARA_2374(uint8_t *path, int32_t mode, int32_t index, int32_t *out);
    struct V4 { int32_t x, y, z, pad; };
    struct V4 from;
    struct V4 to;
    struct V4 delta;
    int32_t count;
    uint8_t *points;
    int32_t length;
    int32_t index;
    int32_t next;
    int32_t done;
    uint8_t *data;
    done = 0;
    LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &points);
    index = 0;
    data = *(uint8_t **)(gobj + 0xC);
    if (!restart)
        index = *(int32_t *)(data + 0x124);
    next = OBJ_PARA_2410(points, mode, index);
    if (next < 0) {
        next = index;
        done = 1;
    }
    OBJ_PARA_2374(points, mode, index, &from.x);
    OBJ_PARA_2374(points, mode, next, &to.x);
    delta.x = to.x - from.x;
    delta.y = to.y - from.y;
    delta.z = to.z - from.z;
    EGSMath_VectorModulus(&delta, &length);
    *(int32_t *)(data + 0x124) = next;
    *(struct V4 *)(data + 0x130) = from;
    *(int32_t *)(data + 0x140) = length;
    *(struct V4 *)(data + 0x144) = delta;
    *(int32_t *)(data + 0x128) = 0;
    return done;
}

/* AUTHORED name: OBJ_PARA.BNR +0x2810 (no SYPHON.MAP symbol). Aims the paratrooper carrier at its target object (same shape as OBJ_HELI_0C70) and hands the vector to OBJ_PARA_2374. */
void OBJ_PARA_2810(uint8_t *gobj, int32_t arg)
{
    typedef struct { int32_t x, y, z, pad; } ParaVec;
    extern void sf_func_8002D3A8(int16_t id, int32_t *first, int32_t *second);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern void OBJ_PARA_2374(int32_t data, int32_t arg, int32_t c, ParaVec *out);
    ParaVec d;
    ParaVec r;
    ParaVec v;
    ParaVec w;
    int32_t t[3];
    int32_t c;
    int32_t m;

    sf_func_8002D3A8(*(int16_t *)(gobj + 2), &t[0], &t[1]);
    gobj = *(uint8_t **)(gobj + 0xC);
    c = *(int32_t *)(gobj + 0x124);
    m = *(int32_t *)(gobj + 0x140);
    v = *(ParaVec *)(gobj + 0x144);
    t[2] = EGSMathFIXDiv(m - *(int32_t *)(gobj + 0x128), m);
    w.x = EGSMathFIXMul(v.x, t[2]);
    w.y = EGSMathFIXMul(v.y, t[2]);
    w.z = EGSMathFIXMul(v.z, t[2]);
    OBJ_PARA_2374(t[1], arg, c, &r);
    d.x = r.x - w.x;
    d.y = r.y - w.y;
    d.z = r.z - w.z;
    *(ParaVec *)(gobj + 0x130) = d;
}

/* AUTHORED name: OBJ_PARA.BNR +0x292C (no SYPHON.MAP symbol). Same body as OBJ_HELI_0D8C (via +0x246C, +0x26C0, +0x2810); bal callers +0x19D0, +0x2564. */
uint8_t OBJ_PARA_292C(uint8_t *gobj, int32_t mode, int32_t selector)
{
    extern uint8_t OBJ_PARA_246C(uint8_t *gobj, int32_t mode);
    extern uint8_t OBJ_PARA_26C0(uint8_t *gobj, int32_t mode, int32_t flag);
    extern void OBJ_PARA_2810(uint8_t *gobj, int32_t mode);
    uint8_t *data = *(uint8_t **)(gobj + 12);
    uint8_t result = 0;
    int32_t value;
    int32_t max;
    (void)selector;
    value = *(int32_t *)(data + 0x128);
    value += *(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 0x28);
    max = *(int32_t *)(data + 0x140);
    if (value >= max)
        value = max;
    *(int32_t *)(data + 0x128) = value;
    if (value >= max && !OBJ_PARA_246C(gobj, mode))
        result = OBJ_PARA_26C0(gobj, mode, 0);
    else
        OBJ_PARA_2810(gobj, mode);
    return result;
}

/* AUTHORED name: OBJ_PARA.BNR +0x29F4 (no SYPHON.MAP symbol). Same body as OBJ_HELI_0E54; bal callers +0x19DC, +0x1AB0, +0x2598. */
void OBJ_PARA_29F4(uint8_t *gobj, SfOffset4 *out)
{
    *out = *(SfOffset4 *)(*(uint8_t **)(gobj + 12) + 0x130);
}

/* AUTHORED name: OBJ_PARA.BNR +0x2A24 (no SYPHON.MAP symbol). Returns data+0x124; bal caller +0x1A80. */
int32_t OBJ_PARA_2A24(uint8_t *gobj)
{
    return *(int32_t *)(*(uint8_t **)(gobj + 12) + 0x124);
}

/* AUTHORED name: OBJ_PARA.BNR +0x2A38 (no SYPHON.MAP symbol). Same body as OBJ_HELI_0E84; bal caller +0x1A0C. */
int32_t OBJ_PARA_2A38(uint8_t *gobj)
{
    uint8_t *data = *(uint8_t **)(gobj + 12);
    return *(int32_t *)(data + 0x128) >= *(int32_t *)(data + 0x140);
}
