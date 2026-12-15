#include "sf/recovered.h"

int32_t imovementGobjIsFrozen(const uint8_t *object, const uint8_t *movement)
{
    register const uint8_t *owner __asm__("$6") =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 8);
    const uint8_t *flags =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0x10);
    register int32_t frozen __asm__("$7") = 0;
    if ((*(const uint32_t *)(flags + 0x28) & 0x400000) &&
        ((owner[8] & 0x10) || !*(const SfAddress *)(object + 0x0c))) {
        frozen = 1;
    } else if (*(const uint32_t *)(movement + 0x104) & 0x100) {
        frozen = 1;
    }
    return frozen;
}

void iMovementGobjUpdateRotation(uint8_t *movement, uint8_t *data)
{
    extern void iMovementGobjUpdateParentChildRotation(uint8_t *);
    extern void MovementGobjUpdateVelocity(uint8_t *, int, int);
    extern void MovementGobjUpdatePosition(uint8_t *, int, int);
    extern void EGSFrameSetRotationYXZ(int, int, uint8_t *);
    uint8_t *parent = *(uint8_t **)(*(uint8_t **)(movement + 12) + 388);
    if (parent) {
        if (*(int *)(*(uint8_t **)(parent + 12) + 260) & 0x1000)
            iMovementGobjUpdateRotation(parent, *(uint8_t **)(parent + 12));
        iMovementGobjUpdateParentChildRotation(movement);
    }
    if (*(int *)(data + 260) & 0x800)
        return;
    if (!(unsigned char)imovementGobjIsFrozen(movement, data)) {
        MovementGobjUpdateVelocity(movement, 0, 1);
        MovementGobjUpdatePosition(movement, 0, 1);
        *(int *)(data + 260) |= 0x800;
    } else {
        MovementBasicInfoReset((uint32_t *)(data + 128), 0);
        EGSFrameSetRotationYXZ(*(int *)(*(uint8_t **)(movement + 8) + 12), 0, *(uint8_t **)(movement + 12) + 128);
        *(int *)(data + 260) &= ~0x800;
    }
}

/* SYPHON.MAP iMovementGobjUpdateCollisionAndTranslation: first updates a
 * riding object, then runs the collision update chosen by the movement mode
 * (or the plain velocity/position update) and marks the movement as done. */
void iMovementGobjUpdateCollisionAndTranslation(uint8_t *gobj, uint8_t *movement)
{
    extern void func_8006739C(uint8_t *gobj);
    extern void CollisionGobjBasicUpdate_LOS(uint8_t *gobj);
    extern void CollisionGobjBasicUpdate_PathHuman(uint8_t *gobj);
    extern void CollisionGobjBasicUpdate_Path(uint8_t *gobj);
    extern void CollisionGobjBasicUpdate_Floor(uint8_t *gobj);
    extern void CollisionGobjUpdate(uint8_t *gobj);
    extern void MovementGobjUpdateVelocity(uint8_t *gobj, int32_t a, int32_t b);
    extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b);
    int32_t kind;
    int32_t mode;
    uint8_t *rider;
    uint8_t *riderMovement;

    rider = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x184);
    if (rider != 0) {
        riderMovement = *(uint8_t **)(rider + 0xC);
        if (*(int32_t *)(riderMovement + 0x104) & 0x1000) {
            iMovementGobjUpdateCollisionAndTranslation(rider, riderMovement);
        }
        func_8006739C(gobj);
    }
    if (!(*(int32_t *)(movement + 0x104) & 0x400)) {
        mode = movement[0x102];
        if (!(imovementGobjIsFrozen(gobj, movement) & 0xFF)) {
            if (mode != 0) {
                if (*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x184) == 0) {
                    uint8_t *link = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0xC) + 0x20);
                    int32_t attached = 0;
                    if (link != 0) {
                        attached = *(int32_t *)(link + 0x20);
                    }
                    if (attached != 0) {
                        goto simple;
                    }
                }
                kind = mode & 0xFF;
                if (kind != 1) {
                    if (kind == 5) {
                        CollisionGobjBasicUpdate_LOS(gobj);
                    } else if ((uint32_t)(mode - 3) < 2U) {
                        if ((uint32_t)(gobj[0x26] - 1) < 2U) {
                            CollisionGobjBasicUpdate_PathHuman(gobj);
                        } else {
                            CollisionGobjBasicUpdate_Path(gobj);
                        }
                    } else {
                        CollisionGobjBasicUpdate_Floor(gobj);
                    }
                } else {
                    CollisionGobjUpdate(gobj);
                }
            } else {
simple:
                MovementGobjUpdateVelocity(gobj, 1, 0);
                MovementGobjUpdatePosition(gobj, 1, 0);
            }
            *(int32_t *)(movement + 0x104) |= 0x400;
        } else {
            MovementBasicInfoReset((uint32_t *)movement, 0);
            EGSFrameSetPosition(*(SfFrame **)(*(uint8_t **)(gobj + 8) + 0xC), 0,
                                *(const uint32_t **)(gobj + 0xC));
            *(int32_t *)(movement + 0x154) = 0;
            *(int32_t *)(movement + 0x104) &= ~0x400;
        }
    }
}

void iMovementUpdateLoop0(void)
{
    extern char *mMovementList;
    extern void BonesModUndo(char *);
    extern unsigned char gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag");
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (!gMultiPlayerFlagFar[0])
            BonesModUndo(gobj);
        gobj = next;
    }
}

void iMovementUpdateLoop0_0(void)
{
    extern char *mMovementList;
    extern void EdgeGobjUpdateAfterDisplay(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(movement + 0x160))
            EdgeGobjUpdateAfterDisplay(gobj);
        gobj = next;
    }
}

void iMovementUpdateLoop0_1(void)
{
    extern char *mMovementList;
    extern void EdgeGobjUpdateAfterDisplay(char *);
    extern char *mMovementList;
    extern void iMovementGobjUpdateCASAfterDisplay(uint8_t *, uint8_t *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(gobj + 0x10))
            iMovementGobjUpdateCASAfterDisplay((uint8_t *)gobj, (uint8_t *)movement);
        gobj = next;
    }
}

/* iMovementUpdateLoop0_2: SF3 port (relocation-masked match). For every movement
 * gobj with an edge-grab record (+344), sets record flag bit 0 (+64) when the gobj
 * lies in front of player 1's camera, and in multiplayer also player 2's. SF2
 * reaches the camera frames through gPlayerInfo +224 and +1596 (SF3: +248 and
 * +1676). The dot product lives in an addressable stack word as in retail. */
void iMovementUpdateLoop0_2(void)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfMlVec;
    extern char *mMovementList;
    extern uint8_t ***gPlayerWords[2] __asm__("gPlayerInfo");
    char *gobj = mMovementList;
    SfMlVec d;
    SfMlVec dir;
    SfMlVec cam;
    SfMlVec pos;
    int32_t dot;
    int32_t *dp = &dot;

    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *edge = *(char **)(movement + 0x158);
        char *next = *(char **)(movement + 0x18c);

        if (edge) {
            uint8_t *f;

            *(uint32_t *)(edge + 64) &= ~1;
            f = **gPlayerWords[56];
            cam.vx = *(int32_t *)(f + 20);
            cam.vy = *(int32_t *)(f + 24);
            cam.vz = *(int32_t *)(f + 28);
            cam.vy = -cam.vy;
            pos = *(SfMlVec *)movement;
            d.vx = pos.vx - cam.vx;
            d.vy = pos.vy - cam.vy;
            d.vz = pos.vz - cam.vz;
            dir.vx = *(int16_t *)(f + 4);
            dir.vy = *(int16_t *)(f + 10);
            dir.vz = *(int16_t *)(f + 16);
            dir.vy = -dir.vy;
            if ((dot = d.vx * dir.vx + d.vy * dir.vy + d.vz * dir.vz) > 0)
                *(uint32_t *)(edge + 64) |= 1;
            if (gMultiPlayerFlag) {
                f = **gPlayerWords[399];
                cam.vx = *(int32_t *)(f + 20);
                cam.vy = *(int32_t *)(f + 24);
                cam.vz = *(int32_t *)(f + 28);
                cam.vy = -cam.vy;
                pos = *(SfMlVec *)movement;
                d.vx = pos.vx - cam.vx;
                d.vy = pos.vy - cam.vy;
                d.vz = pos.vz - cam.vz;
                dir.vx = *(int16_t *)(f + 4);
                dir.vy = *(int16_t *)(f + 10);
                dir.vz = *(int16_t *)(f + 16);
                dir.vy = -dir.vy;
                if ((dot = d.vx * dir.vx + d.vy * dir.vy + d.vz * dir.vz) > 0)
                    *(uint32_t *)(edge + 64) |= 1;
            }
        }
        gobj = next;
    }
}

/* Called by MovementUpdateBeforeDisplay. Animates every gobj on the movement
 * list and finishes a climb-down once its orientation exceeds 0x400. */
void iMovementUpdateLoop1_0(void) {
    extern uint8_t *mMovementList;
    extern void iPlayerClimbDownResetOrientationCallback(uint8_t *);
    uint8_t *n;
    uint8_t *o;
    uint8_t *next;
    uint8_t *h;
    int32_t a;

    n = mMovementList;
    while (n != 0) {
        o = *(uint8_t **)(n + 0xC);
        next = *(uint8_t **)(o + 0x18C);
        EGSDisplayRequestAnimateHMD(*(SfDisplayHmdRequestView **)(n + 8));
        *(int32_t *)(o + 0x104) &= ~0x800;
        h = *(uint8_t **)(o + 0x158);
        if (h != 0 && (*(int32_t *)(h + 0x40) & 0x10)) {
            a = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(n + 8) + 0x24) + 0x72);
            if ((a < 0 ? -a : a) > 0x400) {
                iPlayerClimbDownResetOrientationCallback(n);
                *(int32_t *)(h + 0x40) &= ~0x10;
            }
        }
        n = next;
    }
}

void iMovementUpdateLoop1_001(void)
{
    extern char *mMovementList;
    extern void BonesModLengths(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        BonesModLengths(gobj);
        gobj = next;
    }
}

void iMovementUpdateLoop1_01(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateRotation(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        iMovementGobjUpdateRotation(gobj, movement);
        gobj = next;
    }
}

void iMovementUpdateLoop1_1(void)
{
    extern char *mMovementList;
    extern void EGSFrameUpdateHierarchy(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *frame = *(char **)(*(char **)(gobj + 8) + 12);
        char *next = *(char **)(*(char **)(gobj + 12) + 0x18c);
        if (*(int *)(frame + 0x20))
            EGSFrameUpdateHierarchy(frame);
        gobj = next;
    }
}

void iMovementUpdateLoop1_2(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateExtendedBodyInfo(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        iMovementGobjUpdateExtendedBodyInfo(gobj);
        *(unsigned int *)(movement + 0x104) &= ~0x400;
        gobj = next;
    }
}

void iMovementUpdateLoop2(void)
{
    extern char *mMovementList;
    extern void EGSFrameUpdateHierarchy(char *);
    extern char *mMovementList;
    extern void iMovementGobjUpdateExtendedBodyInfo(char *);
    extern char *mMovementList;
    extern void EdgeGobjUpdateBeforeCollision(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(movement + 0x160))
            EdgeGobjUpdateBeforeCollision(gobj);
        gobj = next;
    }
}

void iMovementUpdateLoop3_0(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCollisionAndTranslation(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(int *)(movement + 0x160) == 0 && *(unsigned char *)(movement + 0x102) != 5)
            iMovementGobjUpdateCollisionAndTranslation(gobj, movement);
        gobj = next;
    }
}

/* Between iMovementUpdateLoop3_0 and iMovementUpdateLoop3_1: when any
 * movement-list gobj uses mode 5, re-run collision and translation for those
 * gobjs with the friendly face lists reverted. */
void sf_movement_friendly_update_80068F28(void)
{
    extern uint8_t *mMovementList;
    extern void iMovementGobjUpdateCollisionAndTranslation(uint8_t *node, uint8_t *gobj);
    extern void FriendlyRevertPlayerAndCameraFaceListsAfterUse(void);
    extern void FriendlyPreparePlayerAndCameraFaceListsBeforeUse(int32_t mode);
    uint8_t *p;
    uint8_t *scan;
    uint8_t found;
    uint8_t *gobj;
    uint8_t *next;

    scan = mMovementList;
    found = 0;
    while (scan != 0 && !found) {
        scan = *(uint8_t **)(scan + 0xC);
        if (scan[0x102] == 5) {
            found = 1;
        }
        scan = *(uint8_t **)(scan + 0x18C);
    }
    if (found) {
        FriendlyRevertPlayerAndCameraFaceListsAfterUse();
        p = mMovementList;
        while (p != 0) {
            gobj = *(uint8_t **)(p + 0xC);
            next = *(uint8_t **)(gobj + 0x18C);
            if (*(int32_t *)(gobj + 0x160) == 0 && gobj[0x102] == 5) {
                iMovementGobjUpdateCollisionAndTranslation(p, gobj);
            }
            p = next;
        }
        FriendlyPreparePlayerAndCameraFaceListsBeforeUse(0);
    }
}

void iMovementUpdateLoop3_1(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCollisionAndTranslation(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(int *)(movement + 0x160))
            iMovementGobjUpdateCollisionAndTranslation(gobj, movement);
        gobj = next;
    }
}

void iMovementUpdateLoop3_2(void)
{
    extern uint8_t *mMovementList;
    extern int gGravFar[] __asm__("gPhysicsGravityAcceleration");
    extern void PhysicsGobjUpdate(uint8_t *);
    uint8_t *g = mMovementList;

    if (!g)
        return;
loop:
    {
        uint8_t *m = *(uint8_t **)(g + 12);
        uint8_t *next = *(uint8_t **)(m + 396);
        if (*(int *)(m + 388) == 0) {
            uint8_t *x = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(g + 8) + 12) + 32);
            int v = 0;
            if (x) {
                v = *(int *)(x + 32);
            }
            if (v) {
                goto skip;
            }
        }
        if (*(int *)(m + 348) == 0) {
            if (*(int *)(m + 260) & 0x200) {
                if (*(int *)(m + 352) == 0 || ((*(uint8_t **)(g + 8))[10] & 2)) {
                    *(int *)(*(uint8_t **)(g + 12) + 112) += gGravFar[0];
                    *(int *)(*(uint8_t **)(g + 12) + 116) += gGravFar[1];
                    *(int *)(*(uint8_t **)(g + 12) + 120) += gGravFar[2];
                }
            }
        } else {
            PhysicsGobjUpdate(g);
        }
    skip:
        g = next;
    }
    if (g)
        goto loop;
}

void iMovementUpdateLoop4(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCollisionLowestFrame(char *);
    extern void FriendlyGobjUpdateAfterCollision(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(movement + 0x160)) {
            SF_SCRATCHPAD_CALL(iMovementGobjUpdateCollisionLowestFrame(gobj));
            FriendlyGobjUpdateAfterCollision(gobj);
        }
        gobj = next;
    }
}

void iMovementUpdateLoop5(void)
{
    extern char *mMovementList;
    extern void iMovementGobjUpdateCASBeforeDisplay(char *, char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        if (*(char **)(gobj + 0x10))
            iMovementGobjUpdateCASBeforeDisplay(gobj, movement);
        gobj = next;
    }
}

void iMovementUpdateLoop7(void)
{
    extern uint8_t *mMovementList;
    extern void MovementRemoveGobj(uint8_t *);
    uint8_t *m = mMovementList;
    uint8_t *data;
    uint8_t *next;
    while (m) {
        data = *(uint8_t **)(m + 12);
        next = *(uint8_t **)(data + 396);
        if (data[259]) {
            if ((unsigned char)movementGobjIsStopMovingAndRotating(m) && !(unsigned char)imovementGobjIsFrozen(m, data))
                data[260]++;
            else
                data[260] = 0;
            if (data[260] >= data[259])
                MovementRemoveGobj(m);
        }
        m = next;
    }
}

void iMovementUpdateLoop8(void)
{
    extern char *mMovementList;
    extern void BonesModScalesAndAngles(char *);
    char *gobj = mMovementList;
    while (gobj) {
        char *movement = *(char **)(gobj + 12);
        char *next = *(char **)(movement + 0x18c);
        BonesModScalesAndAngles(gobj);
        gobj = next;
    }
}

void MovementUpdateBeforeDisplay(void)
{
    extern void iMovementUpdateLoop1_0(void);
    extern void iMovementUpdateLoop1_001(void);
    extern void iMovementUpdateLoop1_01(void);
    extern void iMovementUpdateLoop1_1(void);
    extern void iMovementUpdateLoop1_2(void);
    extern void iMovementUpdateLoop2(void);
    extern void iMovementUpdateLoop3_0(void);
    extern void iMovementUpdateLoop3_01(void);
    extern void iMovementUpdateLoop3_1(void);
    extern void iMovementUpdateLoop3_2(void);
    extern void iMovementUpdateLoop4(void);
    extern void iMovementUpdateLoop5(void);
    extern void iMovementUpdateLoop7(void);
    extern void iMovementUpdateLoop8(void);
    extern void AnimateProcess(int);
    iMovementUpdateLoop1_0();
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop1_001());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop1_01());
    AnimateProcess(1);
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop1_1());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop1_2());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop2());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop3_0());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop3_1());
    iMovementUpdateLoop4();
    iMovementUpdateLoop3_01();
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop3_2());
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop5());
    AnimateProcess(0);
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop7());
    SF_SCRATCHPAD_CALL_LAST(iMovementUpdateLoop8());
}

void MovementUpdateAfterDisplay_RightBeforeJoystickAndCamera(void)
{
    extern void iMovementUpdateLoop0(void);
    extern void iMovementProcessTeleportRequestList(void);
    extern void iMovementUpdateLoop0_0(void);
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop0());
    SF_SCRATCHPAD_CALL(iMovementProcessTeleportRequestList());
    SF_SCRATCHPAD_CALL_LAST(iMovementUpdateLoop0_0());
}

void MovementUpdateAfterDisplay_RightAfterJoystickAndCamera(void)
{
    extern void iMovementUpdateLoop0_1(void);
    extern void iMovementUpdateLoop0_2(void);
    SF_SCRATCHPAD_CALL(iMovementUpdateLoop0_1());
    SF_SCRATCHPAD_CALL_LAST(iMovementUpdateLoop0_2());
}

void MovementGobjRegisterCharacterMovement(uint8_t *movement, int *velocity, int mode)
{
    struct vec4 { int x, y, z, w; };
    struct character { int a, b; struct vec4 velocity; int pad[4]; struct vec4 last; int mode; int previous; };
    struct character *c;
    if (movement && (movement = *(uint8_t **)(movement + 12)) && (movement = *(uint8_t **)(movement + 344))) {
        c = (struct character *)movement;
        if (!velocity) {
            c->velocity.x = 0;
            c->velocity.y = 0;
            c->velocity.z = 0;
        } else {
            c->velocity = *(struct vec4 *)velocity;
        }
        if (c->velocity.x || c->velocity.y || c->velocity.z)
            c->last = c->velocity;
        else
            mode = 6;
        c->previous = c->mode;
        c->mode = mode;
    }
}

void MovementGobjRegisterCharacterFacing(const uint8_t *object,
                                           const SfOffset4 *direction)
{
    register const SfOffset4 *source __asm__("$7") = direction;
    if (object) {
        register const uint8_t *movement __asm__("$4") =
            (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x0c);
        if (movement) {
            register uint8_t *facing __asm__("$6") =
                (uint8_t *)(uintptr_t)*(const SfAddress *)(movement + 0x158);
            if (facing) {
                *(SfOffset4 *)(facing + 0x18) = *source;
                if (*(uint32_t *)(facing + 0x1c)) {
                    *(uint32_t *)(facing + 0x1c) = 0;
                    GTEMath_VectorNormal((uint32_t *)(facing + 0x18),
                                         (uint32_t *)(facing + 0x18));
                }
            }
        }
    }
}

void iMovementGobjResetCAS_Rotation(int gobj, char *cas)
{
    typedef struct {
        uint32_t pad0 : 2;
        uint32_t b2 : 1;
        uint32_t b3 : 1;
        uint32_t b4 : 1;
        uint32_t b5 : 1;
        uint32_t b6 : 1;
        uint32_t b7 : 1;
    } CasResetFlags;
    CasResetFlags *flags = (CasResetFlags *)(cas + 64);

    *(int32_t *)(cas + 56) = 6;
    *(int32_t *)(cas + 60) = 6;
    *(uint32_t *)(cas + 368) = 0x80000001;
    *(int32_t *)(cas + 8) = 0;
    *(int32_t *)(cas + 12) = 0;
    *(int32_t *)(cas + 16) = 0;
    *(int32_t *)(cas + 24) = 0;
    *(int32_t *)(cas + 28) = 0;
    *(int32_t *)(cas + 32) = 0;
    *(int32_t *)(cas + 40) = 0;
    *(int32_t *)(cas + 44) = 0;
    *(int32_t *)(cas + 48) = 0;
    *(int32_t *)(cas + 236) = 0;
    *(int32_t *)(cas + 240) = 0;
    *(int32_t *)(cas + 260) = 0;
    *(int32_t *)(cas + 264) = 0;
    *(int32_t *)(cas + 268) = 0;
    flags->b2 = 0;
    flags->b3 = 0;
    flags->b4 = 0;
    flags->b5 = 0;
    flags->b6 = 1;
    flags->b7 = 1;
}

void iMovementGobjResetCAS_PositionAndRotation(int gobj, char *cas)
{
    extern void iMovementGobjResetCAS_Rotation(int, char *);
    *(int *)(cas + 0x40) |= 1;
    iMovementGobjResetCAS_Rotation(gobj, cas);
}

void iMovementGobjResetCASForTeleport(char *gobj)
{
    extern void iMovementGobjResetCAS_PositionAndRotation(char *, char *);
    char *cas = *(char **)(gobj + 12);
    if (cas) {
        cas = *(char **)(cas + 0x158);
        if (cas)
            iMovementGobjResetCAS_PositionAndRotation(gobj, cas);
    }
}

/* MovementGobjResetCAS: SYPHON.MAP name. Resets the CAS state of a movement game object: stores the two animation ids,
 * clears flag 2, zeroes the motion/rotation accumulators, sets the 4096 (1.0) scale, the full colour and the visible flag,
 * then resets position and rotation. Arguments a..c are unused. Ported from the SF3 match; field names are authored. */
void MovementGobjResetCAS(uint8_t *gobj_p, int a, int b, int c, int anim0, int anim1)
{
    typedef struct {
        int32_t anim0;
        int32_t anim1;
        uint8_t pad8[56];
        uint32_t flags;
        uint8_t pad68[336];
        uint8_t r, g, b;
        uint8_t visible;
    } CasState;

    typedef struct {
        uint8_t pad0[344];
        CasState *cas;
    } MoveInfo;

    typedef struct {
        uint8_t pad0[12];
        MoveInfo *info;
    } MoveGobj;

    #define CAS_W(mi, o) (*(int32_t *)((uint8_t *)(mi)->cas + (o)))

    extern void iMovementGobjResetCAS_PositionAndRotation_l(MoveGobj *gobj, CasState *cas) __asm__("iMovementGobjResetCAS_PositionAndRotation");
#define gobj ((MoveGobj *)gobj_p)
    MoveInfo *mi = gobj->info;

    if (mi->cas == 0)
        return;
    mi->cas->anim0 = anim0;
    mi->cas->anim1 = anim1;
    mi->cas->flags &= ~2;
    CAS_W(mi, 68) = 0;
    CAS_W(mi, 72) = 0;
    CAS_W(mi, 76) = 0;
    CAS_W(mi, 84) = 0;
    CAS_W(mi, 88) = 0;
    CAS_W(mi, 92) = 0;
    CAS_W(mi, 100) = 0;
    CAS_W(mi, 104) = 0;
    CAS_W(mi, 108) = 0;
    CAS_W(mi, 112) = 0;
    CAS_W(mi, 120) = 0;
    CAS_W(mi, 124) = 0;
    CAS_W(mi, 128) = 0;
    CAS_W(mi, 136) = 0;
    CAS_W(mi, 140) = 4096;
    CAS_W(mi, 144) = 0;
    CAS_W(mi, 152) = 0;
    CAS_W(mi, 156) = 0;
    CAS_W(mi, 160) = 0;
    CAS_W(mi, 168) = 0;
    CAS_W(mi, 172) = 0;
    CAS_W(mi, 176) = 0;
    CAS_W(mi, 184) = 0;
    CAS_W(mi, 188) = 0;
    CAS_W(mi, 192) = 0;
    CAS_W(mi, 200) = 0;
    CAS_W(mi, 204) = 0;
    CAS_W(mi, 208) = 0;
    CAS_W(mi, 216) = 0;
    CAS_W(mi, 220) = 0;
    CAS_W(mi, 224) = 0;
    CAS_W(mi, 232) = 0;
    CAS_W(mi, 244) = 0;
    CAS_W(mi, 248) = 0;
    CAS_W(mi, 252) = 0;
    CAS_W(mi, 304) = 0;
    CAS_W(mi, 308) = 0;
    CAS_W(mi, 312) = 0;
    CAS_W(mi, 320) = 0;
    CAS_W(mi, 324) = 0;
    CAS_W(mi, 328) = 0;
    CAS_W(mi, 336) = 0;
    CAS_W(mi, 340) = 0;
    CAS_W(mi, 344) = 0;
    CAS_W(mi, 352) = 0;
    CAS_W(mi, 356) = 0;
    CAS_W(mi, 360) = 0;
    mi->cas->r = mi->cas->g = mi->cas->b = 255;
    mi->cas->visible = 1;
    iMovementGobjResetCAS_PositionAndRotation_l(gobj, mi->cas);
#undef gobj
#undef CAS_W
}

/* MovementGobjInitCAS: SYPHON.MAP name. Allocates the 416-byte CAS state of a movement game object (+344 of its
 * movement info) on first use, resets it through MovementGobjResetCAS and clears its five request bytes. Returns 0
 * when the object has no movement info or the allocation fails. Ported from the SF3 match; field names are authored. */
int MovementGobjInitCAS(uint8_t *gobj_p, int a, int b, int c, int d, int e, uint8_t f)
{
    typedef struct {
        uint8_t pad0[408];
        uint8_t request[5];
    } CasState;
    typedef struct {
        uint8_t pad0[344];
        CasState *cas;
    } MoveInfo;
    typedef struct {
        uint8_t pad0[12];
        MoveInfo *info;
    } MoveGobj;
    extern void MovementGobjResetCAS(uint8_t *gobj, int a, int b, int c, int d, int e, uint8_t f);
#define GOBJ ((MoveGobj *)gobj_p)
    MoveInfo *mi;
    CasState **cas;

    if (GOBJ == 0)
        return 0;
    mi = GOBJ->info;
    if (mi == 0)
        return 0;
    cas = &mi->cas;
    if (*cas == 0) {
        *cas = (CasState *)EGSMemMalloc(416);
        if (*cas == 0)
            return 0;
    }
    MovementGobjResetCAS(gobj_p, a, b, c, d, e, f);
    (*cas)->request[0] = 0;
    (*cas)->request[1] = 0;
    (*cas)->request[2] = 0;
    (*cas)->request[3] = 0;
    (*cas)->request[4] = 0;
    return 1;
#undef GOBJ
}

int32_t iMovementGobjShouldExitCrawl(uint8_t *gobj, uint8_t *movement)
{
    typedef struct {
        int32_t x, y, z, pad;
    } Point;
    typedef struct {
        int32_t count;
        Point points[5];
    } Face;
    typedef struct {
        uint8_t pad_00[4];
        uint8_t *next;
        uint8_t pad_08[14];
        int16_t normalY;
        uint8_t pad_18[4];
        int32_t count;
        const int16_t *volatile points[4];
    } FaceNode;
    extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongY(void *, void *, void *);
    struct {
        Point origin;
        Face face;
        int32_t gap, height, tail[5];
    } scratch;
    register const uint8_t *object __asm__("$7") = gobj;
    register uintptr_t flags __asm__("$5");
    register uint32_t tag __asm__("$2");
    register int32_t bit __asm__("$4");
    register int32_t flagWord __asm__("$2");
    register uint32_t mask __asm__("$3");
    register FaceNode *node __asm__("$16");
    register Point *vertices __asm__("$17");
#define READ_PTR(ptr, off) (*(uint8_t **)((ptr) + (off)))
    (void)movement;
    __asm__ ("" : "=r"(object) : "0"(object));
    flags = *(uintptr_t *)(object + 16);
    tag = flags & 3;
    bit = 36;
    if (tag) {
        __asm__ ("" : "=r"(tag) : "0"(tag));
        bit = tag * 8 + 36;
        flags &= ~3u;
    }
    flagWord = bit >> 5;
    bit &= 31;
    __asm__ ("" : "=r"(flagWord), "=r"(bit) : "0"(flagWord), "1"(bit));
    mask = 1;
    __asm__ ("" : "=r"(mask) : "0"(mask));
    if (!(((const uint32_t *)flags)[flagWord] & (mask << bit)))
        return 0;
    scratch.origin = *(Point *)READ_PTR(object, 12);
    __asm__ ("" : : : "memory");
    node = (FaceNode *)READ_PTR(READ_PTR(object, 8), 40);
    if (node) {
        vertices = scratch.face.points;
        do {
            register int32_t normalY __asm__("$14") = node->normalY;
            register int32_t count __asm__("$6");
            register const int16_t *volatile *points __asm__("$7");
            register uint32_t accepted __asm__("$3") = 0;
            register uint32_t ok __asm__("$2");
            int32_t originY;
            int16_t firstY;
            int32_t firstBelow;
            if ((uint32_t)(normalY + 2047) < 4095)
                goto next_face;
            firstY = node->points[0][1];
            originY = scratch.origin.y;
            count = node->count;
            firstBelow = firstY < originY;
            __asm__ ("" : "=r"(firstBelow), "=r"(accepted) : "0"(firstBelow), "1"(accepted) : "$7");
            points = node->points;
            if (!firstBelow || node->points[1][1] >= originY || node->points[2][1] >= originY)
                goto accept_face;
            if (count != 4) {
                ok = (uint8_t)accepted;
                goto test_face;
            }
            {
                register int32_t fourthY __asm__("$2") = node->points[3][1];
                __asm__ ("" : "=r"(fourthY) : "0"(fourthY));
                if (fourthY < originY) {
                    ok = (uint8_t)accepted;
                    goto test_face;
                }
            }
accept_face:
            accepted = 1;
            __asm__ ("" : "=r"(accepted) : "0"(accepted));
            ok = (uint8_t)accepted;
test_face:
            __asm__ ("" : "=r"(ok) : "0"(ok));
            if (!ok)
                goto next_face;
            scratch.face.count = count;
            __asm__ ("" : : : "memory");
            {
                register int32_t i __asm__("$5") = 0;
                register const int16_t *volatile *src __asm__("$4");
                register Point *vertex __asm__("$3");
                if (count <= 0)
                    goto polygon;
                __asm__ ("" : "=r"(i) : "0"(i));
                src = points;
                vertex = vertices;
                do {
                    __asm__ ("" : "=r"(vertex), "=r"(src) : "0"(vertex), "1"(src));
                    vertex->x = (*src)[0];
                    vertex->y = (*src)[1];
                    vertex->z = (*src)[2];
                    ++src;
                    ++vertex;
                } while (++i < count);
            }
polygon:
            {
                register int32_t i __asm__("$9") = 0;
                register Point *origin __asm__("$12") = &scratch.origin;
                register int32_t n __asm__("$11") = scratch.face.count;
                register Point *first __asm__("$13") = scratch.face.points;
                register Point *vertex __asm__("$10");
                register int32_t tolerance __asm__("$15");
                __asm__ ("" : "=r"(i), "=r"(origin), "=r"(n), "=r"(first)
                            : "0"(i), "1"(origin), "2"(n), "3"(first) : "$15");
                tolerance = 20;
                if (n <= 0)
                    goto inside;
                __asm__ ("" : "=r"(tolerance) : "0"(tolerance));
                vertex = first;
                do {
                    register int32_t near __asm__("$4");
                    register Point *next __asm__("$4");
                    register int32_t x __asm__("$5");
                    register int32_t z __asm__("$6");
                    register int32_t dz __asm__("$7"), dx __asm__("$3"), side __asm__("$2");
                    register int32_t sideX __asm__("$8"), sideZ __asm__("$25");
                    register int32_t nextAxis __asm__("$3"), pointAxis __asm__("$2");
                    __asm__ ("" : "=r"(i) : "0"(i));
                    near = i + 1;
                    if (near == n) {
                        near = 0;
                        __asm__ ("" : "=r"(near) : "0"(near));
                    }
                    next = (Point *)((uintptr_t)(near * sizeof(Point)) + (uintptr_t)first);
                    __asm__ ("" : "=r"(next) : "0"(next));
                    x = vertex->x;
                    z = vertex->z;
                    __asm__ ("" : "=r"(x), "=r"(z) : "0"(x), "1"(z));
                    nextAxis = next->z;
                    pointAxis = origin->x;
                    __asm__ ("" : "=r"(nextAxis), "=r"(pointAxis) : "0"(nextAxis), "1"(pointAxis));
                    dz = z - nextAxis;
                    pointAxis -= x;
                    __asm__ ("" : "=r"(dz), "=r"(pointAxis) : "0"(dz), "1"(pointAxis));
                    sideX = dz * pointAxis;
                    nextAxis = next->x;
                    pointAxis = origin->z;
                    __asm__ ("" : "=r"(sideX), "=r"(nextAxis), "=r"(pointAxis)
                                : "0"(sideX), "1"(nextAxis), "2"(pointAxis));
                    dx = nextAxis - x;
                    pointAxis -= z;
                    sideZ = dx * pointAxis;
                    __asm__ ("" : "=r"(sideZ) : "0"(sideZ));
                    side = sideX + sideZ;
                    if (normalY < 0)
                        side = -side;
                    if (side > 0) {
                        register int32_t a __asm__("$4") = dz * dz;
                        register int32_t b __asm__("$7");
                        register int32_t sideSquared __asm__("$3");
                        __asm__ ("" : "=r"(a) : "0"(a));
                        b = dx * dx;
                        __asm__ ("" : "=r"(b) : "0"(b));
                        sideSquared = side * side;
                        __asm__ ("" : "=r"(sideSquared) : "0"(sideSquared));
                        side = a + b;
                        __asm__ ("" : "=r"(side) : "0"(side));
                        b = tolerance * side;
                        __asm__ ("" : "=r"(b) : "0"(b));
                        side = b < sideSquared;
                        __asm__ ("" : "=r"(side) : "0"(side));
                        if (side) {
                            accepted = 0;
                            goto checked;
                        }
                    }
                    __asm__ ("" : "=r"(i), "=r"(vertex) : "0"(i), "1"(vertex));
                    ++i;
                    ++vertex;
                } while (i < n);
inside:
                accepted = 1;
            }
checked:
            __asm__ ("" : "=r"(accepted) : "0"(accepted));
            ok = (uint8_t)accepted;
            __asm__ ("" : "=r"(ok) : "0"(ok));
            if (ok &&
                EGSGeometryINT_PointProjectOnFacePlaneAlongY(&scratch.origin, &scratch.face, &scratch.height) &&
                (uint32_t)(scratch.height - scratch.origin.y) < 161)
                return 0;
next_face:
            node = (FaceNode *)node->next;
        } while (node);
    }
#undef READ_PTR
    return 1;
}

/* Keep the inline helper on the declaration line for the single-function extractor.
 * Only the post-freeze test needs the mask base live across pointer alignment. */
static inline int32_t hasBit(void *ptr, int32_t idx, int early) { uint32_t *bits = (uint32_t *)ptr; int32_t index = idx; uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask, one; if (early) { one = 1; __asm__ ("" : : "r"(one)); } if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = index >> 5; mask = (early ? one : 1u) << (index & 0x1f); return (bits[word] & mask) != 0; } void iMovementGobjUpdateCASAfterDisplay(uint8_t *obj, uint8_t *move)
{
    typedef struct {
        int v[4];
    } Vec;
    extern uint8_t *D_8012A574, *D_8012AAD0;
    extern uint8_t D_8011F658;
    extern int16_t particleTaserState;
    extern void PlayerResetWeaponMode(void);
    extern int PlayerCleanupBeforeNastiness(char *);
    extern void LevelGameOverMsg(void);
    extern void CASRequestAction(int, int);
    extern int32_t FriendlyGobjEdgeProcess(uint8_t *, int32_t, uint8_t);
    extern int32_t iMovementGobjShouldExitCrawl(uint8_t *, uint8_t *);
    extern char *ParticleFire(int, int *, int, int, int, int, int);
#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define STATE P(obj, 16)
#define FLAGS W(P(obj, 12), 340)
#define ACTION(a) CASRequestAction(H(obj, 2), a)
#define BIT(n) hasBit(STATE, n, 0)
    Vec pos;
    uint8_t *cas;
    uint8_t player;
    if (obj[38] != 1 && obj[38] != 2)
        return;
    cas = P(move, 344);
    player = obj == D_8012A574 ? 1 : obj == D_8012AAD0;
    if ((FLAGS & 512) && (player || H(P(obj, 24), 8) <= 0)) {
        ACTION(21);
        FLAGS &= ~512;
    } else if ((FLAGS & 256) && (player || H(P(obj, 24), 8) <= 0)) {
        ACTION(20);
        if (!player)
            return;
        PlayerCleanupBeforeNastiness((char *)obj);
        LevelGameOverMsg();
    } else if (player && ((FLAGS & 128) || BIT(23) || BIT(12) || STATE[12] == 4) && !(FLAGS & 2) &&
               (!BIT(16) || W(move, 36) <= -94662) && W(move, 36) <= 42072 && STATE[12] != 8 && !BIT(36) &&
               W(P(P(obj, 32), 220), 8) != 6 &&
               ((cas && (W(cas, 64) & 8) && BIT(1)) ||
                ((uint8_t)FriendlyGobjEdgeProcess(obj, 5, 0) && (FLAGS & 0x6000) == 0x6000)) &&
               (uint8_t)FriendlyGobjEdgeProcess(obj, 5, 1)) {
        ACTION(29);
    } else {
        if (W(P(obj, 12), 36) < -13087 && ((FLAGS & 128) || BIT(23) || (FLAGS & 0x20000)) && !BIT(12) &&
            STATE[12] != 8) {
            if (player) {
                if (!D_8011F658) {
                    int limit = H(P(obj, 12), 266) - 192;
                    if (W(P(obj, 32), 204) == 18 && particleTaserState)
                        EGSDisplayQueueInterrupt((SfAddress)PlayerResetWeaponMode, 1, 0);
                    if (H(P(obj, 12), 262) >= limit && !(uint8_t)imovementGobjIsFrozen(obj, move) &&
                        !hasBit(STATE, 1, 1) && !(FLAGS & 0x20000) && !BIT(34) && !BIT(36) &&
                        STATE[12] != 5)
                        ACTION(107);
                    else {
                        ACTION(51);
                        if ((uint8_t)iMovementGobjShouldExitCrawl(obj, move))
                            ACTION(124);
                    }
                }
            } else
                ACTION(51);
        }
        if ((BIT(15) || BIT(34)) && STATE[12] != 12) {
            if (FLAGS & 1024)
                ACTION(34);
            else if (FLAGS & 0x40000) {
                if (!BIT(34))
                    ACTION(63);
                else {
                    ACTION(34);
                    if (H(P(obj, 24), 8) != -1) {
                        pos = *(Vec *)P(obj, 12);
                        pos.v[1] -= 96;
                        ParticleFire(-1, pos.v, 1024, 0x505a64, 0, 0, 10);
                        ParticleFire(-1, pos.v, 512, 0x20303c, 0, 0, 6);
                    }
                }
            }
        }
    }
    if (player && STATE[12] == 2 && (BIT(2) || BIT(3)) && W(P(P(obj, 32), 220), 8) != 6 &&
        (uint8_t)FriendlyGobjEdgeProcess(obj, 2, 1))
        ACTION(94);
#undef BIT
#undef ACTION
#undef FLAGS
#undef STATE
#undef H
#undef W
#undef P
}

/* iMovementGobjUpdateCASBeforeDisplay: CAS pre-display update: for the player, aims the CAS vector at the grab edge; turns the object, runs its sub-update, maintains CAS flag bits 0x8/0x20 and requests a shadow draw. */
extern uint8_t *D_8012A574; extern uint8_t *D_8012AAD0; extern int32_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj); extern void iMovementGobjTurn(uint8_t *gobj); extern void D_8006B414(uint8_t *gobj); extern void ShadowRequestDraw(uint8_t *gobj); void iMovementGobjUpdateCASBeforeDisplay(uint8_t *gobj, uint8_t *other)
{
    #define BIT_TEST(ptr, idx) ({ \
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
    uint8_t *cas = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158);
    uint8_t isPlayer;
    uint8_t *st;
    int32_t *edge;
    uint32_t flags;
    int32_t unused[18];

    isPlayer = gobj == D_8012A574 ? 1 : gobj == D_8012AAD0;
    if (gobj[0x26] != 1 && gobj[0x26] != 2)
        return;
    if (isPlayer) {
        st = *(uint8_t **)(gobj + 0x10);
        if ((BIT_TEST(st, 12) || st[0xC] == 4) && BIT_TEST(st, 1) && gobj && *(uint8_t **)(gobj + 0xC) &&
            *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) && (BIT_TEST(st, 12) || st[0xC] == 4)) {
            edge = EdgeGobjGetUpdatedGrabEdge(gobj);
            *(int32_t *)(cas + 0x18) = -edge[8];
            *(int32_t *)(cas + 0x1C) = -edge[9];
            *(int32_t *)(cas + 0x20) = -edge[10];
        }
    }
    iMovementGobjTurn(gobj);
    D_8006B414(gobj);
    if (BIT_TEST(*(uint8_t **)(gobj + 0x10), 12)) {
        if (!(*(uint32_t *)(cas + 0x40) & 8))
            *(uint32_t *)(cas + 0x40) |= 8;
    } else if (*(uint32_t *)(cas + 0x40) & 8) {
        if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 2) ||
            (*(uint8_t **)(other + 0x160) && **(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) == 1))
            *(uint32_t *)(cas + 0x40) &= ~8;
    }
    flags = *(uint32_t *)(cas + 0x40);
    if (flags & 0x20) if (!(flags & 0x10)) {
        if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xC) + 0x154) & 2) || (*(uint8_t **)(gobj + 0x10))[0xC] == 8)
            *(uint32_t *)(cas + 0x40) = flags & ~0x20;
    }
    if (!gMultiPlayerFlag && (isPlayer || !(*(uint32_t *)(cas + 0x40) & 8)) && (*(uint32_t *)(cas + 0x40) & 2))
        ShadowRequestDraw(gobj);
#undef BIT_TEST
}

void MovementGobjTeleport(uint8_t *gobj, int *position)
{
    struct vec4 { int x, y, z, w; };
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void CobjForceExitFromHotboxesInActiveSectors(uint8_t *);
    extern void MovementGobjReset(uint8_t *, int *);
    extern void iMovementGobjResetCASForTeleport(uint8_t *, int *);
    extern void JoystickGobjPrepareTeleport(uint8_t *);
    extern void MovementGobjRegisterCharacterMovement(uint8_t *, struct vec4 *, int);
    struct vec4 v;
    struct vec4 *p;
    short *m;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj)
        CobjForceExitFromHotboxesInActiveSectors(gobj);
    MovementGobjReset(gobj, position);
    iMovementGobjResetCASForTeleport(gobj, position);
    JoystickGobjPrepareTeleport(gobj);
    if (*(uint8_t **)(gobj + 12) && *(int *)(*(uint8_t **)(gobj + 12) + 344)
        && gobj != gPlayerInfo[0].gobj && gobj != gPlayerInfo[1].gobj) {
        m = *(short **)(*(uint8_t **)(gobj + 8) + 12);
        p = &v;
        v.x = m[2];
        v.y = m[5];
        v.z = m[8];
        v.y = -v.y;
        MovementGobjRegisterCharacterMovement(gobj, p, 6);
        MovementGobjRegisterCharacterFacing(gobj, p);
    }
}

void MovementGobjRequestTeleport(int gobj, int *request)
{
    struct request60 { int w[15]; };
    extern unsigned int mMovementTeleportRequestCount;
    extern struct request60 mMovementTeleportRequestList[];
    unsigned int count = mMovementTeleportRequestCount;
    if (count < 4) {
        request[0] = gobj;
        mMovementTeleportRequestList[count] = *(struct request60 *)request;
        mMovementTeleportRequestCount++;
    }
}

void iMovementProcessTeleportRequestList(void)
{
    struct request { int gobj; char pad[56]; };
    extern int mMovementTeleportRequestCount;
    extern struct request mMovementTeleportRequestList[];
    extern void MovementGobjTeleport(int, struct request *);
    int i;
    for (i = 0; i < mMovementTeleportRequestCount; i++)
        MovementGobjTeleport(mMovementTeleportRequestList[i].gobj, &mMovementTeleportRequestList[i]);
    mMovementTeleportRequestCount = 0;
}

void movementExecuteResetFunction_ByMatrix(void (*reset)(char *, void *), char *gobj, int *matrix)
{
    struct matrix32 { int w[8]; };
    struct reset_info { int unknown; int zero; struct matrix32 matrix; unsigned int flags; int pad[4]; } info;
    info.zero = 0;
    if (matrix)
        info.matrix = *(struct matrix32 *)matrix;
    info.flags = (info.flags & ~1) | (matrix != 0);
    reset(gobj, &info);
}

void movementExecuteResetFunction_ByRotation(void (*reset)(char *, void *), char *gobj, int *position, int *rotation)
{
    struct vec4 { int w[4]; };
    struct reset_info { int unknown; int mode; struct vec4 position; struct vec4 rotation; unsigned int has_position : 1; unsigned int has_rotation : 1; int pad[4]; } info;
    info.mode = 2;
    if (position)
        info.position = *(struct vec4 *)position;
    if (rotation)
        info.rotation = *(struct vec4 *)rotation;
    info.has_position = position != 0;
    info.has_rotation = rotation != 0;
    reset(gobj, &info);
}

void movementExecuteResetFunction_ByDirection(void (*reset)(char *, void *), char *gobj, int *position, int *direction, int speed)
{
    struct vec4 { int w[4]; };
    struct reset_info { int unknown; int mode; struct vec4 position; struct vec4 direction; int speed; unsigned int has_position : 1; unsigned int has_direction : 1; int pad[4]; } info;
    info.mode = 3;
    if (position)
        info.position = *(struct vec4 *)position;
    if (direction)
        info.direction = *(struct vec4 *)direction;
    info.speed = speed;
    info.has_position = position != 0;
    info.has_direction = direction != 0;
    reset(gobj, &info);
}

void movementExecuteResetFunction_ByXZLookAtPoint(void (*reset)(char *, void *), char *gobj, int *position, int *point, int speed)
{
    struct vec4 { int w[4]; };
    struct reset_info { int unknown; int mode; struct vec4 position; struct vec4 point; int speed; unsigned int xz_only : 8; unsigned int has_position : 1; unsigned int has_point : 1; int pad[4]; } info;
    info.mode = 4;
    if (position)
        info.position = *(struct vec4 *)position;
    if (point)
        info.point = *(struct vec4 *)point;
    info.speed = speed;
    info.has_position = position != 0;
    info.has_point = point != 0;
    info.xz_only = 1;
    reset(gobj, &info);
}

void movementExecuteResetFunction_ByXZLookAtGobj(void (*reset)(char *, void *), char *gobj, int *position, uint8_t *target, int speed)
{
    struct vec4 { int x, y, z, w; };
    struct reset_info { int unknown; int mode; struct vec4 position; struct vec4 point; int speed; unsigned int xz_only : 8; unsigned int has_position : 1; unsigned int has_point : 1; int pad[4]; } info;
    info.mode = 4;
    if (position)
        info.position = *(struct vec4 *)position;
    if (target) {
        int *frame = *(int **)(*(uint8_t **)(target + 8) + 12);
        info.point.x = frame[5];
        info.point.y = frame[6];
        info.point.z = frame[7];
        info.point.y = -info.point.y;
    }
    info.speed = speed;
    info.has_position = position != 0;
    info.has_point = target != 0;
    info.xz_only = 1;
    reset(gobj, &info);
}

/* iMovementCharacterRelative: for a player gobj (gPlayerInfo / player 2) with a control record (+0x0C) and stick record (+0x158): copies the stick vector (+0x08); a zero vector requests action 32 (stop) when the movement type byte is 8. In move modes 6/9/10, forward input (z > 0) requests 27 (plus 123 when type bit 37 is set) unless type bit 21 is set or the forward edge test (FriendlyGobjEdgeProcess 21) fails without bit 37; backward input requests 69 unless bit 22 is set. Otherwise, with movement type 8, sideways input requests 30 / 31 after the edge tests 14 / 13, or 32 when they fail. Fresh C; tagged bit-array tests as a statement-expression macro; the stick record pointer is re-read after its null test */
void iMovementCharacterRelative(int16_t id)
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
    typedef struct { int32_t x, y, z, pad; } SfRelVec;
    extern uint8_t **sfRelGobjs __asm__("gGobjArray");
    extern uint8_t *sfRelPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfRelPlayer2 __asm__("sf_gPlayer2Info");
    extern uint8_t sfEdge(uint8_t *gobj, int32_t dir, int32_t flag) __asm__("FriendlyGobjEdgeProcess");
    extern void sfAction(int16_t id, int32_t action) __asm__("CASRequestAction");
    uint8_t *gobj = sfRelGobjs[id];
    uint8_t *ctl;
    uint8_t *m;
    SfRelVec v;
    int32_t t;

    if ((gobj == sfRelPlayer1 || gobj == sfRelPlayer2) && gobj != 0
        && (ctl = *(uint8_t **)(gobj + 12)) != 0 && *(uint8_t **)(ctl + 344) != 0) {
        m = *(uint8_t **)(ctl + 344);
        v = *(SfRelVec *)(m + 8);
        if (v.x == 0 && v.y == 0 && v.z == 0) {
            if (*(*(uint8_t **)(gobj + 16) + 12) == 8)
                goto stop;
            return;
        }
        t = *(int32_t *)(m + 56);
        if (t == 6 || t == 9 || t == 10) {
            if (v.z > 0) {
                if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 21))
                    return;
                if (!sfEdge(gobj, 21, 0) && !BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 37))
                    return;
                if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 37))
                    sfAction(*(int16_t *)(gobj + 2), 123);
                sfAction(*(int16_t *)(gobj + 2), 27);
            } else if (v.z < 0) {
                if (!BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 22))
                    sfAction(*(int16_t *)(gobj + 2), 69);
            }
        } else if (v.x < 0) {
            if (*(*(uint8_t **)(gobj + 16) + 12) == 8) {
                if (sfEdge(gobj, 14, 1))
                    sfAction(*(int16_t *)(gobj + 2), 30);
                else
                    goto stop;
            }
        } else if (v.x > 0) {
            if (*(*(uint8_t **)(gobj + 16) + 12) == 8) {
                if (sfEdge(gobj, 13, 1))
                    sfAction(*(int16_t *)(gobj + 2), 31);
                else
                    goto stop;
            }
        }
    }
    return;
stop:
    sfAction(*(int16_t *)(gobj + 2), 32);
#undef BIT_ARRAY_TEST
}

/* Bulk sweep round 32: MAIN routines ported from the SF3 decomp with SF2 symbols and structure offsets.
 * Each is compiled with gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest
 * records any assembler flags. */

/* iMovementGobjLean: Leans the object toward its velocity, clamping the target to +/-0xC16C1. Retail stores the
 * unclamped value twice (delay slot and the in-range else arm), so the else arm repeats the real assignment. */
void iMovementGobjLean(struct LeanGObj *lg) {
    typedef struct { int32_t vx, vy, vz, pad; } LVEC;
    typedef struct { int32_t a, b; } LeanPair;
    typedef struct LeanObj {
        uint8_t _0[0x20];
        LVEC p20;
        uint8_t _30[0x50];
        LVEC p80;
        uint8_t _90[0x10];
        LVEC pA0;
        uint8_t _B0[0x40];
        int32_t fF0;
        int32_t fF4;
        int32_t fF8;
        uint8_t _FC[0x58];
        int32_t f154;
    } LeanObj;
    typedef struct LeanGObj {
        int32_t _0[3];
        LeanObj *LeanObj;
        uint32_t flags;
    } LeanGObj;
    typedef struct LeanInfo { uint8_t _0[0xC]; uint8_t type; } LeanInfo;
    extern LVEC D_8010A7BC;
    extern void EGSMath_VectorModulus(LVEC *, LeanPair *);
    #define OBJ_FLAG(g, n) ({ uint32_t _p = (uint32_t)(g)->flags; int32_t _b = (n); if (_p & 3) { _b = (_p & 3) * 8 + (n); _p &= ~3; } ((uint32_t *)_p)[_b >> 5] & (1 << (_b & 31)); })

    LVEC pos;
    LVEC tgt;
    LVEC p;
    LeanPair ang;
    LVEC vel;
    LeanPair lim;
    LVEC d;
    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            return bits[word] & mask;
        }
    }
    tgt = D_8010A7BC;
    if (((LeanInfo *)lg->flags)->type != 0x11) {
        pos = lg->LeanObj->p80;
        pos.vx <<= 12;
        pos.vy <<= 12;
        pos.vz <<= 12;
        if (testBit((uint32_t *)lg->flags, 3) && ((LeanInfo *)lg->flags)->type == 1 && !(lg->LeanObj->f154 & 0x80)) {
            p = lg->LeanObj->p20;
            p.vy = 0;
            EGSMath_VectorModulus(&p, &ang);
            if (pos.vz > 0x4FA4F ? ang.a >= 0x3321 : ang.a > 0xB320) {
                vel = lg->LeanObj->pA0;
                lim.a = -vel.vy * 4;
                if (lim.a > 0xC16C1) lim.a = 0xC16C1;
                else if (lim.a < -0xC16C1) lim.a = -0xC16C1;
                else lim.a = -vel.vy * 4;
                tgt.vz = lim.a - pos.vz;
                tgt.vz = tgt.vz / 8;
                goto done;
            }
        }
        tgt.vz = -(pos.vz / 2);
    done:
        vel = lg->LeanObj->pA0;
        tgt.vx = -(pos.vx + vel.vx) / 2;
        d.vx = tgt.vx - vel.vx;
        d.vy = tgt.vy - vel.vy;
        d.vz = tgt.vz - vel.vz;
        d.vy = 0;
        lg->LeanObj->fF0 += d.vx;
        lg->LeanObj->fF4 += d.vy;
        lg->LeanObj->fF8 += d.vz;
    }
}

/* Claude MAIN matcher round 21: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iMovementGobjTurn: turns a non-player character toward its controller's desired direction: skips type 6, hands players to JoystickGobjTurn, otherwise takes ratan2 of the wanted x/z, wraps the delta to +-0x800, scales it by the turn speed chosen from the controller modes (0 when frozen, mode pair 6/9/10 or type 9) and adds it to the gobj angular velocity y. Fresh C; the ratan2 result is stored through a scalar int32 pointer into the 8-byte stack pair and the type pointer is read through a struct type, so the scheduler may move that load above the store (gcc 2.7 alias rule: struct-varying vs scalar-fixed) */
void iMovementGobjTurn(uint8_t *gobj)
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
#define SF_TURN_MODE(m) ((m) == 6 || (m) == 9 || (m) == 10)
    typedef struct SfTurnVec { int32_t x, y, z, pad; } SfTurnVec;
    typedef struct SfTurnGobj { uint8_t pad[16]; uint8_t *type; } SfTurnGobj;
    extern uint8_t *sfTurnPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfTurnPlayer2 __asm__("sf_gPlayer2Info");
    extern void sfJoystickTurn(uint8_t *gobj, SfTurnVec *dir) __asm__("JoystickGobjTurn");
    uint8_t *ctl;
    SfTurnVec dir;
    SfTurnVec rot;
    struct { int32_t ang, delta; } r;
    SfTurnVec d;
    SfTurnVec t;
    int32_t speed;
    int32_t cur;

    ctl = *(uint8_t **)(*(uint8_t **)(gobj + 0xc) + 0x158);
    if ((*(uint32_t *)(*(uint8_t **)(gobj + 0xc) + 0x154) & 0x82) == 2 || BIT_ARRAY_TEST(*(uint8_t **)(gobj + 0x10), 0x20)) {
        if ((*(uint8_t **)(gobj + 0x10))[0xc] == 6)
            return;
        if (gobj == sfTurnPlayer1 || gobj == sfTurnPlayer2) {
            sfJoystickTurn(gobj, &dir);
            return;
        }
        dir = *(SfTurnVec *)(ctl + 8);
        if (dir.x != 0 || dir.y != 0 || dir.z != 0) {
            rot = *(SfTurnVec *)(*(uint8_t **)(gobj + 0xc) + 0x80);
            cur = rot.y;
            *(int32_t *)&r = ratan2(dir.x, dir.z); /* scalar store: lets the gobj->type load move above it (sched alias rule) */
            if (BIT_ARRAY_TEST(((SfTurnGobj *)gobj)->type, 0x1a))
                speed = 0;
            else if (SF_TURN_MODE(*(int32_t *)(ctl + 0x38)) && !SF_TURN_MODE(*(int32_t *)(ctl + 0x3c)))
                speed = 0;
            else if ((*(uint8_t **)(gobj + 0x10))[0xc] == 9)
                speed = 0;
            else if (SF_TURN_MODE(*(int32_t *)(ctl + 0x38)) && SF_TURN_MODE(*(int32_t *)(ctl + 0x3c)))
                speed = *(int32_t *)ctl;
            else
                speed = *(int32_t *)(ctl + 4);
            r.delta = (r.ang - cur) & 0xfff;
            if (r.delta > 0x800)
                r.delta -= 0x1000;
            r.delta = speed * r.delta;
            memset(&t, 0, sizeof(t));
            t.x = 0;
            t.y = r.delta;
            t.z = 0;
            d = t;
            *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0xf0) += d.x;
            *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0xf4) += d.y;
            *(int32_t *)(*(uint8_t **)(gobj + 0xc) + 0xf8) += d.z;
        }
    }
#undef BIT_ARRAY_TEST
#undef SF_TURN_MODE
}

void sf_func_8006BA44(int16_t idx) {
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
#define BFT(ptr, idx) ({ \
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
        bits_[word_] & mask_; \
    })
    uint8_t *g;
    uint8_t *p;
    uint8_t *q;
    int32_t a;
    int32_t b;

    g = (uint8_t *)gGobjArray[idx];
    if (g == 0) {
        return;
    }
    p = *(uint8_t **)(g + 0xC);
    if (p == 0) {
        return;
    }
    q = *(uint8_t **)(p + 0x158);
    if (q == 0) {
        return;
    }
    a = *(int32_t *)(q + 0x3C);
    b = *(int32_t *)(q + 0x38);
    if ((a == 7 || a == 8) && (b == 6 || b == 9 || b == 10)) {
        if (BFT(*(uint8_t **)(g + 0x10), 0x14)) {
            CASRequestAction(*(int16_t *)(g + 2), 0x39);
        } else if (g != gPlayerInfo[0] && g != sf_gPlayer2Info[0]) {
            CASRequestAction(*(int16_t *)(g + 2), 6);
        } else {
            CASRequestAction(*(int16_t *)(g + 2), b);
        }
        if (*(int32_t *)(*(uint8_t **)(g + 0x10) + 8) & 0x30) {
            CASRequestAction(*(int16_t *)(g + 2), b);
            CASRequestAction(*(int16_t *)(g + 2), 6);
            CASRequestAction(*(int16_t *)(g + 2), 0x64);
        }
    } else if ((a == 6 || a == 9 || a == 10) && (b == 7 || b == 8)) {
        if (BFT(*(uint8_t **)(g + 0x10), 0x14)) {
            if (((g == gPlayerInfo[0] || g == sf_gPlayer2Info[0]) && !(uint8_t)JoystickGobjIsInRetreat(g)) ||
                (g != gPlayerInfo[0] && g != sf_gPlayer2Info[0])) {
                CASRequestAction(*(int16_t *)(g + 2), 0x3A);
            }
        } else {
            CASRequestAction(*(int16_t *)(g + 2), b);
        }
        if (*(int32_t *)(*(uint8_t **)(g + 0x10) + 8) & 0x30) {
            CASRequestAction(*(int16_t *)(g + 2), b);
            CASRequestAction(*(int16_t *)(g + 2), 8);
            CASRequestAction(*(int16_t *)(g + 2), 0x64);
        }
    } else if ((b == 6 || b == 9 || b == 10) && g != gPlayerInfo[0] && g != sf_gPlayer2Info[0]) {
        CASRequestAction(*(int16_t *)(g + 2), 6);
    } else {
        CASRequestAction(*(int16_t *)(g + 2), b);
    }
}

void MovementGobjMoveCAS(int16_t id, void *arg)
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

    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern void iMovementWorldRelative(int16_t id, void *arg);
    extern void iMovementCharacterRelative(int16_t id, void *arg);
    extern int GetSp(void);
    void (*fn)(int16_t, void *);
    uint8_t *gobj = gGobjArray_l[id];
    int type = (*(uint8_t **)(gobj + 16))[12];

    if ((uint8_t)type == 16 || (uint8_t)type == 14 || (uint32_t)(type - 1) < 2 || (uint8_t)type == 4 || (uint32_t)(type - 8) < 2) {
        uint8_t *bits = *(uint8_t **)(gobj + 16);
        if (!BIT_ARRAY_TEST(bits, 18) && !BIT_ARRAY_TEST(bits, 13) && !BIT_ARRAY_TEST(bits, 19)) {
            fn = iMovementWorldRelative;
            if (bits[12] == 8) {
                fn = iMovementCharacterRelative;
            }
            if (GetSp() > 0) {
                fn(id, arg);
            } else {
                SF_SCRATCHPAD_ASM_CALLR2(fn, id, arg);
            }
        }
    }
    SF_LOAD_DELAY();
}

/* MovementGobjJumpCAS: SYPHON.MAP name. Jump request for a moving gobj: clears the friendly-edge states 4, 21 and 6,
 * then picks the jump action from the movement flags (+340 of the movement info): 26 for flags 0x1800 / 0x10, 27 for
 * 0xC00000 / 0x200000, 25 for 0x18000 / 0x40 (both bits of a pair first, then the single bits). Action 26/27 set edge
 * state 4/21; action 25 sets edge state 6 and copies the position block (+0..+15) into the jump target (+344 -> +244)
 * with its height clamped to the ledge (+262, or +266 - 6). The action is then requested through CASRequestAction. */
void MovementGobjJumpCAS(int16_t id)
{
    typedef struct { int32_t w[4]; } Block16;
    extern void FriendlyGobjEdgeProcess(uint8_t *gobj, int32_t state, int32_t on);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint32_t action = 0;
    uint8_t *mi;

    if (gobj == 0)
        return;
    mi = *(uint8_t **)(gobj + 12);
    if (mi == 0 || *(uint8_t **)(mi + 344) == 0)
        return;
    FriendlyGobjEdgeProcess(gobj, 4, 0);
    FriendlyGobjEdgeProcess(gobj, 21, 0);
    FriendlyGobjEdgeProcess(gobj, 6, 0);
    {
        uint32_t flags = *(uint32_t *)(*(uint8_t **)(gobj + 12) + 340);

        if ((flags & 0x1800) == 0x1800)
            action = 26;
        else if ((flags & 0xC00000) == 0xC00000)
            action = 27;
        else if ((flags & 0x18000) == 0x18000)
            action = 25;
        else if (flags & 0x10)
            action = 26;
        else if (flags & 0x200000)
            action = 27;
        else if (flags & 0x40)
            action = 25;
    }
    switch (action) {
    case 26:
        FriendlyGobjEdgeProcess(gobj, 4, 1);
        break;
    case 27:
        FriendlyGobjEdgeProcess(gobj, 21, 1);
        break;
    case 25:
        FriendlyGobjEdgeProcess(gobj, 6, 1);
        {
            uint8_t *m = *(uint8_t **)(gobj + 12);
            int32_t ledge = *(int16_t *)(m + 262);
            int32_t top = *(int16_t *)(m + 266);
            Block16 pos = *(Block16 *)m;
            int32_t below = top - 6;

            if (top - 38 < ledge)
                pos.w[1] = ledge;
            else
                pos.w[1] = below;
            *(Block16 *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 244) = pos;
        }
        break;
    }
    if (action != 0)
        CASRequestAction(*(int16_t *)(gobj + 2), action);
}

/* MovementGobjCrouchCAS: SYPHON.MAP name (ported from the SF3 main-a match) (376 bytes in both games). CAS callback for crouching:
 * on the crouch action (78) a crouched object (flag bit 1) stands up (action 28) - for a player only when not on an
 * edge state 6 and FriendlyGobjEdgeProcess(gobj, 2, 1) allows it - and a standing one without flag bit 20 crouches
 * (action 12). For any other action the crouch is re-requested while the movement state (+344 +56) is 6, 9 or 10. */
void MovementGobjCrouchCAS(int16_t id, int32_t action)
{
    auto inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
    
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info; /* name is a guess (second player info pointer) */
    extern uint8_t FriendlyGobjEdgeProcess(uint8_t *gobj, int32_t a, int32_t b);
    uint8_t *gobj = gGobjArray_l[id];
    int32_t state;

    if (action == 78) {
        if (iBitArrayTestBits(*(uint32_t **)(gobj + 16), 1)) {
            if ((gobj == gPlayerInfo || gobj == sf_gPlayer2Info)
                && *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 8) != 6
                && FriendlyGobjEdgeProcess(gobj, 2, 1))
                CASRequestAction(id, 28);
        } else if (!iBitArrayTestBits(*(uint32_t **)(gobj + 16), 20)) {
            CASRequestAction(id, 12);
        }
    } else {
        state = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 56);
        if (state == 6 || (uint32_t)(state - 9) < 2)
            CASRequestAction(id, 78);
    }
}

/* MovementLongJumpCASAnimCB: long-jump animation callback for gobj id: takes the jump direction (players: the stored +0x258 vector; others: iMovementGobjGetIntendedXZMoveDir), computes a launch velocity with func_80040098 from the zero vector to (0, 0, 512) or, for non-players, from the movement position (+0x108) to the grab-edge end point (+0x158 -> +0x44 / +0x54) that lies ahead along the direction, at speed 1228 and angle 307; players scale the direction by the horizontal speed and add the vertical one. Resets both movement records and adds the velocity to +0x70..+0x78. Fresh C; the edge end points, their difference and the dot product form one stack record */
void MovementLongJumpCASAnimCB(int16_t id)
{
    typedef struct { int32_t x, y, z, pad; } SfLjVec;
    typedef struct { SfLjVec p0, p1, d; int32_t dot; } SfLjSeg;
    extern uint8_t **sfLjGobjs __asm__("gGobjArray");
    extern uint8_t *sfLjPlayer1 __asm__("gPlayerInfo");
    extern uint8_t *sfLjPlayer2 __asm__("sf_gPlayer2Info");
    extern const SfLjVec D_8010A7BC;
    extern const SfLjVec D_8010A7CC;
    extern void sfIntendedDir(uint8_t *gobj, uint8_t *ctl, SfLjVec *dir) __asm__("iMovementGobjGetIntendedXZMoveDir");
    extern void sfTrajectory(SfLjVec *from, SfLjVec *to, int32_t speed, int32_t angle, SfLjVec *out) __asm__("func_80040098");
    extern void sfReset(uint8_t *mi, int32_t init) __asm__("MovementBasicInfoReset");
    uint8_t *gobj = sfLjGobjs[id];
    uint8_t *ctl = *(uint8_t **)(gobj + 12);
    SfLjVec vel;
    SfLjVec dir;
    SfLjVec res;
    SfLjVec from;
    SfLjVec to;
    SfLjSeg seg;
    int32_t angle;
    uint8_t player;

    if (ctl != 0 && *(uint8_t **)(ctl + 344) != 0) {
        player = gobj == sfLjPlayer1 ? 1 : gobj == sfLjPlayer2;
        if (!player) {
            sfIntendedDir(gobj, ctl, &dir);
        } else {
            dir.x = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 600);
            dir.y = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 602);
            dir.z = *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 220) + 604);
        }
        from = D_8010A7BC;
        to = D_8010A7CC;
        angle = 0;
        if (!player) {
            uint8_t *mi = *(uint8_t **)(gobj + 12);

            from.x = *(int16_t *)(mi + 264);
            from.y = *(int16_t *)(mi + 266);
            from.z = *(int16_t *)(mi + 268);
            {
                uint8_t *src = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344);
                seg.p0 = *(SfLjVec *)(src + 68);
                seg.p1 = *(SfLjVec *)(src + 84);
            }
            seg.d.x = seg.p1.x - seg.p0.x;
            seg.d.y = seg.p1.y - seg.p0.y;
            seg.d.z = seg.p1.z - seg.p0.z;
            seg.dot = dir.x * seg.d.x + dir.z * seg.d.z;
            if (seg.dot >= 0) {
                to = seg.p1;
                angle = 307;
            } else {
                to = seg.p0;
                angle = 307;
            }
        }
        sfTrajectory(&from, &to, 1228, angle, &vel);
        if (!player) {
            res = vel;
        } else {
            res.x = EGSMathFIXMul(dir.x, vel.z);
            res.y = EGSMathFIXMul(dir.y, vel.z);
            res.z = EGSMathFIXMul(dir.z, vel.z);
            res.y += vel.y;
        }
        sfReset(*(uint8_t **)(gobj + 12), 0);
        sfReset(*(uint8_t **)(gobj + 12) + 128, 0);
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 112) += res.x;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 116) += res.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 120) += res.z;
    }
}

void MovementGobjGetSetPositionCAS(int16_t id, int32_t action)
{
    extern struct { uint8_t *gobj; uint8_t unknown_04[0x558]; } gPlayerInfo[];
    extern void CollisionGobjAllowSlidingFlag(uint8_t *gobj, int32_t allow);
    extern void MovementGobjReset();
    extern void movementExecuteResetFunction_ByRotation(void (*reset)(), uint8_t *gobj, int32_t *position, int32_t mode);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int32_t *position = 0;
    uint8_t player = gobj == gPlayerInfo[0].gobj ? 1 : gobj == gPlayerInfo[1].gobj;

    if (player)
        position = (int32_t *)(*(int32_t *)(gobj + 32) + 1328);
    if (action == 135 || action == 136) {
        if (player) {
            *(SfOffset4 *)position = **(SfOffset4 **)(gobj + 12);
            CollisionGobjAllowSlidingFlag(gobj, 0);
        }
    } else if (action == 137) {
        if (player) {
            CollisionGobjAllowSlidingFlag(gobj, 1);
            if (position[0] != -1 && position[1] != -1 && position[2] != -1) {
                movementExecuteResetFunction_ByRotation(MovementGobjReset, gobj, position, 0);
                position[2] = -1;
                position[1] = -1;
                position[0] = -1;
            }
        }
    }
}

void iPlayerClimbDownResetOrientationCallback(uint8_t *movement)
{
    struct vec4 { int x, y, z, w; };
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(struct vec4 *, int *);
    struct vec4 dir;
    struct vec4 angles;
    short *m = *(short **)(*(uint8_t **)(movement + 8) + 12);
    uint8_t *c;
    struct vec4 *p = &dir;
    dir.x = m[2];
    dir.y = m[5];
    dir.z = m[8];
    dir.y = -dir.y;
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    angles.y = ratan2(dir.x, dir.z);
    EGSGeometryFIX_VectorGetAngleFromXZPlane(p, &angles.x);
    angles.z = 0;
    *(struct vec4 *)(*(uint8_t **)(movement + 12) + 192) = angles;
    c = *(uint8_t **)(*(uint8_t **)(movement + 12) + 344);
    if (dir.y) {
        dir.y = 0;
        GTEMath_VectorNormal((void *)p, (void *)p);
    }
    *(struct vec4 *)(c + 24) = dir;
}
