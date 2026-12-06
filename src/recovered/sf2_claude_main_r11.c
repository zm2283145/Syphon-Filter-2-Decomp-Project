#include "sf/recovered.h"

/* Claude MAIN matcher round 11: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iSniperGetLOSPoint_800497A8: authored name (static sniper helper between SniperCheckHits and SniperCheckLOS; the prototype SYPHON.MAP lists only globals). When the camera's two zoom parameters (+1956, +2004 of the mode block, scalar or vector per +1948) are equal, projects the camera frame position onto the plane through the camera target along the frame's view axis (EGSGeometry_PointProjectOnPlane); otherwise falls back to LOSGetGobjLOSTestPoint. The frame Y is negated after the Z read, which keeps retail's two stores of pos.y */
void iSniperGetLOSPoint_800497A8(uint8_t *gobj, uint8_t *camera, int32_t *out)
{
    struct vec4 { int32_t x, y, z, w; };
    struct line { struct vec4 p, d; };
    int32_t zoom[2];
    struct vec4 pos;
    struct vec4 target;
    struct vec4 dir;
    struct line ln;
    uint8_t *mode;
    uint8_t *frame;

    mode = *(uint8_t **)(camera + 164);
    if (!*(int32_t *)(mode + 1948))
        zoom[0] = *(int32_t *)(mode + 1956);
    else
        *(struct vec4 *)&zoom[0] = *(struct vec4 *)(mode + 1956);
    mode = *(uint8_t **)(camera + 164);
    if (!*(int32_t *)(mode + 1948))
        zoom[1] = *(int32_t *)(mode + 2004);
    else
        *(struct vec4 *)&zoom[1] = *(struct vec4 *)(mode + 2004);
    if (zoom[0] == zoom[1]) {
        frame = **(uint8_t ***)camera;
        pos.x = *(int32_t *)(frame + 20);
        pos.y = *(int32_t *)(frame + 24);
        pos.z = *(int32_t *)(frame + 28);
        pos.y = -pos.y;
        GameCameraGetTargetPosition(camera, &target);
        frame = **(uint8_t ***)camera;
        dir.x = *(int16_t *)(frame + 4);
        dir.y = *(int16_t *)(frame + 10);
        dir.z = *(int16_t *)(frame + 16);
        dir.y = -dir.y;
        ln.p = target;
        ln.d = dir;
        EGSGeometry_PointProjectOnPlane(&pos, &ln, out);
    } else {
        LOSGetGobjLOSTestPoint(gobj, out);
    }
}

/* iGameCameraVector_CameraRelativeToWorldRelative: converts a camera-relative offset (x right, y up, z forward) to world space: takes the camera yaw (look-at or scripted angle parameter by +0x129A, scalar or vector per +2272), builds the forward vector with EGSGeometry_AngleToVectorYX, the right vector (fwd.z, 0, -fwd.x), scales both by the offset (EGSMathFIXMul) and sums them with the up offset into out. The scaled components are written through int pointers into the vectors (scalar stores), which lets retail schedule each store after the next call's argument loads */
void iGameCameraVector_CameraRelativeToWorldRelative(uint8_t *camera, struct { int32_t x, y, z, w; } *rel, int32_t *out)
{
    struct vec4 { int32_t x, y, z, w; };
    struct vec4 ang;
    struct vec4 right;
    struct vec4 fwd;
    int32_t up;
    uint8_t *mode;

    if (camera[0x129A] == 0) {
        mode = *(uint8_t **)(camera + 164);
        if (!*(int32_t *)(mode + 2272))
            ang.x = *(int32_t *)(mode + 2280);
        else
            ang = *(struct vec4 *)(mode + 2280);
    } else {
        mode = *(uint8_t **)(camera + 164);
        if (!*(int32_t *)(mode + 2272))
            ang.x = *(int32_t *)(mode + 2328);
        else
            ang = *(struct vec4 *)(mode + 2328);
    }
    ang.z = 0;
    ang.x = 0;
    EGSGeometry_AngleToVectorYX(&ang, &fwd);
    right.x = fwd.z;
    right.y = 0;
    right.z = -fwd.x;
    ((int32_t *)&right)[0] = EGSMathFIXMul(right.x, rel->x);
    ((int32_t *)&right)[1] = EGSMathFIXMul(right.y, rel->x);
    ((int32_t *)&right)[2] = EGSMathFIXMul(right.z, rel->x);
    up = rel->y;
    ((int32_t *)&fwd)[0] = EGSMathFIXMul(fwd.x, rel->z);
    ((int32_t *)&fwd)[1] = EGSMathFIXMul(fwd.y, rel->z);
    ((int32_t *)&fwd)[2] = EGSMathFIXMul(fwd.z, rel->z);
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[0] += right.x;
    out[1] += right.y;
    out[2] += right.z;
    out[1] += up;
    out[0] += fwd.x;
    out[1] += fwd.y;
    out[2] += fwd.z;
}

/* iGameCameraUpdateTargetOffsetAngle: angle-offset camtroller target: unless the camera is locked (+308), takes the current mode's default pitch angle and, for a tracked gobj with flag 0x400 (not riding a vehicle of type 1), turns it by the XZ-plane angle of the vector from the camera frame to the target point - aligned along the gobj's wall plane when the gobj is near its ledge height (+262 > +266 - 70 and plane y in 2896..3547), or zeroed when the gobj has flag 0x40000; then sets the target angle, an up vector (1, 0, 0) and the mode's target slot (+2592) through CameraSetTarget */
void iGameCameraUpdateTargetOffsetAngle(uint8_t *cam)
{
    struct v4 { int32_t x, y, z, w; };
    struct plane { struct v4 n, p; };
    extern struct v4 sf_iGameCameraUpdateTargetOffset_default_8010940c;
    struct v4 ang;
    struct v4 up;
    struct v4 dir;
    struct v4 pos;
    struct v4 tpos;
    struct plane pl;
    int32_t roll;
    int32_t angle;
    int32_t top;
    uint8_t *st;
    uint8_t *gobj;
    uint8_t *g;
    uint8_t *frame;
    uint8_t *p;

    st = *(uint8_t **)(cam + 220);
    if (*(int32_t *)(cam + 308) == 0 && st != 0) {
        gobj = *(uint8_t **)(st + 12);
        GameCameraCurrentModeGetDefaultPitchAngle(cam, &ang);
        if (gobj != 0 && (*(int32_t *)(gobj + 260) & 0x400)) {
            dir = sf_iGameCameraUpdateTargetOffset_default_8010940c;
            g = *(uint8_t **)(st + 12);
            if ((*(int32_t *)(g + 260) & 0x400) && ((p = *(uint8_t **)(g + 352)) == 0 || *p != 1)) {
                frame = **(uint8_t ***)cam;
                pos.x = *(int32_t *)(frame + 20);
                pos.y = *(int32_t *)(frame + 24);
                pos.z = *(int32_t *)(frame + 28);
                pos.y = -pos.y;
                tpos = *(struct v4 *)(*(uint8_t **)(cam + 156) + 4);
                dir.x = tpos.x - pos.x;
                dir.y = tpos.y - pos.y;
                dir.z = tpos.z - pos.z;
                top = *(int16_t *)(gobj + 266);
                pl = *(struct plane *)(*(uint8_t **)(gobj + 344) + 120);
                if (*(int16_t *)(gobj + 262) > top - 70 && (uint32_t)(pl.p.y - 2896) < 652) {
                    GameCameraGetTargetOrientation(cam, &dir, &roll);
                    EGSGeometry_VectorAlignAlongPlane(&dir, &pl.p, &dir);
                } else if (*(int32_t *)(*(uint8_t **)(st + 12) + 340) & 0x40000) {
                    dir.x = 0;
                    dir.y = 0;
                    dir.z = 0;
                }
            }
            if (dir.x != 0 || dir.y != 0 || dir.z != 0) {
                EGSGeometryINT_VectorGetAngleFromXZPlane(&dir, &angle);
                ang.x += angle;
            } else
                ang.x += 0;
        }
        up.x = 1;
        up.y = 0;
        up.z = 0;
        *(struct v4 *)(cam + 176) = ang;
        *(struct v4 *)(cam + 196) = up;
        cam[212] = 0;
        CameraSetTarget(*(uint8_t **)(cam + 164) + 2592, cam + 168);
    }
}

/* GameCameraUpdateLeadAndWatchOffsets: for the camera's tracked objects (switch over slot 0 = +220, slot 1 = +224; the loop runs one slot) whose frame is the lead or watch gobj: fetches the mode's default lead or watch offset and, outside modes 8-10, without the object's tagged bit 36 and when not riding a type-1 vehicle, raises it near ledges (105 - (y - ledge) when the gap is under 234, using FriendlyGobjGetReferenceY for vehicle riders) and lowers it by 32 in mode 7 for pad type 2 / tagged bit 20 (mode 15 for slot 0 riders); stores the result into the target's lead (+116) or watch (+256) offset */
void GameCameraUpdateLeadAndWatchOffsets(uint8_t *cam)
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
    struct v4 { int32_t x, y, z, w; };
    struct v4 pos;
    struct v4 off;
    int32_t i;
    int32_t d;
    int32_t mode;
    uint8_t *st = 0;
    uint8_t *lead = *(uint8_t **)(*(uint8_t **)(cam + 156) + 0);
    uint8_t *watch = *(uint8_t **)(*(uint8_t **)(cam + 156) + 140);
    uint8_t *frame;
    uint8_t *g;
    uint8_t *p;

    for (i = 0; i < 1; i++) {
        switch (i) {
        case 0:
            st = *(uint8_t **)(cam + 220);
            break;
        case 1:
            st = *(uint8_t **)(cam + 224);
            break;
        }
        if (st == 0)
            continue;
        frame = *(uint8_t **)(*(uint8_t **)(st + 8) + 12);
        if (frame != lead && frame != watch)
            continue;
        if (*(int32_t *)(st + 12) == 0)
            continue;
        if ((uint32_t)(st[38] - 1) >= 2)
            continue;
        if (frame == lead)
            GameCameraModeGetDefaultLeadOffset(cam, *(int32_t *)(cam + 308), &off);
        else
            GameCameraModeGetDefaultWatchOffset(cam, *(int32_t *)(cam + 308), &off);
        mode = *(int32_t *)(cam + 308);
        if (!((uint32_t)(mode - 8) < 2 || mode == 10) && !BIT_TEST(*(uint32_t **)(st + 16), 36) &&
            !(st != 0 && *(uint8_t **)(st + 12) != 0 && (p = *(uint8_t **)(*(uint8_t **)(st + 12) + 352)) != 0 && *p == 1)) {
            g = *(uint8_t **)(st + 12);
            if (*(int32_t *)(g + 260) & 0x400) {
                if (st == 0 || g == 0 || *(uint8_t **)(g + 352) == 0) {
                    int32_t h = *(int16_t *)(*(uint8_t **)(st + 12) + 262);
                    pos.x = *(int32_t *)(frame + 20);
                    pos.y = *(int32_t *)(frame + 24);
                    pos.z = *(int32_t *)(frame + 28);
                    pos.y = -pos.y;
                    d = pos.y - h;
                    if (d < 234)
                        off.y += 105 - d;
                    if (*(int32_t *)(cam + 308) == 7) {
                        uint8_t *pad = *(uint8_t **)(st + 16);
                        if (pad[12] == 2 || BIT_TEST(pad, 20))
                            off.y -= 32;
                    }
                } else {
                    pos.x = *(int32_t *)(frame + 20);
                    pos.y = *(int32_t *)(frame + 24);
                    pos.z = *(int32_t *)(frame + 28);
                    pos.y = -pos.y;
                    d = pos.y - FriendlyGobjGetReferenceY(st, 1);
                    if (i == 0 && *(int32_t *)(cam + 308) == 15)
                        off.y -= 32;
                    else if (d < 234)
                        off.y += 105 - d;
                }
            }
        }
        if (frame == lead)
            *(struct v4 *)(*(uint8_t **)(cam + 156) + 116) = off;
        else
            *(struct v4 *)(*(uint8_t **)(cam + 156) + 256) = off;
    }
}

/* iGameCameraUpdateTargetBasePosition: base-position camtroller target: rotates (0, 0, 1) by the camera angle parameter (RotMatrixYXZ of the angle as an SVECTOR; third matrix column), scales it by the zoom parameter and subtracts it from the target point plus the camera offset (+4764..+4772); in mode 1 moves the result up to 16 units towards the mode's base point (snapping to it when closer than 17); sets the target position, up (1, 1, 1) and the mode's base slot (+324) through CameraSetTarget. The matrix and base-point scratch live in statement expressions (retail reuses their stack slots); the angle is read through volatile word loads because retail reads full words there instead of narrowing to halfwords */
void iGameCameraUpdateTargetBasePosition(uint8_t *cam)
{
    struct v4 { int32_t x, y, z, w; };
    typedef struct { int16_t vx, vy, vz, pad; } SVec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    extern struct v4 sf_iGameCameraUpdateTargetOffset_default_8010940c;
    extern void RotMatrixYXZ(SVec *r, Mat *m);
    extern void EGSMath_VectorModulus(struct v4 *v, int32_t *out);
    struct v4 tpos;
    struct v4 ang;
    struct v4 dir;
    struct v4 scaled;
    struct v4 base;
    struct v4 up = sf_iGameCameraUpdateTargetOffset_default_8010940c;
    uint8_t *mode;
    int32_t zoom;
    int32_t dist;

    mode = *(uint8_t **)(cam + 164);
    if (!*(int32_t *)(mode + 2272))
        ang.x = *(int32_t *)(mode + 2280);
    else
        ang = *(struct v4 *)(mode + 2280);
    ({
        Mat m;
        SVec rot;
        SVec s;
        memset(&s, 0, sizeof(s));
        s.vx = *(volatile int32_t *)&ang.x;
        s.vy = *(volatile int32_t *)&ang.y;
        s.vz = *(volatile int32_t *)&ang.z;
        rot = s;
        RotMatrixYXZ(&rot, &m);
        dir.x = m.m[0][2];
        dir.y = m.m[1][2];
        dir.z = m.m[2][2];
    });
    mode = *(uint8_t **)(cam + 164);
    if (!*(int32_t *)(mode + 1948))
        zoom = *(int32_t *)(mode + 1956);
    else
        *(struct v4 *)&zoom = *(struct v4 *)(mode + 1956);
    scaled.x = EGSMathFIXMul(dir.x, zoom);
    scaled.y = EGSMathFIXMul(dir.y, zoom);
    scaled.z = EGSMathFIXMul(dir.z, zoom);
    tpos = *(struct v4 *)(*(uint8_t **)(cam + 156) + 4);
    tpos.x += *(int32_t *)(cam + 4764);
    tpos.y += *(int32_t *)(cam + 4768);
    tpos.z += *(int32_t *)(cam + 4772);
    base.x = tpos.x - scaled.x;
    base.y = tpos.y - scaled.y;
    base.z = tpos.z - scaled.z;
    if (*(int32_t *)(cam + 308) == 1) ({
        struct v4 gpos;
        struct v4 diff;
        mode = *(uint8_t **)(cam + 164);
        if (!*(int32_t *)(mode + 328))
            gpos.x = *(int32_t *)(mode + 384);
        else
            gpos = *(struct v4 *)(mode + 384);
        diff.x = gpos.x - base.x;
        diff.y = gpos.y - base.y;
        diff.z = gpos.z - base.z;
        EGSMath_VectorModulus(&diff, &dist);
        if (dist >= 17) {
            GTEMath_VectorNormal(&diff, &diff);
            diff.x = EGSMathFIXMul(diff.x, 16);
            diff.y = EGSMathFIXMul(diff.y, 16);
            diff.z = EGSMathFIXMul(diff.z, 16);
            base.x += diff.x;
            base.y += diff.y;
            base.z += diff.z;
        } else
            base = gpos;
    });
    up.x = 1;
    up.y = 1;
    up.z = 1;
    *(struct v4 *)(cam + 176) = base;
    *(struct v4 *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 324, cam + 168);
}
