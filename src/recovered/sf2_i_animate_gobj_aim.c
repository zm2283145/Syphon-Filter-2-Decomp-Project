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
