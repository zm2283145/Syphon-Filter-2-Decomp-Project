#include "sf/recovered.h"

/* iMovementGobjGetIntendedXZMoveDir: Copies the gobj's intended move direction from its movement
 * controller (+0x158 -> +0x28); when that is zero, falls back to the frame's facing column with Y
 * negated. A direction with a vertical component is flattened to the XZ plane and renormalised. */
void iMovementGobjGetIntendedXZMoveDir(uint8_t *obj, uint8_t *ctl, int32_t *v)
{
    typedef struct { int32_t w[4]; } SfV4;
    int16_t *frame;
    /* Retail sets the call argument before clearing v[1] and copies the second argument from it;
     * the $4 local register hint reproduces that and emits no instructions. */
    register int32_t *pv __asm__("$4");

    *(SfV4 *)v = *(SfV4 *)(*(uint8_t **)(*(uint8_t **)(obj + 0xC) + 0x158) + 0x28);
    if (v[0] == 0 && v[1] == 0 && v[2] == 0) {
        frame = *(int16_t **)(*(uint8_t **)(obj + 8) + 0xC);
        v[0] = frame[2];
        v[1] = frame[5];
        v[2] = frame[8];
        v[1] = -v[1];
    }
    pv = v;
    if (v[1]) {
        v[1] = 0;
        GTEMath_VectorNormal((uint32_t *)v, (uint32_t *)pv);
    }
}

int MovementGobjSetOrientation(uint8_t *movement, int *direction, int roll)
{
    struct vec4 { int x, y, z, w; } angles;
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(int *, int *);
    extern void EGSFrameSetOrientation(int, int, int *, int);
    if (!movement)
        return 0;
    if (!*(uint8_t **)(movement + 12)) {
        EGSFrameSetOrientation(*(int *)(*(uint8_t **)(movement + 8) + 12), 0, direction, roll);
    } else {
        angles.y = ratan2(direction[0], direction[2]);
        EGSGeometryFIX_VectorGetAngleFromXZPlane(direction, &angles.x);
        angles.z = roll;
        *(struct vec4 *)(*(uint8_t **)(movement + 12) + 192) = angles;
    }
    return 1;
}

void MovementGobjSetOrientationXZ(int gobj, int *direction)
{
    extern void MovementGobjSetOrientation(int, int *);
    int xz[3];
    xz[0] = direction[0];
    xz[1] = 0;
    xz[2] = direction[2];
    MovementGobjSetOrientation(gobj, xz);
}

int MovementGobjGetPosition(char *gobj, int *position)
{
    struct vec4 { int w[4]; };
    int *movement;
    if (gobj == 0)
        return 0;
    movement = *(int **)(gobj + 12);
    if (movement == 0) {
        int *frame = *(int **)(*(char **)(gobj + 8) + 12);
        position[0] = frame[5];
        position[1] = frame[6];
        position[2] = frame[7];
        position[1] = -position[1];
    } else {
        *(struct vec4 *)position = *(struct vec4 *)movement;
    }
    return 1;
}

uint32_t MovementGobjGetPivotPointHeightAboveLowestPoint(const uint8_t *object)
{
    const uint8_t *movement =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
    int32_t pivot = *(const int16_t *)(movement + 0x10a);
    uint32_t lowest = *(const uint32_t *)(movement + 4);
    pivot -= 6;
    return lowest - (uint32_t)pivot;
}

/* MovementCalculateApproachSpeed: SYPHON.MAP name. Closing speed of 'gobj' toward 'target': the relative velocity
 * projected on the unit vector from gobj to target. With 'useTracker' set and a player target, the player's camera
 * tracker supplies the target position (y negated) and velocity. */
int MovementCalculateApproachSpeed(uint8_t *gobj, uint8_t *target, uint32_t useTracker)
{
    typedef struct { int x; int y; int z; int w; } Vec4;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    Vec4 dir;
    Vec4 rel;
    Vec4 pos;
    Vec4 tpos;
    Vec4 tvel;
    struct { int v; int pad; } speed;
    uint8_t *tracker;
    uint8_t *m;

    if ((uint8_t)useTracker && (target == gPlayerInfo[0] || target == sf_gPlayer2Info)) {
        tracker = *(uint8_t **)(*(uint8_t **)(target + 32) + 224);
    } else {
        tracker = 0;
    }
    pos = *(Vec4 *)*(uint8_t **)(gobj + 12);
    if (!tracker) {
        tpos = *(Vec4 *)*(uint8_t **)(target + 12);
    } else {
        m = **(uint8_t ***)tracker;
        tpos.x = *(int *)(m + 20);
        tpos.y = *(int *)(m + 24);
        tpos.z = *(int *)(m + 28);
        tpos.y = -tpos.y;
    }
    dir.x = tpos.x - pos.x;
    dir.y = tpos.y - pos.y;
    dir.z = tpos.z - pos.z;
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    pos = *(Vec4 *)(*(uint8_t **)(gobj + 12) + 32);
    if (!tracker) {
        tvel = *(Vec4 *)(*(uint8_t **)(target + 12) + 32);
    } else {
        tvel = *(Vec4 *)(tracker + 32);
    }
    rel.x = pos.x - tvel.x;
    rel.y = pos.y - tvel.y;
    rel.z = pos.z - tvel.z;
    speed.v = EGSMathFIXMul(rel.x, dir.x) + EGSMathFIXMul(rel.y, dir.y) + EGSMathFIXMul(rel.z, dir.z);
    return speed.v;
}

/* Adapted from the SF3 project's MIT-licensed matching C. */
int32_t movementGobjIsStopMoving(uint8_t *object)
{
    uint8_t *movement = *(uint8_t **)(object + 0x0c);
    uint32_t flags = *(uint32_t *)(movement + 0x104);

    if ((flags & 0x400) != 0 &&
        (*(uint32_t *)(movement + 0x154) & 0x40000) != 0) {
        /* Keep checking the three movement axes. */
    } else if ((flags & 0x200) != 0) {
        return 0;
    }

    if ((uint32_t)(*(int32_t *)(movement + 0x20) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0x24) + 0x1800) <= 0x3000) {
        register uint32_t test __asm__("$2");
        test = (uint32_t)(*(int32_t *)(movement + 0x28) + 0x1800) <= 0x3000;
        if (test)
            return 1;
    }
    return 0;
}

int32_t movementGobjIsStopMovingAndRotating(uint8_t *object)
{
    uint8_t *movement = *(uint8_t **)(object + 0x0c);
    uint32_t flags = *(uint32_t *)(movement + 0x104);

    if ((flags & 0x400) != 0 &&
        (*(uint32_t *)(movement + 0x154) & 0x40000) != 0) {
        /* Keep checking the movement and rotation axes. */
    } else if ((flags & 0x200) != 0)
        return 0;

    if ((uint32_t)(*(int32_t *)(movement + 0x60) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0x64) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0x68) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xe0) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xe4) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xe8) + 0x1800) <= 0x3000 &&
        (uint32_t)(*(int32_t *)(movement + 0xf0) + 0x1200) <= 0x2400 &&
        (uint32_t)(*(int32_t *)(movement + 0xf4) + 0x1200) <= 0x2400) {
        register uint32_t test __asm__("$2");
        test = (uint32_t)(*(int32_t *)(movement + 0xf8) + 0x1200) <= 0x2400;
        if (test)
            return 1;
    }
    return 0;
}

/* Adapted from the SF3 project's MIT-licensed matching C. */
uint32_t MovementBasicInfoReset(uint32_t *movement, const SfOffset4 *initial)
{
    if (initial) {
        *(SfOffset4 *)(movement + 0) = *initial;
        *(SfOffset4 *)(movement + 16) = *initial;
    }
    movement[4] = 0;
    movement[5] = 0;
    movement[6] = 0;
    movement[8] = 0;
    movement[9] = 0;
    movement[10] = 0;
    movement[12] = 0;
    movement[13] = 0;
    movement[14] = 0;
    movement[20] = 0;
    movement[21] = 0;
    movement[22] = 0;
    movement[24] = 0;
    movement[25] = 0;
    movement[26] = 0;
    movement[28] = 0;
    movement[29] = 0;
    movement[30] = 0;
    return 1;
}

uint32_t MovementBasicInfoUpdate(uint32_t *movement,
                                 const SfOffset4 *position)
{
    *(SfOffset4 *)(movement + 16) = *position;
    movement[20] = movement[16] - movement[0];
    movement[21] = movement[17] - movement[1];
    movement[22] = movement[18] - movement[2];
    movement[20] <<= 12;
    movement[21] <<= 12;
    movement[22] <<= 12;
    *(SfOffset4 *)(movement + 24) = *(const SfOffset4 *)(movement + 20);
    movement[28] = movement[24] - movement[8];
    movement[29] = movement[25] - movement[9];
    movement[30] = movement[26] - movement[10];
    return 1;
}

uint32_t MovementBasicInfoUpdateCurrent(uint32_t *movement)
{
    *(SfOffset4 *)(movement + 0) = *(const SfOffset4 *)(movement + 16);
    *(SfOffset4 *)(movement + 4) = *(const SfOffset4 *)(movement + 20);
    *(SfOffset4 *)(movement + 8) = *(const SfOffset4 *)(movement + 24);
    *(SfOffset4 *)(movement + 12) = *(const SfOffset4 *)(movement + 28);
    return 1;
}

void MovementGobjReset(uint8_t *gobj, uint8_t *reset)
{
    extern void EGSFrameSetMatrix_l(uint8_t *frame, int mode, void *m) __asm__("EGSFrameSetMatrix");
    extern void EGSFrameSetPosition_l(uint8_t *frame, int mode, void *pos) __asm__("EGSFrameSetPosition");
    extern void EGSFrameSetRotationMatrix_l(uint8_t *frame, int mode, void *m) __asm__("EGSFrameSetRotationMatrix");
    extern void EGSFrameSetRotationYXZ_l(uint8_t *frame, int mode, void *rot) __asm__("EGSFrameSetRotationYXZ");
    extern void EGSFrameSetOrientation_l(uint8_t *frame, int mode, void *dir, int roll) __asm__("EGSFrameSetOrientation");
    extern void EGSFrameUpdateNode_l(uint8_t *frame) __asm__("EGSFrameUpdateNode");
    extern void EGSFrameLookAtPoint_l(uint8_t *frame, int mode, void *point, int roll) __asm__("EGSFrameLookAtPoint");
    extern void EGSFrameUpdateHierarchy_l(uint8_t *frame) __asm__("EGSFrameUpdateHierarchy");
    extern void MovementGobjDetachFromParent_l(uint8_t *gobj) __asm__("MovementGobjDetachFromParent");
    extern void MovementGobjDetachChildren_l(uint8_t *gobj) __asm__("MovementGobjDetachChildren");
    extern void EGSFrameGetPosition_l(uint8_t *frame, uint8_t *ref, int32_t *pos) __asm__("EGSFrameGetPosition");
    extern void MovementBasicInfoReset_l(uint8_t *info, int32_t *value) __asm__("MovementBasicInfoReset");
    extern void EGSFrameGetRotationMatrix_l(uint8_t *frame, uint8_t *ref, int16_t *m) __asm__("EGSFrameGetRotationMatrix");
    extern void EGSGeometry_RotationMatrixToAngleYXZ_l(int16_t *m, int32_t *ang) __asm__("EGSGeometry_RotationMatrixToAngleYXZ");
    extern void iMovementGobjUpdateExtendedBodyInfo_l(uint8_t *gobj) __asm__("iMovementGobjUpdateExtendedBodyInfo");
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    uint8_t *move = *(uint8_t **)(gobj + 12);
    int32_t pos[4];
    int32_t ang[4];
    int16_t mat[16];
    int32_t v[4];

    switch (*(uint32_t *)(reset + 4)) {
    case 0:
        if (*(uint32_t *)(reset + 40) & 1) {
            EGSFrameSetMatrix_l(frame, 0, reset + 8);
        }
        break;
    case 1:
        if (*(uint32_t *)(reset + 56) & 1) {
            EGSFrameSetPosition_l(frame, 0, reset + 8);
        }
        if (*(uint32_t *)(reset + 56) & 2) {
            EGSFrameSetRotationMatrix_l(frame, 0, reset + 24);
        }
        break;
    case 2:
        if (*(uint32_t *)(reset + 40) & 1) {
            EGSFrameSetPosition_l(frame, 0, reset + 8);
        }
        if (*(uint32_t *)(reset + 40) & 2) {
            EGSFrameSetRotationYXZ_l(frame, 0, reset + 24);
        }
        break;
    case 3:
        if (*(uint32_t *)(reset + 44) & 1) {
            EGSFrameSetPosition_l(frame, 0, reset + 8);
        }
        if (*(uint32_t *)(reset + 44) & 2) {
            EGSFrameSetOrientation_l(frame, 0, reset + 24, *(int32_t *)(reset + 40));
        }
        break;
    case 4:
        if (*(uint32_t *)(reset + 44) & 0x100) {
            EGSFrameSetPosition_l(frame, 0, reset + 8);
        }
        if (*(uint32_t *)(reset + 44) & 0x200) {
            uint8_t *point = reset + 24;
            EGSFrameUpdateNode_l(frame);
            v[0] = *(int32_t *)(frame + 20);
            v[1] = *(int32_t *)(frame + 24);
            v[2] = *(int32_t *)(frame + 28);
            v[1] = -v[1];
            if (reset[44]) {
                *(int32_t *)(reset + 28) = v[1];
            }
            EGSFrameLookAtPoint_l(frame, 0, point, *(int32_t *)(reset + 40));
        }
        break;
    }
    if (*(uint8_t **)(frame + 32) != 0) {
        EGSFrameUpdateHierarchy_l(frame);
    }
    if (move != 0) {
        uint8_t *ref;
        MovementGobjDetachFromParent_l(gobj);
        MovementGobjDetachChildren_l(gobj);
        ref = 0;
        if (*(uint8_t **)(frame + 32) != 0) {
            ref = *(uint8_t **)(*(uint8_t **)(frame + 32) + 32);
        }
        EGSFrameGetPosition_l(frame, ref, pos);
        MovementBasicInfoReset_l(move, pos);
        EGSFrameGetRotationMatrix_l(frame, ref, mat);
        EGSGeometry_RotationMatrixToAngleYXZ_l(mat, ang);
        MovementBasicInfoReset_l(move + 128, ang);
        *(uint32_t *)(move + 260) &= ~0x100;
        iMovementGobjUpdateExtendedBodyInfo_l(gobj);
        *(int32_t *)(move + 340) = 0;
        *(int32_t *)(move + 356) = 0;
        *(int32_t *)(move + 360) = 0;
        *(int32_t *)(move + 364) = 0;
        *(int32_t *)(move + 372) = 0;
        *(int32_t *)(move + 376) = 0;
        *(int32_t *)(move + 380) = 0;
        *(uint32_t *)(move + 260) &= ~0x400;
        *(uint32_t *)(move + 260) &= ~0x800;
        *(int16_t *)(move + 262) = -32767;
    }
}

/* MovementInfoInit: SYPHON.MAP name (port of SF3's match). */
void MovementInfoInit(void *info)
{
    extern void *memset(void *, int, unsigned int);
    memset(info, 0, 400);
}

int MovementGobjInit(uint8_t *gobj, void *matrix, void *rotation, void *position, uint8_t add)
{
    typedef struct {
        uint8_t pad0[256];
        uint8_t b256;
        uint8_t b257;
        uint8_t b258;
        uint8_t b259;
        uint32_t f260_0 : 8;
        uint32_t f260_8 : 4;
        uint32_t onList : 1;
        uint32_t f260_13 : 19;
        uint8_t pad264[80];
        int32_t w344;
        int32_t w348;
        int32_t w352;
        uint8_t pad356[40];
        int32_t w396;
    } MoveInfo;
    extern void MovementInfoInit(MoveInfo *info);
    extern void MovementRemoveGobj(uint8_t *gobj);
    extern void PhysicsGobjBasicInit(uint8_t *gobj, int32_t a, int32_t b);
    extern void CollisionGobjBasicInit(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern int32_t iMovementFindGobjOnList(uint8_t *gobj);
    extern void MovementAddGobj(uint8_t *gobj);
    extern void MovementGobjReset();
    extern void movementExecuteResetFunction_ByMatrix(void (*fn)(), uint8_t *gobj, void *matrix);
    extern void movementExecuteResetFunction_ByRotation(void (*fn)(), uint8_t *gobj, void *rotation, void *position);
    MoveInfo **slot;
    MoveInfo *info;

    if (gobj == 0)
        return 0;
    slot = (MoveInfo **)(gobj + 12);
    if (*slot == 0) {
        info = (MoveInfo *)EGSMemMalloc(400);
        *slot = info;
        if (info == 0)
            return 0;
        MovementInfoInit(info);
    } else if ((*slot)->onList) {
        MovementRemoveGobj(gobj);
    }
    (*slot)->b256 = 0;
    (*slot)->b257 = 3;
    PhysicsGobjBasicInit(gobj, -1, 0);
    CollisionGobjBasicInit(gobj, -32767, -1, -1, -1, -1);
    (*slot)->b258 = 0;
    (*slot)->onList = iMovementFindGobjOnList(gobj);
    (*slot)->b259 = 0;
    (*slot)->f260_0 = 0;
    iMovementInfoInitPathInfo((uint32_t *)*slot);
    (*slot)->w344 = 0;
    (*slot)->w348 = 0;
    (*slot)->w352 = 0;
    (*slot)->w396 = 0;
    if (add == 1)
        MovementAddGobj(gobj);
    if (matrix != 0)
        movementExecuteResetFunction_ByMatrix(MovementGobjReset, gobj, matrix);
    else
        movementExecuteResetFunction_ByRotation(MovementGobjReset, gobj, rotation, position);
    return 1;
}

void iMovementInfoInitPathInfo(uint32_t *movement)
{
    movement[0x124 / 4] = 0;
    movement[0x128 / 4] = 0;
    movement[0x12c / 4] = 0;
    movement[0x130 / 4] = 0;
    movement[0x134 / 4] = 0;
    movement[0x138 / 4] = 0;
    movement[0x140 / 4] = 0;
    movement[0x144 / 4] = 0;
    movement[0x148 / 4] = 0;
    movement[0x14c / 4] = 0;
}

unsigned char MovementGobjBasicInit(int gobj)
{
    extern unsigned char MovementGobjInit(int, int, int, int, int);
    return MovementGobjInit(gobj, 0, 0, 0, 0);
}

void SYSMovementInit(void)
{
    extern uint32_t sf_main_word_8011f160;
    extern uint32_t sf_main_word_8011f728;
    sf_main_word_8011f160 = 0;
    sf_main_word_8011f728 = 0;
}

int MovementAddGobj(char *gobj)
{
    extern char *mMovementList;
    char *node;
    if (gobj == 0 || *(char **)(gobj + 12) == 0)
        return 0;
    if (mMovementList == 0) {
        mMovementList = gobj;
    } else {
        for (node = mMovementList; node; node = *(char **)(*(char **)(node + 12) + 0x18c)) {
            if (node == gobj)
                return 0;
        }
        {
            char *movement = *(char **)(gobj + 12);
            char *old = mMovementList;
            mMovementList = gobj;
            *(char **)(movement + 0x18c) = old;
        }
    }
    *(unsigned int *)(*(char **)(gobj + 12) + 0x104) |= 0x1000;
    return 1;
}

int MovementRemoveGobj(void *gobj_arg)
{
    typedef struct MovementInfo MovementInfo;
    typedef struct MovementGobj {
        uint8_t pad[12];
        MovementInfo *move;
    } MovementGobj;
    struct MovementInfo {
        uint8_t pad0[260];
        int32_t flags;
        uint8_t pad1[132];
        MovementGobj *next;
    };
    extern MovementGobj *mMovementList;
    MovementGobj *gobj = gobj_arg;
    MovementGobj *cur;
    MovementGobj *prev;

    if (gobj == 0) {
        return 0;
    }
    if (gobj->move == 0) {
        return 0;
    }
    cur = mMovementList;
    prev = 0;
    while (cur != gobj) {
        if (cur == 0) {
            break;
        }
        prev = cur;
        cur = cur->move->next;
    }
    if (cur == 0) {
        return 0;
    }
    if (prev == 0) {
        mMovementList = gobj->move->next;
    } else {
        prev->move->next = gobj->move->next;
    }
    gobj->move->flags &= ~0x1000;
    return 1;
}

int iMovementFindGobjOnList(char *gobj)
{
    extern char *mMovementList;
    char *node;
    for (node = mMovementList; node; node = *(char **)(*(char **)(node + 12) + 0x18c)) {
        if (node == gobj)
            return 1;
    }
    return 0;
}

/* iMovementGobjUpdateCollisionLowestFrame: SYPHON.MAP name (ported from the SF3 main-a match; SF2 retail 0x80066CD4, 612 bytes - SF2 tests the movement record after\n * the 0x10 flag and has no bone-list null test; called by
 * iMovementGobjUpdateExtendedBodyInfo for human gobjs). For a human (type 1/2) whose model has bone frames (+16 -> +40
 * flag 0x400000) it scans the 15 bone positions (y mirrored) for the lowest and - ignoring bones 1-4 and 7-10 - the
 * highest point and stores the gobj x/z with those heights (clamped to 16 bits) as the movement box (+264..+276);
 * otherwise both box points are the gobj position. Always returns 1.
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. */
typedef struct { int32_t vx, vy, vz, pad; } SfLfVec; int32_t iMovementGobjUpdateCollisionLowestFrame(uint8_t *gobj)
{
    extern int32_t EGSMath_ValueLimitMagnitude(int32_t value, int32_t limit);
    uint8_t *anim;
    SfLfVec v;
    int32_t lo;
    int32_t hi;
    int32_t i;

    if ((gobj[38] == 1 || gobj[38] == 2)
        && (*(uint32_t *)(*(uint8_t **)((anim = *(uint8_t **)(gobj + 8)) + 16) + 40) & 0x400000)
        && !(anim[8] & 0x10)
        && *(uint8_t **)(gobj + 12) != 0) {
        uint8_t *b = **(uint8_t ***)(anim + 24);

        v.vx = *(int32_t *)(b + 20);
        v.vy = *(int32_t *)(b + 24);
        v.vz = *(int32_t *)(b + 28);
        v.vy = -v.vy;
        lo = hi = v.vy;
        for (i = 1; i < 15; i++) {
            b = (*(uint8_t ***)(*(uint8_t **)(gobj + 8) + 24))[i];
            v.vx = *(int32_t *)(b + 20);
            v.vy = *(int32_t *)(b + 24);
            v.vz = *(int32_t *)(b + 28);
            v.vy = -v.vy;
            if (v.vy < lo)
                lo = v.vy;
            else if (v.vy > hi && i != 8 && i != 2 && i != 9 && i != 3 && i != 7 && i != 1 && i != 10 && i != 4)
                hi = v.vy;
        }
        lo = EGSMath_ValueLimitMagnitude(lo, 32767);
        hi = EGSMath_ValueLimitMagnitude(hi, 32767);
        {
            uint8_t *m = *(uint8_t **)(gobj + 12);
            *(int16_t *)(m + 264) = *(int32_t *)m;
            *(int16_t *)(m + 266) = lo;
            *(int16_t *)(m + 268) = *(int32_t *)(m + 8);
        }
        {
            uint8_t *m = *(uint8_t **)(gobj + 12);
            *(int16_t *)(m + 272) = *(int32_t *)m;
            *(int16_t *)(m + 274) = hi;
            *(int16_t *)(m + 276) = *(int32_t *)(m + 8);
        }
    } else {
        v = **(SfLfVec **)(gobj + 12);
        {
            uint8_t *m = *(uint8_t **)(gobj + 12);
            *(int16_t *)(m + 264) = v.vx;
            *(int16_t *)(m + 266) = v.vy;
            *(int16_t *)(m + 268) = v.vz;
        }
        {
            uint8_t *m = *(uint8_t **)(gobj + 12);
            *(int16_t *)(m + 272) = v.vx;
            *(int16_t *)(m + 274) = v.vy;
            *(int16_t *)(m + 276) = v.vz;
        }
    }
    return 1;
}

/* Claude MAIN matcher round 7: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iMovementGobjUpdateExtendedBodyInfo: delegates object kinds 1-2 to iMovementGobjUpdateCollisionLowestFrame; for movement mode 6 it builds the Y-mirrored animation matrix, takes the Y-flipped animation box, expands it to eight box points and stores the lowest point as three halfwords at movement+264. Ported from the SF1 decomp (iMovementGobjUpdateExtendedBodyInfo, counterpart_matches.c) with SF2's kind byte (+38), mode (+258 == 6) and halfword output */
void iMovementGobjUpdateExtendedBodyInfo(uint8_t *gobj)
{
    extern void iMovementGobjUpdateCollisionLowestFrame(uint8_t *gobj);
    typedef struct { int16_t m[9]; int16_t pad; int32_t t[3]; } SfLowMatrix;
    typedef struct { int16_t x, y, z, w; } SfLowPoint;
    typedef struct { int32_t x, y, z, w; } SfLowVec;
    uint8_t *move = *(uint8_t **)(gobj + 12);
    SfLowVec lowest;
    struct { int32_t box[8]; SfLowPoint points[8]; } bp;
    SfLowMatrix m;
    SfLowMatrix *src;
    SfLowVec *low;
    int32_t *box;
    int32_t t;
    int32_t i;

    if ((uint8_t)(gobj[38] - 1) < 2) {
        iMovementGobjUpdateCollisionLowestFrame(gobj);
        return;
    }
    if (move[258] != 6) {
        return;
    }
    low = &lowest;
    src = *(SfLowMatrix **)(*(uint8_t **)(gobj + 8) + 12);
    m.m[0] = src->m[0];
    m.m[1] = -src->m[1];
    m.m[2] = src->m[2];
    m.m[3] = -src->m[3];
    m.m[4] = src->m[4];
    m.m[5] = -src->m[5];
    m.m[6] = src->m[6];
    m.m[7] = -src->m[7];
    m.m[8] = src->m[8];
    m.t[0] = src->t[0];
    m.t[1] = -src->t[1];
    m.t[2] = src->t[2];
    box = bp.box;
    EGSAnimGetBox((void *)*(uint8_t **)(gobj + 8), 0, (void *)box);
    t = bp.box[1];
    bp.box[1] = -bp.box[5];
    bp.box[5] = -t;
    EGSGeometry_GetBoxPoints(box, (void *)bp.points, (void *)&m);
    lowest.x = bp.points[0].x;
    lowest.y = bp.points[0].y;
    lowest.z = bp.points[0].z;
    for (i = 1; i < 8; i++) {
        if ((bp.points + i)->y < low->y) {
            low->x = bp.points[i].x;
            low->y = bp.points[i].y;
            low->z = bp.points[i].z;
        }
    }
    *(int16_t *)(move + 264) = lowest.x;
    *(int16_t *)(move + 266) = lowest.y;
    *(int16_t *)(move + 268) = lowest.z;
}

void MovementGobjAttachToParentFrame(char *gobj, int parent)
{
    extern void EGSFrameAddNode(int, int);
    extern void MovementGobjReset();
    extern void movementExecuteResetFunction_ByMatrix(void *, char *, int);
    EGSFrameAddNode(*(int *)(*(char **)(gobj + 8) + 12), parent);
    if (*(int *)(gobj + 12))
        movementExecuteResetFunction_ByMatrix(MovementGobjReset, gobj, 0);
}

/* MovementGobjAttachToParent: SYPHON.MAP name. Attaches a movement game object to a parent (or detaches it when the
 * parent is NULL): refuses when the object's frame is itself bound, unlinks the old parent, detaches whatever the new
 * parent carried, clears the two relative-offset records when the parent changes and re-links the frame hierarchy.
 * Ported from the SF3 match; field names are authored. */
void MovementGobjAttachToParent(uint8_t *gobj_p, uint8_t *parent_p)
{
    typedef struct { int32_t v[4]; } Rec16;
    typedef struct MoveGobj MoveGobj;
    typedef struct {
        uint8_t pad0[356];
        Rec16 offset;
        Rec16 offset2;
        MoveGobj *owner;
        MoveGobj *child;
    } MoveInfo;
    typedef struct {
        uint8_t pad0[12];
        uint8_t *frame;
    } MoveModel;
    struct MoveGobj {
        uint8_t pad0[8];
        MoveModel *model;
        MoveInfo *info;
    };
    extern void MovementGobjDetachFromParent_l(MoveGobj *gobj) __asm__("MovementGobjDetachFromParent");
    extern void EGSFrameUpdateNode_l(void *frame) __asm__("EGSFrameUpdateNode");
    extern void EGSFrameAddNode_l(void *frame, void *parent) __asm__("EGSFrameAddNode");
#define GOBJ ((MoveGobj *)gobj_p)
#define PARENT ((MoveGobj *)parent_p)
    uint8_t *parentFrame = 0;
    MoveGobj *old;
    uint8_t *frame;

    if (GOBJ->info->owner == 0) {
        uint8_t *b = *(uint8_t **)(GOBJ->model->frame + 32);
        int32_t bound = 0;
        if (b != 0)
            bound = *(int32_t *)(b + 32);
        if (bound != 0)
            return;
    }
    if (GOBJ != 0 && GOBJ->info == 0)
        return;
    if (PARENT != 0 && PARENT->info == 0)
        return;
    old = GOBJ->info->owner;
    if (old != 0)
        old->info->child = 0;
    GOBJ->info->owner = PARENT;
    frame = GOBJ->model->frame;
    if (PARENT != 0) {
        if (PARENT->info->child != 0)
            MovementGobjDetachFromParent_l(PARENT->info->child);
        PARENT->info->child = GOBJ;
        parentFrame = PARENT->model->frame;
    }
    if (PARENT != old) {
        MoveInfo *mi = GOBJ->info;
        Rec16 zero = { { 0, 0, 0, 0 } };
        mi->offset = zero;
        mi->offset2 = zero;
    }
    EGSFrameUpdateNode_l(frame);
    EGSFrameUpdateNode_l(parentFrame);
    EGSFrameAddNode_l(frame, parentFrame);
#undef GOBJ
#undef PARENT
}

void MovementGobjDetachFromParent(uint8_t *gobj)
{
    extern void MovementGobjAttachToParent(uint8_t *gobj, uint8_t *parent);
    MovementGobjAttachToParent(gobj, 0);
}

/* MovementGobjDetachChildren: SYPHON.MAP name. Detaches the child attached to a movement game object (+392 of its
 * movement info), if any. The prototype's EGSDebugAssert checks are compiled out in retail. */
void MovementGobjDetachChildren(uint8_t *gobj)
{
    extern void MovementGobjDetachFromParent(uint8_t *gobj);
    uint8_t *child = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 392);

    if (child)
        MovementGobjDetachFromParent(child);
}

/* iMovementGobjUpdateParentChildTranslation: Moves a child game object's frame along with its parent when the parent is not frozen. */
void iMovementGobjUpdateParentChildTranslation(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfPcVec;

    extern const SfPcVec D_8010A7BC;
    extern uint8_t imovementGobjIsFrozen_p(uint8_t *gobj, uint8_t *mi) __asm__("imovementGobjIsFrozen");
    extern void EGSFrameUpdateNode_p(uint8_t *frame) __asm__("EGSFrameUpdateNode");
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    SfPcVec c;
    SfPcVec d;
    SfPcVec prev;
    SfPcVec cur;
    uint8_t *frame;

    if (imovementGobjIsFrozen_p(gobj, mi)) {
        uint8_t *f = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
        prev = D_8010A7BC;
        EGSFrameUpdateNode_p(f);
        *(SfPcVec *)(mi + 356) = prev;
        return;
    }
    frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    prev = *(SfPcVec *)mi;
    EGSFrameUpdateNode_p(frame);
    cur.vx = *(int32_t *)(frame + 20);
    cur.vy = *(int32_t *)(frame + 24);
    cur.vz = *(int32_t *)(frame + 28);
    cur.vy = -cur.vy;
    d.vx = cur.vx - prev.vx;
    d.vy = cur.vy - prev.vy;
    d.vz = cur.vz - prev.vz;
    d.vx = d.vx << 12;
    d.vy = d.vy << 12;
    d.vz = d.vz << 12;
    *(SfPcVec *)(mi + 356) = d;
    c.vx = *(int32_t *)(*(uint8_t **)(gobj + 12) + 96) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 112);
    c.vy = *(int32_t *)(*(uint8_t **)(gobj + 12) + 100) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 116);
    c.vz = *(int32_t *)(*(uint8_t **)(gobj + 12) + 104) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 120);
    prev.vx = d.vx - c.vx;
    prev.vy = d.vy - c.vy;
    prev.vz = d.vz - c.vz;
    *(int32_t *)(mi + 112) += prev.vx;
    *(int32_t *)(mi + 116) += prev.vy;
    *(int32_t *)(mi + 120) += prev.vz;
}

/* iMovementGobjUpdateParentChildRotation: SF3 port (relocation-masked match).
 * Refreshes the frame node, converts its y-mirrored rotation matrix to YXZ angles
 * and stores the wrapped change against the previous angles (+128) at movement
 * +372, plus a correction of the angular velocity (+240). A frozen gobj only
 * refreshes the node. '-prev + cur' reproduces retail's load order. */
void iMovementGobjUpdateParentChildRotation(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfPrVec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfPrMat;
    extern uint8_t imovementGobjIsFrozen_r(uint8_t *gobj, uint8_t *mi) __asm__("imovementGobjIsFrozen");
    extern void EGSFrameUpdateNode_r(uint8_t *frame) __asm__("EGSFrameUpdateNode");
    extern void EGSGeometry_RotationMatrixToAngleYXZ_r(SfPrMat *m, SfPrVec *angle) __asm__("EGSGeometry_RotationMatrixToAngleYXZ");
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    SfPrVec c;
    SfPrVec d;
    SfPrVec prev;
    SfPrVec cur;
    SfPrMat m;
    uint8_t *frame;

    if (imovementGobjIsFrozen_r(gobj, mi)) {
        EGSFrameUpdateNode_r(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 12));
        return;
    }
    frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    prev = *(SfPrVec *)(mi + 128);
    EGSFrameUpdateNode_r(frame);
    m.m[0][0] = ((int16_t *)frame)[0];
    m.m[0][1] = -((int16_t *)frame)[1];
    m.m[0][2] = ((int16_t *)frame)[2];
    m.m[1][0] = -((int16_t *)frame)[3];
    m.m[1][1] = ((int16_t *)frame)[4];
    m.m[1][2] = -((int16_t *)frame)[5];
    m.m[2][0] = ((int16_t *)frame)[6];
    m.m[2][1] = -((int16_t *)frame)[7];
    m.m[2][2] = ((int16_t *)frame)[8];
    EGSGeometry_RotationMatrixToAngleYXZ_r(&m, &cur);
    d.vx = (-prev.vx + cur.vx) & 0xFFF;
    if (d.vx > 2048)
        d.vx -= 4096;
    d.vy = (-prev.vy + cur.vy) & 0xFFF;
    if (d.vy > 2048)
        d.vy -= 4096;
    d.vz = (-prev.vz + cur.vz) & 0xFFF;
    if (d.vz > 2048)
        d.vz -= 4096;
    d.vx = d.vx << 12;
    d.vy = d.vy << 12;
    d.vz = d.vz << 12;
    *(SfPrVec *)(mi + 372) = d;
    c.vx = *(int32_t *)(*(uint8_t **)(gobj + 12) + 224) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 240);
    c.vy = *(int32_t *)(*(uint8_t **)(gobj + 12) + 228) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 244);
    c.vz = *(int32_t *)(*(uint8_t **)(gobj + 12) + 232) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 248);
    prev.vx = d.vx - c.vx;
    prev.vy = d.vy - c.vy;
    prev.vz = d.vz - c.vz;
    *(int32_t *)(mi + 240) += prev.vx;
    *(int32_t *)(mi + 244) += prev.vy;
    *(int32_t *)(mi + 248) += prev.vz;
}

/* Adapted from SF1 MovementGobjUpdatePosition (demo_map_matches.c,
 * 7bfebaa). SF2 also reconciles the movement state with the frame
 * and supports axis-angle rotation. Only observed fields are named. */
void MovementGobjUpdatePosition(uint8_t *gobj, uint8_t translation, uint8_t rotation)
{
    typedef struct SfMvVec {
        int32_t vx, vy, vz, pad;
    } SfMvVec;
    typedef struct SfMvAxis {
        SfMvVec pos;
        SfMvVec delta;
        uint8_t pad20[32];
        SfMvVec nextPos;
        SfMvVec nextDelta;
        uint8_t pad60[32];
    } SfMvAxis;
    typedef struct SfMvState {
        SfMvAxis move;
        SfMvAxis turn;
    } SfMvState;
    extern const SfMvVec sfMvZero __asm__("D_8010A7BC");
    extern int32_t EGSFrameSetRotationYXZ(void *frame, void *reference, void *angles);
#define SF_MV (*(SfMvState **)(gobj + 12))
#define SF_FRAME (*(void **)(*(uint8_t **)(gobj + 8) + 12))
    SfMvState *mv = SF_MV;
    SfMvVec prev, actual, delta;
    SfMvVec pos;
    SfMvVec zero = sfMvZero;

    typedef struct {
        int16_t r[9], pad;
        int32_t x, y, z;
    } Mat;
    typedef struct {
        int16_t x, y, z, pad;
    } Angle;
    extern void EGSGeometry_RotationMatrixToAngleYXZ(Mat *, SfMvVec *);
    extern void EGSFrameSetRotationMatrix(void *, void *, Mat *);
    extern void clear(void *, int, int) __asm__("memset");
    extern void RotMatrixYXZ(Angle *, Mat *);
    extern void MatrixNormal_0(Mat *, Mat *);
    extern void MulMatrix0(Mat *, Mat *, Mat *);

    extern void EGSQuatFromAngleAxis(SfMvVec *, SfMvVec *);
    extern void EGSQuatToMatrixRot(SfMvVec *, Mat *);
    Mat mat;
    SfFrame *frame = SF_FRAME;
#define DIFFER(a, b) ((a).vx != (b).vx || (a).vy != (b).vy || (a).vz != (b).vz)
#define ATTACHED (*(int32_t *)((uint8_t *)SF_MV + 0x184))
#define RELATIVE                                                                                        \
    (ATTACHED ? 0                                                                                       \
              : (*(uint8_t **)((uint8_t *)frame + 32)                                                   \
                     ? *(SfFrame **)(*(uint8_t **)((uint8_t *)frame + 32) + 32)                         \
                     : 0))
#define READ_POS(p)                                                                                     \
    (p).vx = ((Mat *)frame)->x;                                                                         \
    (p).vy = ((Mat *)frame)->y;                                                                         \
    (p).vz = ((Mat *)frame)->z;                                                                         \
    (p).vy = -(p).vy
#define READ_ROT(m)                                                                                     \
    m.r[0] = ((Mat *)frame)->r[0];                                                                      \
    m.r[1] = -((Mat *)frame)->r[1];                                                                     \
    m.r[2] = ((Mat *)frame)->r[2];                                                                      \
    m.r[3] = -((Mat *)frame)->r[3];                                                                     \
    m.r[4] = ((Mat *)frame)->r[4];                                                                      \
    m.r[5] = -((Mat *)frame)->r[5];                                                                     \
    m.r[6] = ((Mat *)frame)->r[6];                                                                      \
    m.r[7] = -((Mat *)frame)->r[7];                                                                     \
    m.r[8] = ((Mat *)frame)->r[8]
    if (translation) {
        prev = mv->move.pos;
        READ_POS(actual);
        pos = mv->move.nextPos;
        delta = mv->move.nextDelta;
        mv->move.delta = delta;
        if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
            delta.vx /= 4096;
            delta.vy /= 4096;
            delta.vz /= 4096;
            pos.vx += delta.vx;
            pos.vy += delta.vy;
            pos.vz += delta.vz;
            mv->move.nextPos = pos;
        }
        if (DIFFER(pos, prev) || DIFFER(pos, actual)) {
            if (!ATTACHED || DIFFER(mv->move.nextDelta, *(SfMvVec *)((uint8_t *)mv + 0x164))) {
                EGSFrameSetPosition(frame, RELATIVE, (uint32_t *)&pos);
            } else {
                READ_POS(pos);
                mv->move.nextPos = pos;
            }
            mv->move.pos = pos;
        }
        mv->move.nextDelta = zero;
    }
    if (rotation)
        switch (*((uint8_t *)mv + 0x101)) {
        /* Apply Euler deltas, wrapping one turn at 4096. */
        case 3:
            prev = mv->turn.pos;
            pos = mv->turn.nextPos;
            delta = mv->turn.nextDelta;
            mv->turn.delta = delta;
            if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
                delta.vx /= 4096;
                delta.vy /= 4096;
                delta.vz /= 4096;
                pos.vx = (pos.vx + delta.vx) & 4095;
                if (pos.vx > 2048) {
                    pos.vx -= 4096;
                }
                pos.vy = (pos.vy + delta.vy) & 4095;
                if (pos.vy > 2048) {
                    pos.vy -= 4096;
                }
                pos.vz = (pos.vz + delta.vz) & 4095;
                if (pos.vz > 2048) {
                    pos.vz -= 4096;
                }
                mv->turn.nextPos = pos;
            }

            if (DIFFER(pos, prev) || ATTACHED) {
                if (!ATTACHED || DIFFER(mv->turn.nextDelta, *(SfMvVec *)((uint8_t *)mv + 0x174))) {
                    EGSFrameSetRotationYXZ(frame, RELATIVE, &pos);
                } else {

                    READ_ROT(mat);
                    EGSGeometry_RotationMatrixToAngleYXZ(&mat, &pos);
                    mv->turn.nextPos = pos;
                }
                mv->turn.pos = pos;
            }
            mv->turn.nextDelta = zero;
            break;
        /* Compose a rotation from the normalized delta and its length. */
        case 7: {
            Mat base, rot;
            Angle small, tmp;
            SfMvVec quat, axis, unit;
            register SfMvVec *q __asm__("$19");
            register SfMvVec *aa __asm__("$16");
            int32_t length;
            prev = mv->turn.pos;
            pos = mv->turn.nextPos;
            delta = mv->turn.nextDelta;
            mv->turn.delta = delta;
            if (delta.vx || delta.vy || delta.vz || DIFFER(prev, pos)) {
                if (!(DIFFER(prev, pos))) {
                    EGSFrameUpdateNode(frame);
                    READ_ROT(base);
                } else {
                    clear(&tmp, 0, 8);
                    tmp.x = pos.vx;
                    tmp.y = pos.vy;
                    tmp.z = pos.vz;
                    small = tmp;
                    RotMatrixYXZ(&small, &base);
                }
                length = (int32_t)EGSMath_VectorGetModulusAndNormalize((SfOffset4 *)&delta,
                                                                       (uint32_t *)&unit);
                q = &quat;
                aa = &axis;
                axis.vx = length / 4096;
                axis.vy = unit.vx;
                axis.vz = unit.vy;
                axis.pad = unit.vz;
                EGSQuatFromAngleAxis(aa, q);
                /* Preserve a block boundary so GCC recomputes the temporary
                 * matrix address after the conversion call. */
                __asm__("" : : "i"(&&compose));
                EGSQuatToMatrixRot(q, &rot);
            compose:
                MulMatrix0(&rot, &base, &base);
                MatrixNormal_0(&base, &base);
                EGSGeometry_RotationMatrixToAngleYXZ(&base, &pos);
                mv->turn.nextPos = pos;
                mv->turn.pos = pos;
                EGSFrameSetRotationMatrix(frame, 0, &base);
            }
            mv->turn.nextDelta = zero;
            break;
        }
        }
#undef SF_MV
#undef SF_FRAME
#undef ATTACHED
#undef RELATIVE
#undef DIFFER
#undef READ_ROT
#undef READ_POS
}

void MovementGobjUpdateVelocity(char *gobj, unsigned char a, unsigned char b)
{
    extern void iMovementGobjUpdateVelocity(char *, int, int);
    iMovementGobjUpdateVelocity(gobj, a, b);
    if (!a || !*(int *)(*(char **)(gobj + 12) + 0x160) || (*(unsigned char *)(*(char **)(gobj + 8) + 10) & 2))
        iMovementGobjUpdateMovement(gobj, a, b);
}

/* iMovementGobjUpdateVelocity: SYPHON.MAP name (prototype 0x80065A04; anchor delta 0x288C as
 * MovementGobjUpdateVelocity). Integrates nonzero linear/angular velocity into the position,
 * publishes both and clears the velocity. The zero vector is the shared .rodata constant at
 * 0x8010A7BC. Ported from the SF3 decomp; gate PASS. */
void iMovementGobjUpdateVelocity(uint8_t *gobj, uint8_t lin, uint8_t ang)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfUvVec;
    typedef struct { SfUvVec pos; SfUvVec vel; } SfUvState;

    uint8_t *mi = *(uint8_t **)(gobj + 12);
    SfUvState s;
    extern const SfUvVec D_8010A7BC;
    SfUvVec zero = D_8010A7BC;

    if (lin) {
        s = *(SfUvState *)(mi + 96);
        if (s.vel.vx != 0 || s.vel.vy != 0 || s.vel.vz != 0) {
            s.pos.vx += s.vel.vx;
            s.pos.vy += s.vel.vy;
            s.pos.vz += s.vel.vz;
            *(SfUvVec *)(mi + 96) = s.pos;
        }
        *(SfUvVec *)(mi + 32) = s.pos;
        *(SfUvVec *)(mi + 48) = s.vel;
        *(SfUvVec *)(mi + 112) = zero;
    }
    if (ang) {
        s = *(SfUvState *)(mi + 224);
        if (s.vel.vx != 0 || s.vel.vy != 0 || s.vel.vz != 0) {
            s.pos.vx += s.vel.vx;
            s.pos.vy += s.vel.vy;
            s.pos.vz += s.vel.vz;
            *(SfUvVec *)(mi + 224) = s.pos;
        }
        *(SfUvVec *)(mi + 160) = s.pos;
        *(SfUvVec *)(mi + 176) = s.vel;
        *(SfUvVec *)(mi + 240) = zero;
    }
}

void iMovementGobjUpdateMovement(uint8_t *object, uint8_t translate,
                                  uint8_t rotate)
{
    uint8_t *movement =
        (uint8_t *)(uintptr_t)*(SfAddress *)(object + 0x0c);
    if (translate) {
        uint32_t current_x = *(uint32_t *)(movement + 0x50);
        uint32_t x = *(uint32_t *)(movement + 0x60);
        uint32_t y = *(uint32_t *)(movement + 0x64);
        uint32_t z = *(uint32_t *)(movement + 0x68);
        *(uint32_t *)(movement + 0x50) = current_x + x;
        *(uint32_t *)(movement + 0x54) += y;
        *(uint32_t *)(movement + 0x58) += z;
    }
    if (rotate) {
        uint32_t current_x = *(uint32_t *)(movement + 0xd0);
        uint32_t x = *(uint32_t *)(movement + 0xe0);
        uint32_t y = *(uint32_t *)(movement + 0xe4);
        uint32_t z = *(uint32_t *)(movement + 0xe8);
        *(uint32_t *)(movement + 0xd0) = current_x + x;
        *(uint32_t *)(movement + 0xd4) += y;
        *(uint32_t *)(movement + 0xd8) += z;
    }
}
