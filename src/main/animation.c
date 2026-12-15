#include "sf/recovered.h"

/* iAnimateGobjAim (SF2 0x8009D02C, 11516 bytes; SYPHON.MAP name): per-frame aim tracking of a character - turns the spine, head
 * and arms towards slot->aimPoint, smoothing the angles kept in gobj->runtime->aim (per-limb ticks, previous root/spine angles,
 * restart from the current bone matrices when a limb was not updated last frame), with recoil and hit reactions, one-handed upper
 * arm / forearm / hand and two-handed hand / wrist chains, or the rest pose when not aiming with a weapon type.
 * Fresh C from the US retail code, structured after SF1's matched twin (SF1 0x8007A49C); SF2 calls the out-of-line matrix
 * transforms (MATRIX_180_AROUND_Y / RUARM / LUARM copies) and EGSGeometry_RotationMatrixToAngleYXZ, and wraps angles with an
 * add-and-wrap helper like iAnimateGobjSimple's. Type names Ag* are guesses.
 * FORCED MATCH (constructs marked FORCED below and listed in forced_match): five block barriers, two address-taking inline
 * helpers and the zero recoil kick reproduce gcc 2.7.2's temp-slot layout of the 1000-byte frame; a scalar alias of
 * gSystemTick keeps retail's lui/lw per read. */

/* iAnimateGobjAim: aim tracking of spine, head and arms */
typedef struct AgVec { int32_t vx, vy, vz, pad; } AgVec; typedef struct AgSVec { int16_t vx, vy, vz, pad; } AgSVec; typedef struct AgMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } AgMat; typedef struct AgFrame { AgMat local; } AgFrame; typedef struct AgAnim { uint8_t pad00[12]; AgMat *frame; uint8_t pad10[8]; AgFrame **bones; uint8_t pad1c[8]; int16_t (*restRot)[4]; } AgAnim; typedef struct AgAim { uint8_t pad00[0x104]; int32_t tick[3]; AgVec extra[2]; AgVec ang[4]; } AgAim; typedef struct AgRuntime { uint8_t pad00[0x158]; AgAim *aim; } AgRuntime; typedef struct AgState { uint8_t pad00[12]; uint8_t action; } AgState; typedef struct AgGobj { uint8_t pad00[8]; AgAnim *anim; AgRuntime *runtime; AgState *state; } AgGobj; typedef struct AgSlot { uint8_t pad00[4]; AgGobj *gobj; uint8_t pad08[4]; int32_t aimRequest; uint8_t aimArg; uint8_t pad11[7]; AgVec aimPoint; uint32_t flags; int32_t aimType; uint8_t twoHanded; uint8_t pad31[19]; uint8_t recoil; uint8_t pad45[7]; uint8_t hit; uint8_t pad4d[7]; AgVec hitDir; } AgSlot; extern int32_t ratan2(int32_t y, int32_t x); extern void EGSGeometryINT_VectorGetAngleFromXZPlane(AgVec *v, AgVec *ang); extern void RotMatrixYXZ(AgSVec *r, AgMat *m); extern void MATRIX_180_AROUND_Y_cobj_copy(AgMat *m); extern void RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(AgMat *m); extern void RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(AgMat *m); extern void LUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(AgMat *m); extern void LUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(AgMat *m); extern void EGSGeometry_RotationMatrixToAngleYXZ(AgMat *m, AgVec *ang); extern void EGSFrameUpdateHierarchy(AgMat *frame); extern void EGSFrameSetRotationMatrix(AgFrame *frame, int32_t a, AgMat *m); extern void EGSFrameSetRotationParentYXZ(AgFrame *frame, AgVec *rot); extern void EGSGeometry_VectorReverseRotateYXZ(AgVec *v, AgVec *ang, AgVec *out); extern void EGSGeometryINT_GetXZDistancePoint2Point(AgVec *a, AgVec *b, int32_t *out); extern void EGSGeometry_VectorToRotationMatrix(AgVec *v, int32_t a, AgMat *m); extern int32_t EGSMathFIXMul(int32_t a, int32_t b); extern void MulMatrix0(AgMat *a, AgMat *b, AgMat *out); extern AgVec zeroVector; extern int32_t agTick __asm__("gSystemTick"); /* FORCED: duplicate_extern_alias - scalar view of recovered.h's gSystemTick[] (the array form keeps &gSystemTick in s1: 3 hunks) */ static inline void AgRot(AgVec *v, AgMat *m) { AgSVec copy, small; memset(&small, 0, 8); small.vx = v->vx; small.vy = v->vy; small.vz = v->vz; copy = small; RotMatrixYXZ(&copy, m); } /* FORCED: address_taking_helper - AgDot writes the hit dots through a pointer so they live in the frame at sp+656/660 (plain dots: frame 992) */ static inline void AgDot(AgVec *v, int32_t x, int32_t y, int32_t z, int32_t *out) { *out = x * v->vx + y * v->vy + z * v->vz; } /* FORCED: address_taking_helper - AgFuzzy passes the position through an inline so gcc 2.7.2 keeps promoting its temp slot (direct call: frame 1048) */ static inline void AgFuzzy(AgVec *a, AgVec *b, int32_t *out) { EGSGeometry_GetFuzzyDistancePoint2Point(&a->vx, &b->vx, out); } static inline int32_t AgMax(int32_t a, int32_t b) { if (a < b) { a = b; } return a; } static inline int32_t AgMin(int32_t a, int32_t b) { if (b < a) { a = b; } return a; } static inline int32_t AgMax0(int32_t v) { int32_t r; if (v > 0) { r = v; } else { r = 0; } return r; } static inline int32_t AgMin0(int32_t v) { int32_t r; if (v < 0) { r = v; } else { r = 0; } return r; } static inline void AgAdd(int32_t a, int32_t b, int32_t *out) { int32_t d = (a + b) & 4095; *out = d; if (d > 2048) *out = d - 4096; } static inline void AgFacing(AgMat *m, AgVec *ang) { AgVec z; z.vx = m->m[0][2]; z.vy = m->m[1][2]; z.vz = m->m[2][2]; ang->vy = ratan2(z.vx, z.vz); EGSGeometryINT_VectorGetAngleFromXZPlane(&z, ang); ang->vz = 0; } static inline void AgAngles(AgMat *m, AgVec *ang) { AgVec x, z, y; x.vx = m->m[0][0]; x.vy = m->m[1][0]; x.vz = m->m[2][0]; y.vx = m->m[0][1]; y.vy = m->m[1][1]; y.vz = m->m[2][1]; z.vx = m->m[0][2]; z.vy = m->m[1][2]; z.vz = m->m[2][2]; ang->vy = ratan2(z.vx, z.vz); EGSGeometryINT_VectorGetAngleFromXZPlane(&z, ang); ang->vz = 0; EGSGeometry_VectorReverseRotateYXZ(&x, ang, &x); ang->vz = ratan2(x.vy, x.vx); } static inline int32_t AgTestBit(uint32_t *p, int32_t n) { int32_t w; int32_t s; int32_t k; if ((uint32_t)p & 3) { n += ((uint32_t)p & 3) * 8; p = (uint32_t *)((uint32_t)p & ~3); } w = n >> 5; s = n & 31; k = 1 << s; return p[w] & k; } void iAnimateGobjAim(AgSlot *slot)
{
    /* FORCED: see the FORCED comments at agTick, AgFuzzy, AgDot, the spine/hit/elbow blocks and the two-handed recoil */
#define GET_MATRIX_YUP(in, out) { (out)->m[0][0] = (in)->m[0][0]; (out)->m[0][1] = -(in)->m[0][1]; (out)->m[0][2] = (in)->m[0][2]; (out)->m[1][0] = -(in)->m[1][0]; (out)->m[1][1] = (in)->m[1][1]; (out)->m[1][2] = -(in)->m[1][2]; (out)->m[2][0] = (in)->m[2][0]; (out)->m[2][1] = -(in)->m[2][1]; (out)->m[2][2] = (in)->m[2][2]; (out)->t[0] = (in)->t[0]; (out)->t[1] = -(in)->t[1]; (out)->t[2] = (in)->t[2]; }
#define GET_ROT_YUP(in, out) { (out)->m[0][0] = (in)->m[0][0]; (out)->m[0][1] = -(in)->m[0][1]; (out)->m[0][2] = (in)->m[0][2]; (out)->m[1][0] = -(in)->m[1][0]; (out)->m[1][1] = (in)->m[1][1]; (out)->m[1][2] = -(in)->m[1][2]; (out)->m[2][0] = (in)->m[2][0]; (out)->m[2][1] = -(in)->m[2][1]; (out)->m[2][2] = (in)->m[2][2]; }
#define GET_POS_YUP(m, v) { (v).vx = (m)->t[0]; (v).vy = (m)->t[1]; (v).vz = (m)->t[2]; (v).vy = -(v).vy; }
#define VECTOR_ANGLES(v, ang) { (ang).vy = ratan2((v).vx, (v).vz); EGSGeometryINT_VectorGetAngleFromXZPlane(&(v), &(ang)); (ang).vz = 0; }
#define AIM_ANGLES(bone, pos, delta, ang, target) { GET_POS_YUP(&(bone)->local, pos); (delta).vx = (target)->vx - (pos).vx; (delta).vy = (target)->vy - (pos).vy; (delta).vz = (target)->vz - (pos).vz; VECTOR_ANGLES(delta, ang); }
#define ANGLE_SUB(d, a, b) { AgAdd((a).vx, -(b).vx, &(d).vx); AgAdd((a).vy, -(b).vy, &(d).vy); AgAdd((a).vz, -(b).vz, &(d).vz); }
#define ANGLE_ADD(d, a, b) { AgAdd((a).vx, (b).vx, &(d).vx); AgAdd((a).vy, (b).vy, &(d).vy); AgAdd((a).vz, (b).vz, &(d).vz); }
#define CLAMP(x, lo, hi) if ((x) < (lo)) { (x) = (lo); } else if ((x) > (hi)) { (x) = (hi); }
    AgVec targetAng;
    AgVec step;
    AgVec rest;
    AgMat rootM;
    AgMat baseM;
    AgMat boneM;
    AgMat armM;
    AgVec bonePos;
    AgVec toTarget;
    AgVec rootAng;
    AgVec spineAng;
    AgVec armAng;
    AgVec spineOfs;
    AgVec local;
    AgMat rotM;
    AgMat m;
    AgMat restM;
    AgVec spineAim;
    int32_t aimType;
    uint8_t twoHanded;
    uint8_t headOn;
    uint8_t aiming;
    uint8_t recoil;
    uint8_t hit;
    AgFrame *headBone;
    AgFrame *foreArm;
    AgFrame *hand;
    uint8_t turnBody;
    uint8_t crouched;
    AgGobj *gobj;
    AgVec *target;
    AgAim *aim;
    AgMat *root;
    AgFrame *base;
    AgFrame *spine;
    AgFrame *upperArm;
    AgState *state;
    uint32_t flags;

    flags = slot->flags;
    aimType = 0;
    gobj = slot->gobj;
    if (flags & 4) {
        aimType = slot->aimType;
    }
    twoHanded = 0;
    if (slot->twoHanded) {
        twoHanded = (flags >> 1) & 1;
    }
    headOn = flags & 1;
    crouched = 0;
    target = &slot->aimPoint;
    aiming = slot->aimRequest != 0;
    state = gobj->state;
    recoil = slot->recoil;
    hit = slot->hit;
    if (state->action == 1 && AgTestBit((uint32_t *)state, 3)) {
        crouched = 1;
    }
    spineAim = zeroVector;
    if (gobj == 0 || gobj->runtime == 0 || gobj->runtime->aim == 0) {
        return;
    }
    aim = gobj->runtime->aim;
    EGSFrameUpdateHierarchy(gobj->anim->frame);
    root = gobj->anim->frame;
    base = gobj->anim->bones[14];
    spine = gobj->anim->bones[13];
    headBone = gobj->anim->bones[0];
    upperArm = gobj->anim->bones[11];
    foreArm = gobj->anim->bones[9];
    hand = gobj->anim->bones[8];
    GET_MATRIX_YUP(root, &rootM);
    AgFacing(&rootM, &rootAng);
    rest.vx = -gobj->anim->restRot[13][0];
    rest.vy = gobj->anim->restRot[13][1];
    rest.vz = -gobj->anim->restRot[13][2];
    AgRot(&rest, &restM);
    if (agTick != aim->tick[0] + 1) {
        AgMat t;

        GET_ROT_YUP(&spine->local, &t);
        MATRIX_180_AROUND_Y_cobj_copy(&t);
        EGSGeometry_RotationMatrixToAngleYXZ(&t, &aim->ang[0]);
    }
    if (agTick != aim->tick[1] + 1) {
        AgMat t;

        GET_ROT_YUP(&headBone->local, &t);
        MATRIX_180_AROUND_Y_cobj_copy(&t);
        EGSGeometry_RotationMatrixToAngleYXZ(&t, &aim->ang[1]);
    }
    if (agTick != aim->tick[2] + 1) {
        AgMat t;
        int32_t two = aimType == 2;
        AgFrame *b;

        b = upperArm;
        if (two) {
            b = hand;
        }
        GET_ROT_YUP(&b->local, &t);
        RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(&t);
        EGSGeometry_RotationMatrixToAngleYXZ(&t, &aim->ang[2]);
        b = foreArm;
        if (two) {
            b = hand;
        }
        GET_ROT_YUP(&b->local, &t);
        RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(&t);
        EGSGeometry_RotationMatrixToAngleYXZ(&t, &aim->ang[3]);
    }
    turnBody = 0;
    if (twoHanded && aimType != 2) {
        turnBody = aimType == 2;
    }
    GET_MATRIX_YUP(&base->local, &baseM);
    MulMatrix0(&baseM, &restM, &boneM);
    MATRIX_180_AROUND_Y_cobj_copy(&baseM);
    MATRIX_180_AROUND_Y_cobj_copy(&boneM);
    {
        AgVec cur;
        AgVec want;
        AgVec ang;

        aim->tick[0] = agTick;
        AgAngles(&boneM, &spineAng);
        AIM_ANGLES(upperArm, bonePos, toTarget, targetAng, target);
        targetAng.vx = 0;
        ANGLE_SUB(cur, aim->ang[0], rootAng);
        ANGLE_SUB(want, targetAng, rootAng);
        if (twoHanded && aiming) {
            if (crouched) {
                if (want.vy >= 0) {
                    want.vy = AgMax0(want.vy - 0x2E3);
                } else {
                    want.vy = AgMin0(want.vy + 0x2E3);
                }
            } else if (aimType == 1) {
                if (want.vy > 0) {
                    want.vy = want.vy / 3;
                } else if (want.vy < 0) {
                    want.vy = want.vy * 120 / 180;
                }
            }
        }
        spineAim = want;
        ANGLE_SUB(spineOfs, spineAng, rootAng);
        cur.vx += spineOfs.vx;
        cur.vy += spineOfs.vy;
        cur.vz += spineOfs.vz;
        want.vx += spineOfs.vx;
        want.vy += spineOfs.vy;
        want.vz += spineOfs.vz;
        if (recoil) {
            if (aimType == 2) {
                cur.vx -= 0x40;
                cur.vy += 0x63;
            } else {
                cur.vx -= 0x38;
                cur.vy += 0x63;
            }
        }
        if (!twoHanded || !aiming) {
            want = spineOfs;
        }
        if (hit) {
          { /* FORCED: block_barrier - inner level so the hit temps are freed at the block end */
            AgVec fwd;
            AgVec side;
            AgVec dir;
            AgMat hitM;
            int32_t dotF;
            int32_t dotS;

            ang.vx = aim->ang[0].vx + spineOfs.vx;
            ang.vy = aim->ang[0].vy + spineOfs.vy;
            ang.vz = aim->ang[0].vz + spineOfs.vz;
            AgRot(&ang, &hitM);
            side.vy = 0;
            fwd.vx = hitM.m[0][2];
            fwd.vy = hitM.m[1][2];
            fwd.vz = hitM.m[2][2];
            side.vx = hitM.m[2][2];
            side.vz = -hitM.m[0][2];
            dir = slot->hitDir;
            AgDot(&fwd, dir.vx, dir.vy, dir.vz, &dotF);
            dotF = dotF / 4096;
            AgDot(&side, dir.vx, dir.vy, dir.vz, &dotS);
            dotS = dotS / 4096;
            if (gobj->state->action == 8) {
                dotF = -dotF;
                dotS = -dotS;
            }
            if (dotF <= 0) {
                cur.vx -= 0x38;
                if (dotS > 0) {
                    cur.vy -= 0x71;
                } else {
                    cur.vy += 0x71;
                }
            } else {
                cur.vx += 0x71;
                if (dotS <= 0) {
                    cur.vy -= 0x71;
                } else {
                    cur.vy += 0x71;
                }
            }
          }
        }
        { /* FORCED: block_barrier - keeps the hit block's slots from being promoted (frame 1048 without) */
        CLAMP(cur.vx, -0x2AA, 0x2AA);
        CLAMP(cur.vy, -0x271, 0x271);
        CLAMP(want.vx, -0x2AA, 0x2AA);
        CLAMP(want.vy, -0x271, 0x271);
        step.vx = want.vx - cur.vx;
        step.vy = want.vy - cur.vy;
        step.vz = want.vz - cur.vz;
        step.vx = step.vx / 4;
        step.vy = step.vy / 4;
        cur.vx += step.vx;
        cur.vy += step.vy;
        cur.vz += step.vz;
        aim->ang[0].vx = cur.vx - spineOfs.vx;
        aim->ang[0].vy = cur.vy - spineOfs.vy;
        aim->ang[0].vz = cur.vz - spineOfs.vz;
        ANGLE_ADD(aim->ang[0], aim->ang[0], rootAng);
        aim->ang[0].vz = 0;
        {
            AgMat headRest;

            local.vz = 0;
            local.vx = cur.vx - spineOfs.vx;
            local.vy = cur.vy - spineOfs.vy;
            if (!turnBody) {
                AgRot(&local, &rotM);
                MulMatrix0(&rootM, &rotM, &m);
            } else {
                local.vy += rootAng.vy;
                AgRot(&local, &m);
            }
            rest.vx = -gobj->anim->restRot[14][0];
            rest.vy = gobj->anim->restRot[14][1];
            rest.vz = -gobj->anim->restRot[14][2];
            AgRot(&rest, &headRest);
            MulMatrix0(&m, &headRest, &m);
            MulMatrix0(&m, &restM, &m);
            MATRIX_180_AROUND_Y_cobj_copy(&m);
            MATRIX_180_AROUND_Y_cobj_copy(&m);
            EGSFrameSetRotationMatrix(spine, 0, &m);
            MATRIX_180_AROUND_Y_cobj_copy(&m);
        }
        }
    }
    EGSFrameUpdateNode((SfFrame *)spine);
    GET_MATRIX_YUP(&spine->local, &boneM);
    MATRIX_180_AROUND_Y_cobj_copy(&boneM);
    AgFacing(&boneM, &spineAng);
    if (headOn && aiming) {
        AgVec cur;
        AgVec want;
        AgVec drift;
        AgVec ofs;

        aim->tick[1] = agTick;
        EGSFrameUpdateNode((SfFrame *)headBone);
        AIM_ANGLES(headBone, bonePos, toTarget, targetAng, target);
        ANGLE_SUB(drift, spineAng, aim->extra[1]);
        ANGLE_SUB(cur, aim->ang[1], aim->extra[1]);
        cur.vx -= drift.vx;
        cur.vy -= drift.vy;
        cur.vz -= drift.vz;
        ANGLE_SUB(ofs, spineAng, aim->ang[0]);
        ANGLE_SUB(want, targetAng, aim->ang[0]);
        want.vx -= ofs.vx;
        want.vy -= ofs.vy;
        want.vz -= ofs.vz;
        if (turnBody && spineAng.vx > 0) {
            AgVec pos;
            int32_t distTarget;
            int32_t distHead;

            GET_POS_YUP(root, pos);
            EGSGeometryINT_GetXZDistancePoint2Point(&pos, target, &distTarget);
            EGSGeometryINT_GetXZDistancePoint2Point(&pos, &bonePos, &distHead);
            if (distTarget < distHead + 0x20) {
                want.vx = 0;
                want.vy = 0;
                want.vz = 0;
                AgAdd(rootAng.vy, -spineAng.vy, &want.vy);
            }
        }
        if (!slot->aimArg && slot->aimType) {
            cur.vx += 0x38;
        }
        if (recoil) {
            if (aimType != 2) {
                cur.vx += 0x1C;
                cur.vy += 0x31;
            } else {
                cur.vx += 0x40;
                cur.vy += 0x31;
            }
        }
        CLAMP(cur.vx, -0x2AA, 0x2AA);
        CLAMP(cur.vy, -0x31C, 0x31C);
        CLAMP(want.vx, -0x2AA, 0x2AA);
        CLAMP(want.vy, -0x31C, 0x31C);
        step.vx = want.vx - cur.vx;
        step.vy = want.vy - cur.vy;
        step.vz = want.vz - cur.vz;
        step.vx = step.vx / 4;
        step.vy = step.vy / 4;
        cur.vx += step.vx;
        cur.vy += step.vy;
        cur.vz += step.vz;
        ANGLE_ADD(aim->ang[1], cur, spineAng);
        aim->ang[1].vz = 0;
        AgRot(&aim->ang[1], &m);
        MATRIX_180_AROUND_Y_cobj_copy(&m);
        EGSFrameSetRotationMatrix(headBone, 0, &m);
        MATRIX_180_AROUND_Y_cobj_copy(&m);
    }
    if (aiming) {
        if (aimType == 1) {
            AgVec unused;
            AgVec prevArm;
            AgVec cur;
            AgVec want;
            AgVec drift;
            AgVec ofs;
            AgVec elbow;
            int32_t bend;
            int32_t dist;

            prevArm = aim->ang[2];
            GET_POS_YUP(root, bonePos);
            toTarget.vx = target->vx - bonePos.vx;
            toTarget.vy = target->vy - bonePos.vy;
            toTarget.vz = target->vz - bonePos.vz;
            toTarget.vy -= 0xC0;
            VECTOR_ANGLES(toTarget, targetAng);
            ANGLE_SUB(unused, targetAng, rootAng);
            aim->tick[2] = agTick;
            EGSFrameUpdateNode((SfFrame *)upperArm);
            AIM_ANGLES(upperArm, bonePos, toTarget, targetAng, target);
            ANGLE_SUB(drift, spineAng, aim->extra[1]);
            ANGLE_SUB(cur, aim->ang[2], aim->extra[1]);
            cur.vx -= drift.vx;
            cur.vy -= drift.vy;
            cur.vz -= drift.vz;
            ANGLE_SUB(ofs, spineAng, aim->ang[0]);
            ANGLE_SUB(want, targetAng, aim->ang[0]);
            want.vx -= ofs.vx;
            want.vy -= ofs.vy;
            want.vz -= ofs.vz;
            { /* FORCED: block_barrier x2 - two empty levels (temp-slot promotion stops here) */
            {
            {
                AgVec elbowDir;

                GET_POS_YUP(&upperArm->local, bonePos);
                elbowDir.vx = target->vx - bonePos.vx;
                elbowDir.vy = target->vy - bonePos.vy;
                elbowDir.vz = target->vz - bonePos.vz;
                elbowDir.vy -= 0x40;
                { /* FORCED: block_barrier - empty level around elbowAng */
                    {
                        AgVec elbowAng;

                        VECTOR_ANGLES(elbowDir, elbowAng);
                        ANGLE_SUB(elbow, elbowAng, aim->ang[0]);
                    }
                }
                {
                    int32_t v = AgMin(40, AgMax(20, 30 - elbow.vy / 5 * 360 / 4096)) * 4096 / 360;

                    if (slot->aimArg) {
                        bend = v;
                    } else if (elbow.vx < 0 && crouched) {
                        bend = 0xE3;
                    } else {
                        bend = 0x71;
                    }
                }            if (elbow.vx < 0 && elbow.vy < 0) {
                int32_t t = -elbow.vy * 80 / 90 - 0x31C;
                int32_t lim;

                lim = 0x71;
                if (t < 0x71) {
                    lim = t;
                }
                if (want.vx + bend < lim) {
                    bend = lim - want.vx;
                }
            }
            want.vx += bend;
            want.vy += 0xAA;
            if (recoil) {
                cur.vx += 0xE;
                cur.vy += 0x1A;
            }
            CLAMP(cur.vx, -0x31C, 0x31C);
            CLAMP(cur.vy, -0x238, 0x638);
            CLAMP(want.vx, -0x31C, 0x31C);
            CLAMP(want.vy, -0x238, 0x638);
            step.vx = want.vx - cur.vx;
            step.vy = want.vy - cur.vy;
            step.vz = want.vz - cur.vz;
            step.vx = step.vx * 7 / 16;
            step.vy = step.vy * 7 / 16;
            cur.vx += step.vx;
            cur.vy += step.vy;
            cur.vz += step.vz;
            ANGLE_ADD(aim->ang[2], cur, spineAng);
            aim->ang[2].vz = -0x155;
            AgRot(&aim->ang[2], &m);
            RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(&m);
            EGSFrameSetRotationMatrix(upperArm, 0, &m);
            RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(&m);
            }
            }
            }
            EGSFrameUpdateNode((SfFrame *)upperArm);
            GET_MATRIX_YUP(&upperArm->local, &armM);
            RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(&armM);
            AgFacing(&armM, &armAng);
            EGSFrameUpdateNode((SfFrame *)foreArm);
            AIM_ANGLES(foreArm, bonePos, toTarget, targetAng, target);
            {
                AgVec cur;
                AgVec want;
                AgVec armOfs;
                AgVec pos;

                ANGLE_SUB(armOfs, armAng, prevArm);
                ANGLE_SUB(cur, aim->ang[3], prevArm);
                cur.vx -= armOfs.vx;
                cur.vy -= armOfs.vy;
                cur.vz -= armOfs.vz;
                ANGLE_SUB(want, targetAng, armAng);
                GET_POS_YUP(&upperArm->local, pos);
                AgFuzzy(target, &pos, &dist);
                if (dist < 0x61) {
                    want.vx = -bend;
                    want.vy = -0xAA;
                }
                if (recoil) {
                    cur.vx -= 0x55;
                    cur.vy += 0x1A;
                }
                CLAMP(cur.vx, -0x6AA, 0);
                CLAMP(cur.vy, -0x400, 0);
                CLAMP(want.vx, -0x6AA, 0);
                CLAMP(want.vy, -0x400, 0);
                step.vx = want.vx - cur.vx;
                step.vy = want.vy - cur.vy;
                step.vz = want.vz - cur.vz;
                step.vx = step.vx * 7 / 16;
                step.vy = step.vy * 7 / 16;
                cur.vx += step.vx;
                cur.vy += step.vy;
                cur.vz += step.vz;
                ANGLE_ADD(aim->ang[3], cur, armAng);
                aim->ang[3].vz = -0x2AA;
                AgRot(&aim->ang[3], &m);
                RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(&m);
                EGSFrameSetRotationMatrix(foreArm, 0, &m);
                RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(&m);
            }
            {
                AgVec handAng;

                EGSFrameUpdateNode((SfFrame *)hand);

                handAng = aim->ang[3];
                handAng.vz = -0x400;
                AgRot(&handAng, &m);
                RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(&m);
                EGSFrameSetRotationMatrix(hand, 0, &m);
                RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(&m);
            }
        } else if (aimType == 2) {
            AgVec cur;
            AgVec want;
            AgVec ofs2;
            AgFrame *wrist;
            int32_t dist;

            aim->tick[2] = agTick;
            EGSFrameUpdateNode((SfFrame *)hand);
            AIM_ANGLES(hand, bonePos, toTarget, targetAng, target);
            ANGLE_SUB(ofs2, rootAng, aim->extra[0]);
            ANGLE_SUB(cur, aim->ang[2], aim->extra[0]);
            cur.vx -= ofs2.vx;
            cur.vy -= ofs2.vy;
            cur.vz -= ofs2.vz;
            ANGLE_SUB(want, targetAng, rootAng);
            if (want.vy < 0 && spineAim.vy > 0x71) {
                want.vy += 0x1000;
            } else if (want.vy > 0 && spineAim.vy < -0x71) {
                want.vy -= 0x1000;
            }
            if (recoil) {
                cur.vx += 0; /* FORCED: spelled_arithmetic - zero recoil kick kept as retail's load/store pair (empty arm: 11,484 B) */
                cur.vy += 0;
            }
            CLAMP(cur.vx, -0x31C, 0x31C);
            CLAMP(cur.vy, -0x400, 0x400);
            CLAMP(want.vx, -0x31C, 0x31C);
            CLAMP(want.vy, -0x400, 0x400);
            step.vx = want.vx - cur.vx;
            step.vy = want.vy - cur.vy;
            step.vz = want.vz - cur.vz;
            step.vx = step.vx * 7 / 16;
            step.vy = step.vy * 7 / 16;
            cur.vx += step.vx;
            cur.vy += step.vy;
            cur.vz += step.vz;
            ANGLE_ADD(aim->ang[2], cur, rootAng);
            aim->ang[2].vz = -0x400;
            AgRot(&aim->ang[2], &m);
            RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(&m);
            EGSFrameSetRotationMatrix(hand, 0, &m);
            RUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(&m);
            {
                AgVec handPos;
                AgVec wristPos;
                AgVec dir;
                AgVec axis;

                wrist = gobj->anim->bones[3];
                EGSFrameUpdateNode((SfFrame *)wrist);
                GET_POS_YUP(&wrist->local, wristPos);
                GET_POS_YUP(&hand->local, handPos);
                axis.vx = m.m[0][2];
                axis.vy = m.m[1][2];
                axis.vz = m.m[2][2];
                axis.vx = EGSMathFIXMul(axis.vx, 0x26);
                axis.vy = EGSMathFIXMul(axis.vy, 0x26);
                axis.vz = EGSMathFIXMul(axis.vz, 0x26);
                handPos.vx += axis.vx;
                handPos.vy += axis.vy;
                handPos.vz += axis.vz;
                AgFuzzy(&wristPos, &handPos, &dist);
                if (dist < 3) {
                    handPos.vx -= axis.vx;
                    handPos.vy -= axis.vy;
                    handPos.vz -= axis.vz;
                }
                dir.vx = handPos.vx - wristPos.vx;
                dir.vy = handPos.vy - wristPos.vy;
                dir.vz = handPos.vz - wristPos.vz;
                EGSGeometry_VectorToRotationMatrix(&dir, 0, &m);
                LUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(&m);
                EGSFrameSetRotationMatrix(wrist, 0, &m);
                LUARM_MATRIX_TRANSFORM_AFTER_GET_cobj_copy(&m);
            }
        } else {
            rest.vx = -gobj->anim->restRot[11][0];
            rest.vy = gobj->anim->restRot[11][1];
            rest.vz = -gobj->anim->restRot[11][2];
            EGSFrameSetRotationParentYXZ(upperArm, &rest);
            rest.vx = -gobj->anim->restRot[9][0];
            rest.vy = gobj->anim->restRot[9][1];
            rest.vz = -gobj->anim->restRot[9][2];
            EGSFrameSetRotationParentYXZ(foreArm, &rest);
            rest.vx = -gobj->anim->restRot[8][0];
            rest.vy = gobj->anim->restRot[8][1];
            rest.vz = -gobj->anim->restRot[8][2];
            EGSFrameSetRotationParentYXZ(hand, &rest);
        }
    }
    aim->extra[0] = rootAng;
    aim->extra[1] = spineAng;
}

/* sf_func_8009FD28: Aim/stance classifier: rejects busy states (7, 9, 12, status bits 10/13, model flag 0x20), then selects stance mode (ctx+44) and sub-flag (ctx+48) from state, weapon kind and sub-state; clears mode 1 when status bit 24 is set. */
int32_t sf_func_8009FD28(uint8_t *ctx)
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
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t D_8012F630[];
    uint8_t *gobj = *(uint8_t **)(ctx + 4);
    uint8_t *p = *(uint8_t **)(gobj + 0x10);
    uint8_t state = p[12];
    int32_t kind;
    int32_t skip;
    uint8_t *q;
    uint8_t *r;
    int32_t k;

    if (state == 7 || iBitArrayTestBits((uint32_t *)p, 13) || state == 9 || iBitArrayTestBits((uint32_t *)p, 10)
        || state == 12 || (*(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 344) + 64) & 0x20)) {
        return 0;
    }
    if (state == 8 || state == 17) {
        if (iBitArrayTestBits((uint32_t *)p, 21)) {
            if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
                k = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
            } else {
                k = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
            }
            if (k != 0x16 && k != 0x17) {
                goto set1;
            }
        }
        if ((*(uint8_t **)(*(uint8_t **)(ctx + 4) + 0x10))[12] == 17) {
        set1:
            *(int32_t *)(ctx + 44) = 1;
            ctx[48] = 0;
        } else {
            *(int32_t *)(ctx + 44) = 0;
            ctx[48] = 0;
        }
    } else {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        skip = 0;
        if (kind == 0 || kind == 0x13 || kind == 0x14 || D_8012F630[kind * 0x24] == 0 || kind == 0x16 || kind == 0x17) {
            skip = 1;
        }
        if (skip) {
            q = *(uint8_t **)(*(uint8_t **)(ctx + 4) + 0x10);
            if (q[12] == 2 && !iBitArrayTestBits((uint32_t *)q, 1)) {
                *(int32_t *)(ctx + 44) = 0;
                ctx[48] = 0;
            } else {
                *(int32_t *)(ctx + 44) = 0;
                ctx[48] = 1;
            }
        } else {
            r = *(uint8_t **)(*(uint8_t **)(ctx + 4) + 0x10);
            if (r[13] == 2) {
                *(int32_t *)(ctx + 44) = 1;
                ctx[48] = 1;
            } else if (r[13] == 5) {
                if (iBitArrayTestBits((uint32_t *)r, 1)) {
                    *(int32_t *)(ctx + 44) = 1;
                    ctx[48] = 1;
                } else {
                    *(int32_t *)(ctx + 44) = 1;
                    ctx[48] = 0;
                }
            } else if (r[13] == 3) {
                *(int32_t *)(ctx + 44) = 2;
                ctx[48] = 1;
            } else if (r[13] == 6) {
                if (iBitArrayTestBits((uint32_t *)r, 1)) {
                    *(int32_t *)(ctx + 44) = 2;
                    ctx[48] = 1;
                } else {
                    *(int32_t *)(ctx + 44) = 2;
                    ctx[48] = 0;
                }
            } else {
                *(int32_t *)(ctx + 44) = 0;
                ctx[48] = 0;
            }
        }
    }
    if (iBitArrayTestBits(*(uint32_t **)(*(uint8_t **)(ctx + 4) + 0x10), 24) && *(int32_t *)(ctx + 44) == 1) {
        *(int32_t *)(ctx + 44) = 0;
    }
    return 1;
}

#include "sf/psx_inline.h"
void AnimateProcess(int32_t mode)
{
    extern volatile uint8_t mAnimateAimListInfo[];
    extern int32_t sf_func_8009FD28(uint8_t *);
    extern void LOSGetGobjLOSTestPoint(uint8_t *, int32_t *);
    extern void PlayerEdgeGrabWithLeftHand(char *);
    extern void animateApply(uint8_t *) __asm__("sf_animate_apply");
    extern void animateApplyScratchpad(uint8_t *) __asm__("sf_animate_apply_scratchpad");
    register int32_t offset __asm__("$16");
    register uint8_t *gobj __asm__("$17");
    register uint8_t *record __asm__("$19");
    register int32_t *timer __asm__("$20");
    register uint32_t useCurrentFrame __asm__("$21");
    register uint8_t *base __asm__("$22");
    register int32_t frame __asm__("$23") = mode;

#define READ_PTR(ptr, off) (*(uint8_t **)((ptr) + (off)))
#define READ_WORD(ptr, off) (*(uint32_t *)((ptr) + (off)))
#define ENTRY_BYTE(off) (*(volatile uint8_t *)(mAnimateAimListInfo + offset + (off)))
#define ENTRY_PTR(off) (*(uint8_t * volatile *)(mAnimateAimListInfo + offset + (off)))
#define ENTRY_WORD(off) (*(volatile int32_t *)(mAnimateAimListInfo + offset + (off)))
    __asm__ ("" : "=r"(frame) : "0"(frame));
    useCurrentFrame = (uint8_t)frame;
    __asm__ ("" : "=r"(useCurrentFrame) : "0"(useCurrentFrame));
    base = (uint8_t *)mAnimateAimListInfo;
    __asm__ ("" : "=r"(base) : "0"(base));
    timer = (int32_t *)(base + 12);
    __asm__ ("" : "=r"(timer) : "0"(timer));
    offset = 0;
    __asm__ ("" : "=r"(offset) : "0"(offset));
    record = base;
    __asm__ ("" : "=r"(record) : "0"(record));
    do {
        uint8_t active = ENTRY_BYTE(1);
        gobj = ENTRY_PTR(4);
        if (active) {
            uint8_t *anim, *geometry, *model, *player;
            register int32_t one __asm__("$18");
            int32_t remaining;
            if ((unsigned)(gobj[38] - 1) >= 2)
                goto processed;
            anim = READ_PTR(gobj, 8);
            if (!(READ_WORD(READ_PTR(anim, 16), 40) & 0x00400000) ||
                (anim[8] & 16))
                goto processed;
            geometry = READ_PTR(gobj, 12);
            if (!geometry)
                goto processed;
            __asm__ ("" : "=r"(gobj) : "0"(gobj));
            if (!gobj)
                goto processed;
            model = READ_PTR(geometry, 344);
            if (!model)
                goto processed;
            remaining = *(volatile int32_t *)timer;
            __asm__ ("" : "=r"(remaining) : "0"(remaining) : "$18");
            if (remaining) {
                uint32_t ready;
                one = 1;
                __asm__ ("" : "=r"(one) : "0"(one));
                if (ENTRY_WORD(20) == one) {
                    LOSGetGobjLOSTestPoint(ENTRY_PTR(24),
                                           (int32_t *)(mAnimateAimListInfo + offset + 24));
                }
                ready = (uint8_t)sf_func_8009FD28(record);
                if (ready != one)
                    goto processed;
                if (!ENTRY_BYTE(8)) {
                    uintptr_t tagged;
                    register uint32_t tag __asm__("$2");
                    register int32_t bit __asm__("$3");
                    register int32_t wordIndex __asm__("$2");
                    if (!useCurrentFrame)
                        goto tick;
                    __asm__ ("" : : : "$3");
                    player = ENTRY_PTR(4);
                    tagged = READ_WORD(player, 16);
                    tag = tagged & 3;
                    bit = 17;
                    if (tag) {
                        __asm__ ("" : "=r"(tag) : "0"(tag));
                        bit = tag * 8 + 17;
                        tagged &= ~3u;
                    }
                    wordIndex = bit >> 5;
                    bit &= 31;
                    __asm__ ("" : "=r"(wordIndex), "=r"(bit) : "0"(wordIndex), "1"(bit));
                    if (((const uint32_t *)tagged)[wordIndex] & (ready << bit))
                        goto processed;
                    animateApply(record);
                    if (READ_PTR(gobj, 16)[12] == 8 && ENTRY_WORD(44) > 0) {
                        PlayerEdgeGrabWithLeftHand((char *)ENTRY_PTR(4));
                    }
                } else {
                    ENTRY_BYTE(0) = frame;
                    SF_SCRATCHPAD_ASM_CALL1(animateApplyScratchpad, record);
                }
            } else {
                register uint32_t kind __asm__("$3") = READ_PTR(gobj, 16)[12];
                __asm__ ("" : "=r"(kind) : "0"(kind));
                if ((kind - 5) < 2 || (uint8_t)kind == 9 || (uint8_t)kind == 12 ||
                    (READ_WORD(model, 64) & 32))
                    goto processed;
                if (!ENTRY_BYTE(8)) {
                    if (!useCurrentFrame)
                        goto tick;
                    animateApply(record);
                } else {
                    ENTRY_BYTE(0) = frame;
                    SF_SCRATCHPAD_ASM_CALL1(animateApplyScratchpad, record);
                }
            }
processed:
            if (!useCurrentFrame) {
                int32_t value;
                uint32_t pending;
tick:
                value = *(volatile int32_t *)timer;
                if (value > 0)
                    *(int32_t *)((uintptr_t)offset + (uintptr_t)base + 12) = value - 1;
                value = ENTRY_WORD(72);
                if (value > 0)
                    *(int32_t *)((uintptr_t)offset + (uintptr_t)base + 72) = value - 1;
                value = ENTRY_WORD(80);
                if (value > 0)
                    *(int32_t *)((uintptr_t)offset + (uintptr_t)base + 80) = value - 1;
                pending = ENTRY_WORD(12);
                ENTRY_BYTE(68) = 0;
                ENTRY_BYTE(76) = 0;
                if (!pending &&
                    (!ENTRY_BYTE(8) || (!ENTRY_WORD(72) && !ENTRY_WORD(80))))
                    ENTRY_BYTE(1) = 0;
            }
        }
        timer = (int32_t *)((uint8_t *)timer + 100);
        offset += 100;
        record += 100;
    } while ((int32_t)(uintptr_t)timer < (int32_t)(uintptr_t)(mAnimateAimListInfo + 712));
#undef ENTRY_WORD
#undef ENTRY_PTR
#undef ENTRY_BYTE
#undef READ_WORD
#undef READ_PTR
}

void AnimateInit(void)
{
    extern uint8_t mAnimateAimListInfo[];
    int32_t offset;
    for (offset = 600; offset >= 0; offset -= 100) {
        mAnimateAimListInfo[offset + 1] = 0;
    }
}

/* Finds or allocates the gobj's slot in the seven-entry mAnimateAimListInfo
 * table and returns its index, or -1 when the table is full. */
int32_t iAnimateGobjAddToAimList(int32_t id, uint8_t *val) {
    typedef struct Slot_ {
        uint8_t f0;
        uint8_t active;
        uint8_t pad2[2];
        int32_t id;
        uint8_t state;
        uint8_t pad9[3];
        int32_t fC;
        uint8_t f10;
        uint8_t pad11[0x17];
        int32_t f28;
        uint8_t pad2C[0x18];
        uint8_t f44;
        uint8_t pad45[3];
        int32_t f48;
        uint8_t f4C;
        uint8_t pad4D[3];
        int32_t f50;
        uint8_t pad54[0x10];
    } Slot_;
    extern Slot_ mAnimateAimListInfo[7];
    int32_t i;
    uint8_t c;

    if (id != 0) {
        for (i = 0; i < 7; i++) {
            if (id == mAnimateAimListInfo[i].id && mAnimateAimListInfo[i].active) {
                if (mAnimateAimListInfo[i].state == 1) {
                    if (*val == 0) {
                        mAnimateAimListInfo[i].state = *val;
                        mAnimateAimListInfo[i].f48 = 0;
                        mAnimateAimListInfo[i].f50 = 0;
                    }
                } else {
                    *val = mAnimateAimListInfo[i].state;
                }
                return i;
            }
        }
        for (i = 0; i < 7; i++) {
            if (!mAnimateAimListInfo[i].active) {
                break;
            }
        }
        if (i < 7) {
            mAnimateAimListInfo[i].active = 1;
            mAnimateAimListInfo[i].id = id;
            c = *val;
            mAnimateAimListInfo[i].fC = 0;
            mAnimateAimListInfo[i].f10 = 1;
            mAnimateAimListInfo[i].f28 = 0;
            mAnimateAimListInfo[i].f44 = 0;
            mAnimateAimListInfo[i].f48 = 0;
            mAnimateAimListInfo[i].f4C = 0;
            mAnimateAimListInfo[i].f50 = 0;
            mAnimateAimListInfo[i].state = c;
            return i;
        }
    }
    return -1;
}

/* AnimateGobjRequestAim (SYPHON.MAP; iAnimateGobjAddToAimList, mAnimateAimListInfo, gGobjArray,
 * LOSGetGobjLOSTestPoint, EGSMathFIXMul). Registers an aim request for a game object: the aim point is the given
 * point, else the LOS test point of the target (or of the object the gobj's target index names), else a point
 * 0x640 along the root frame's facing from the root position (Y negated). Slot fields are authored names. */
void AnimateGobjRequestAim(SfAddress gobj, SfLosVector *point, SfAddress target, uint8_t use_gobj, uint8_t kind,
                           uint8_t request, int32_t data)
{
    typedef struct SfAnimateAimRequestView {
        uint8_t pad_00[0xC];
        int32_t active_0c;
        uint8_t kind_10;
        uint8_t pad_11[3];
        int32_t state_14;
        SfLosVector aim_18;
        int32_t data_28;
        uint8_t pad_2c[0x38];
    } SfAnimateAimRequestView;
    extern SfAnimateAimRequestView mAnimateAimListInfo[];
    extern int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);
    extern SfAddress *gGobjArray;
    extern void LOSGetGobjLOSTestPoint(SfAddress gobj, SfLosVector *point);
    SfLosVector aim;
    int32_t position[3];
    int32_t offset[3];
    uint8_t local = request;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);
    int16_t *index;
    uint8_t *frame;

    if (slot >= 0) {
        mAnimateAimListInfo[slot].active_0c = 1;
        mAnimateAimListInfo[slot].kind_10 = kind;
        mAnimateAimListInfo[slot].state_14 = 2;
        if (point != 0 && !use_gobj) {
            aim = *point;
        } else {
            index = *(int16_t **)(gobj + 20);
            if (index != 0 && *index >= 0 && target == 0 && !use_gobj) {
                target = gGobjArray[*index];
            }
            if (target != 0 && !use_gobj) {
                LOSGetGobjLOSTestPoint(target, &aim);
            } else {
                frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
                position[0] = *(int32_t *)(frame + 20);
                position[1] = *(int32_t *)(frame + 24);
                position[2] = *(int32_t *)(frame + 28);
                position[1] = -position[1];
                frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
                offset[0] = *(int16_t *)(frame + 4);
                offset[1] = *(int16_t *)(frame + 10);
                offset[2] = *(int16_t *)(frame + 16);
                offset[1] = -offset[1];
                offset[0] = EGSMathFIXMul(offset[0], 1600);
                offset[1] = EGSMathFIXMul(offset[1], 1600);
                offset[2] = EGSMathFIXMul(offset[2], 1600);
                aim.vx = position[0] + offset[0];
                aim.vy = position[1] + offset[1];
                aim.vz = position[2] + offset[2];
            }
        }
        mAnimateAimListInfo[slot].aim_18 = aim;
        mAnimateAimListInfo[slot].data_28 = data;
    }
}

void AnimateGobjRequestShotRecoil(SfAddress gobj, uint8_t recoil)
{
    typedef struct SfAnimateAimInfoView {
        uint8_t pad_00[0x44];
        uint8_t request_44;
        uint8_t pad_45[3];
        int32_t recoil_48;
        uint8_t pad_4c[0x18];
    } SfAnimateAimInfoView;
    extern SfAnimateAimInfoView mAnimateAimListInfo[];
    extern int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);
    uint8_t local = recoil;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);
    if (slot >= 0) {
        if (local) {
            mAnimateAimListInfo[slot].recoil_48 = 10;
        } else {
            mAnimateAimListInfo[slot].recoil_48 = 0;
        }
        mAnimateAimListInfo[slot].request_44 = 1;
    }
}

void AnimateGobjRequestHit(SfAddress gobj, SfVector3Words12 *direction, uint8_t hit)
{
    typedef struct SfVector16View { uint32_t word[4]; } SfVector16View;
    typedef struct SfAnimateAimInfoView {
        uint8_t pad_00[0x4C];
        uint8_t request_4c;
        uint8_t pad_4d[3];
        int32_t hit_50;
        SfVector16View direction_54;
    } SfAnimateAimInfoView;
    extern SfAnimateAimInfoView mAnimateAimListInfo[];
    extern int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);
    uint8_t local = hit;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);
    if (slot >= 0) {
        if (local) {
            mAnimateAimListInfo[slot].hit_50 = 10;
        } else {
            mAnimateAimListInfo[slot].hit_50 = 0;
        }
        mAnimateAimListInfo[slot].request_4c = 1;
        mAnimateAimListInfo[slot].direction_54 = *(SfVector16View *)direction;
        GTEMath_VectorNormal(mAnimateAimListInfo[slot].direction_54.word, mAnimateAimListInfo[slot].direction_54.word);
    }
}

void AnimateGobj(SfAddress gobj, uint8_t value, uint8_t request)
{
    extern uint8_t mAnimateAimListInfo[];
    extern int32_t iAnimateGobjAddToAimList(SfAddress gobj, uint8_t *request);
    uint8_t local = request;
    int32_t slot = iAnimateGobjAddToAimList(gobj, &local);
    if (slot >= 0) {
        mAnimateAimListInfo[slot * 100 + 1] = value;
    }
}

void iAnimateFrameSaveOffLocalMatrix(const uint8_t *frame, uint8_t *output)
{
    const uint8_t *source = (const uint8_t *)(uintptr_t)
        *(const SfAddress *)(frame + 0x20);
    uint16_t *rotation = (uint16_t *)output;
    register uint32_t current __asm__("$2");
    register uint32_t even __asm__("$3");
    register uint32_t translation_x __asm__("$4");
    *(SfOffset4 *)output = *(const SfOffset4 *)source;
    *(SfOffset4 *)(output + 0x10) = *(const SfOffset4 *)(source + 0x10);
    __asm__ volatile ("" : : : "memory");
    current = rotation[0];
    even = rotation[2];
    translation_x = *(const uint32_t *)(output + 0x14);
    *(volatile uint16_t *)(output + 0) = current;
    current = rotation[1];
    *(volatile uint16_t *)(output + 4) = even;
    even = rotation[4];
    current = 0u - current;
    *(volatile uint16_t *)(output + 2) = current;
    current = rotation[3];
    *(volatile uint16_t *)(output + 8) = even;
    even = rotation[6];
    current = 0u - current;
    *(volatile uint16_t *)(output + 6) = current;
    current = rotation[5];
    *(volatile uint16_t *)(output + 0x0c) = even;
    even = rotation[8];
    current = 0u - current;
    *(volatile uint16_t *)(output + 0x0a) = current;
    current = rotation[7];
    *(volatile uint16_t *)(output + 0x10) = even;
    even = *(const uint32_t *)(output + 0x1c);
    current = 0u - current;
    *(volatile uint16_t *)(output + 0x0e) = current;
    current = *(const uint32_t *)(output + 0x18);
    *(volatile uint32_t *)(output + 0x14) = translation_x;
    *(volatile uint32_t *)(output + 0x1c) = even;
    current = 0u - current;
    *(uint32_t *)(output + 0x18) = current;
}

/* iAnimateFrameRestoreLocalMatrix (SYPHON.MAP; EGSFrameSetRotationMatrixParent, EGSFrameSetPositionParent). Takes the
 * frame's local matrix (frame+0x20) mirrored through the Y axis; if its rotation still equals the saved one the
 * current rotation is re-applied to the frame, otherwise the mirrored rotation becomes the current one. Each
 * translation component that still equals the saved one is replaced by the current one (and the frame position
 * reset); the result becomes the current translation. Local names are authored. */
void iAnimateFrameRestoreLocalMatrix(uint8_t *frame, SfLosMatrix *saved, SfLosMatrix *current)
{
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    extern void EGSFrameSetRotationMatrixParent(uint8_t *frame, SfLosMatrix *matrix);
    extern void EGSFrameSetPositionParent(uint8_t *frame, int32_t *position);
    SfLosMatrix m;
    VECTOR pos;
    VECTOR savedPos;
    VECTOR currentPos;

    m = **(SfLosMatrix **)(frame + 0x20);
    m.m[0][0] = m.m[0][0];
    m.m[0][1] = -m.m[0][1];
    m.m[0][2] = m.m[0][2];
    m.m[1][0] = -m.m[1][0];
    m.m[1][1] = m.m[1][1];
    m.m[1][2] = -m.m[1][2];
    m.m[2][0] = m.m[2][0];
    m.m[2][1] = -m.m[2][1];
    m.m[2][2] = m.m[2][2];
    m.t[0] = m.t[0];
    m.t[1] = -m.t[1];
    m.t[2] = m.t[2];
    if (*(int32_t *)&m.m[0][0] == *(int32_t *)&saved->m[0][0] && *(int32_t *)&m.m[0][2] == *(int32_t *)&saved->m[0][2] &&
        *(int32_t *)&m.m[1][1] == *(int32_t *)&saved->m[1][1] && *(int32_t *)&m.m[2][0] == *(int32_t *)&saved->m[2][0] &&
        m.m[2][2] == saved->m[2][2]) {
        EGSFrameSetRotationMatrixParent(frame, current);
    } else {
        current->m[0][0] = m.m[0][0];
        current->m[0][1] = m.m[0][1];
        current->m[0][2] = m.m[0][2];
        current->m[1][0] = m.m[1][0];
        current->m[1][1] = m.m[1][1];
        current->m[1][2] = m.m[1][2];
        current->m[2][0] = m.m[2][0];
        current->m[2][1] = m.m[2][1];
        current->m[2][2] = m.m[2][2];
    }
    pos.vx = m.t[0];
    pos.vy = m.t[1];
    pos.vz = m.t[2];
    savedPos.vx = saved->t[0];
    savedPos.vy = saved->t[1];
    savedPos.vz = saved->t[2];
    currentPos.vx = current->t[0];
    currentPos.vy = current->t[1];
    currentPos.vz = current->t[2];
    if (pos.vx == savedPos.vx || pos.vy == savedPos.vy || pos.vz == savedPos.vz) {
        if (pos.vx == savedPos.vx) pos.vx = currentPos.vx;
        if (pos.vy == savedPos.vy) pos.vy = currentPos.vy;
        if (pos.vz == savedPos.vz) pos.vz = currentPos.vz;
        EGSFrameSetPositionParent(frame, &pos.vx);
    }
    current->t[0] = pos.vx;
    current->t[1] = pos.vy;
    current->t[2] = pos.vz;
}

/* AnimateGobjElectrocute: Drives the electrocution effect on an object, saving and jittering its bone rotations each frame and restoring them when done. */
void AnimateGobjElectrocute(uint8_t *gobj)
{
    typedef struct SfLosMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfLosMatrix;
    typedef struct SfAgeRot { int16_t x, y, z, pad; } SfAgeRot;
    typedef struct SfAgeVec { int32_t x, y, z; } SfAgeVec;
    typedef struct SfAgeAnim {
    uint8_t pad_00[8];
    uint8_t flags_08;
    uint8_t pad_09[3];
    void *hierarchy_0c;
    uint8_t **info_10;
    uint8_t pad_14[4];
    uint8_t **frames_18;
    uint8_t pad_1c[8];
    SfAgeRot *rot_24;
} SfAgeAnim;
    extern SfLosMatrix mElectrocuteSaved14, mElectrocuteSaved6, mElectrocuteSaved12;
    extern SfLosMatrix mElectrocuteCurrent14, mElectrocuteCurrent6, mElectrocuteCurrent12;
    extern int32_t rand(void);
    extern void EGSFrameUpdateHierarchy(void *hierarchy);
    extern void EGSFrameSetMatrix(uint8_t *frame, int32_t mode, SfLosMatrix *matrix);
    extern void EGSFrameSetRotationParentYXZ(uint8_t *frame, SfAgeVec *rot);
    extern void iAnimateFrameRestoreLocalMatrix(uint8_t *frame, SfLosMatrix *saved, SfLosMatrix *current);
    #define ANIM(g) (*(SfAgeAnim **)((g) + 8))

    SfAgeVec v;
    int32_t r[3];
    SfLosMatrix m1;
    SfLosMatrix m2;
    int32_t i;

    if ((uint32_t)(gobj[38] - 1) >= 2)
        return;
    if (!(*(uint32_t *)(*(uint8_t **)((uint8_t *)ANIM(gobj) + 16) + 40) & 0x400000))
        return;
    if (ANIM(gobj)->flags_08 & 0x10)
        return;
    if (*(int32_t *)(gobj + 12) == 0)
        return;
    i = 0;
    iAnimateFrameRestoreLocalMatrix(ANIM(gobj)->frames_18[14], &mElectrocuteSaved14, &mElectrocuteCurrent14);
    iAnimateFrameRestoreLocalMatrix(ANIM(gobj)->frames_18[6], &mElectrocuteSaved6, &mElectrocuteCurrent6);
    iAnimateFrameRestoreLocalMatrix(ANIM(gobj)->frames_18[12], &mElectrocuteSaved12, &mElectrocuteCurrent12);
    EGSFrameUpdateHierarchy(ANIM(gobj)->hierarchy_0c);
    {
        SfLosMatrix *s = (SfLosMatrix *)ANIM(gobj)->frames_18[6];
        m1.m[0][0] = s->m[0][0];
        m1.m[0][1] = -s->m[0][1];
        m1.m[0][2] = s->m[0][2];
        m1.m[1][0] = -s->m[1][0];
        m1.m[1][1] = s->m[1][1];
        m1.m[1][2] = -s->m[1][2];
        m1.m[2][0] = s->m[2][0];
        m1.m[2][1] = -s->m[2][1];
        m1.m[2][2] = s->m[2][2];
        m1.t[0] = s->t[0];
        m1.t[1] = -s->t[1];
        m1.t[2] = s->t[2];
    }
    {
        SfLosMatrix *s = (SfLosMatrix *)ANIM(gobj)->frames_18[12];
        m2.m[0][0] = s->m[0][0];
        m2.m[0][1] = -s->m[0][1];
        m2.m[0][2] = s->m[0][2];
        m2.m[1][0] = -s->m[1][0];
        m2.m[1][1] = s->m[1][1];
        m2.m[1][2] = -s->m[1][2];
        m2.m[2][0] = s->m[2][0];
        m2.m[2][1] = -s->m[2][1];
        m2.m[2][2] = s->m[2][2];
        m2.t[0] = s->t[0];
        m2.t[1] = -s->t[1];
        m2.t[2] = s->t[2];
    }
    for (; i < 15; i++) {
        uint8_t *frame = ANIM(gobj)->frames_18[i];

        r[0] = (rand() & 0xff) - 128;
        r[1] = (rand() & 0xff) - 128;
        r[2] = (rand() & 0xff) - 128;
        if (i == 1 || i == 7 || i == 4 || i == 10 || i == 6 || i == 12)
            continue;
        v.x = -ANIM(gobj)->rot_24[i].x;
        v.y = ANIM(gobj)->rot_24[i].y;
        v.z = -ANIM(gobj)->rot_24[i].z;
        v.x += r[0];
        v.y += r[1];
        v.z += r[2];
        EGSFrameSetRotationParentYXZ(frame, &v);
    }
    EGSFrameUpdateHierarchy(ANIM(gobj)->hierarchy_0c);
    EGSFrameSetMatrix(ANIM(gobj)->frames_18[6], 0, &m1);
    EGSFrameSetMatrix(ANIM(gobj)->frames_18[12], 0, &m2);
    EGSFrameUpdateHierarchy(ANIM(gobj)->hierarchy_0c);
    iAnimateFrameSaveOffLocalMatrix(ANIM(gobj)->frames_18[14], (uint8_t *)&mElectrocuteSaved14);
    iAnimateFrameSaveOffLocalMatrix(ANIM(gobj)->frames_18[6], (uint8_t *)&mElectrocuteSaved6);
    iAnimateFrameSaveOffLocalMatrix(ANIM(gobj)->frames_18[12], (uint8_t *)&mElectrocuteSaved12);
}

/* Keep both inline helpers on the declaration line for the per-function build. */
static inline void makeRotation(int *v, int16_t *m) { typedef struct { short x, y, z, pad; } S; extern void RotMatrixYXZ(S *, int16_t *); S copy, small; memset(&small, 0, 8); small.x = v[0]; small.y = v[1]; small.z = v[2]; copy = small; RotMatrixYXZ(&copy, m); } static inline void wrap(int from, int to, int *out) { int d = (to - from) & 4095; *out = d; if (d > 2048) *out = d - 4096; } void iAnimateGobjSimple(uint8_t *request)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    extern Vec zeroVector;
    extern int EGSGeometryINT_VectorGetAngleFromXZPlane(int *, int *);
    extern int32_t EGSFrameSetRotationParentYXZ(void *, void *);
    extern void RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(int16_t *);
    extern int EGSFrameSetRotationMatrix(void *, void *, int16_t *);
    extern void EGSFrameUpdateHierarchy(void *);
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define H(p,n) (*(int16_t *)((p)+(n)))
#define FRAME(n) PTR(PTR(PTR(obj,8),24),n)
#define WRAP(axis) wrap(current.axis, angles.axis, &delta.axis)
    uint8_t *obj = PTR(request,4);
    uint8_t update = request[0];
    Vec offset, extra, forward;
    int32_t dot[2];
    Vec origin, dir, angles;
    int32_t mode;
    uint8_t active;
    uint8_t *matrix;
    if ((uint32_t)(obj[38]-1) >= 2 || !(W(PTR(PTR(obj,8),16),40) & 0x400000) ||
        (PTR(obj,8)[8] & 16) || !PTR(obj,12))
        return;
    offset = zeroVector;
    extra = zeroVector;
    mode = W(request,44);
    active = W(request,12) && (uint32_t)(mode-1) < 2;
    matrix = PTR(PTR(obj,8),12);
    forward.x = H(matrix,4);
    forward.y = H(matrix,10);
    forward.z = H(matrix,16);
    forward.y = -forward.y;
    if (update) {
        Vec current, delta;
        int32_t amount;
        if (W(request,72) && active) {
            amount = mode == 1 ? -56 : -79;
            amount = -amount;
            amount = amount * W(request,72) / 10;
            offset.x += amount;
            if (mode == 1) {
                amount = 79;
                extra.x += W(request,72) * amount / 10;
            }
        }
        if (W(request,80)) {
            amount = -170;
            dot[0] = W(request,84) * forward.x + W(request,92) * forward.z;
            if (dot[0] > 0)
                amount = 170;
            amount = -amount;
            amount = amount * W(request,80) / 10;
            offset.x += amount;
        }
        if (active) {
            if (W(request,20) == 2) {
                uint8_t *frame = 0;
                current = zeroVector;
                if (mode == 1)
                    frame = FRAME(44);
                else if (mode == 2)
                    frame = FRAME(32);
                origin.x = W(frame,20);
                origin.y = W(frame,24);
                origin.z = W(frame,28);
                origin.y = -origin.y;
                dir.x = W(request,24) - origin.x;
                dir.y = W(request,28) - origin.y;
                dir.z = W(request,32) - origin.z;
                angles.y = ratan2(dir.x,dir.z);
                EGSGeometryINT_VectorGetAngleFromXZPlane(&dir.x,&angles.x);
                angles.z = 0;
                current.y = ratan2(forward.x,forward.z);
                WRAP(x);
                WRAP(y);
                WRAP(z);
                if (delta.y < -512)
                    delta.y = -512;
                else if (delta.y > 512)
                    delta.y = 512;
                if (mode == 2)
                    offset.x += -delta.x / 2;
                angles.x = current.x + delta.x;
                angles.y = current.y + delta.y;
                angles.z = current.z + delta.z;
                if (mode == 1)
                    angles.x += 56;
                angles.z -= 1024;
                *(Vec *)(request+52) = angles;
            } else
                active = 0;
        }
        if (offset.x || offset.y || offset.z) {
            angles.x = -H(PTR(PTR(obj,8),36),104);
            angles.y = H(PTR(PTR(obj,8),36),106);
            angles.z = -H(PTR(PTR(obj,8),36),108);
            angles.x += offset.x;
            angles.y += offset.y;
            angles.z += offset.z;
            EGSFrameSetRotationParentYXZ(FRAME(52),&angles);
        }
        if (extra.x || extra.y || extra.z || (active && mode == 1)) {
            angles.x = 113;
            angles.y = 0;
            angles.z = 0;
            angles.x += extra.x;
            angles.y += extra.y;
            angles.z += extra.z;
            EGSFrameSetRotationParentYXZ(FRAME(36),&angles);
        }
    } else {
        if (active) {
            struct { int16_t rotation[9], pad; int32_t translation[3]; } m;

            uint8_t *frame = 0;
            dir = *(Vec *)(request+52);
            if (mode == 1)
                frame = FRAME(44);
            else if (mode == 2)
                frame = FRAME(32);
            makeRotation(&dir.x, m.rotation);
            if (mode == 1)
                RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(m.rotation);
            else if (mode == 2)
                RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(m.rotation);
            if (!PTR(frame,32)) {
                H(frame,0) = m.rotation[0];
                H(frame,2) = -m.rotation[1];
                H(frame,4) = m.rotation[2];
                H(frame,6) = -m.rotation[3];
                H(frame,8) = m.rotation[4];
                H(frame,10) = -m.rotation[5];
                H(frame,12) = m.rotation[6];
                H(frame,14) = -m.rotation[7];
                H(frame,16) = m.rotation[8];
            } else
                EGSFrameSetRotationMatrix(frame, 0, m.rotation);
        }
        EGSFrameUpdateHierarchy(PTR(PTR(obj,8),12));
    }
#undef PTR
#undef W
#undef H
#undef FRAME
#undef WRAP
}
