#include "sf/recovered.h"

/* iJoystickUpdateCamera (SF2 0x800523F4, 4516 bytes; SYPHON.MAP name): per-frame player camera control - sniper zoom
 * buttons (joy+516, CameraShiftTarget), lean/peek (joy+472 states 9-11: LOS override ray from the camera, CameraSetTarget),
 * then the camera target-angle velocity at joy+204..212 from the stick (speed 0x4C000, x1.5 when not aiming/climbing,
 * scaled by the stick angle), its acceleration limits (scope zoom / walk / aim) and the decay/approach of the along- and
 * across-facing components; ends with iJoystickUpdateTargetAngle, iJoystickAdjustCameraPitchAndDistance and
 * iJoystickAdjustCameraLag. Fresh C from the retail executable (no SF1/SF3 source; SF3's same-size twin is 0x80053954).
 * The joystick record is an honest struct view (JcJoy/JcTrack/JcStick): its field accesses must be MEM_IN_STRUCT for the
 * scheduler (gMultiPlayerFlag load hoisted above the joy+520 store, stick loads above the dist store), as in retail.
 * Field names are guesses (offset-named where unknown); helper names Jc* are local guesses.
 * FORCED MATCH (constructs marked FORCED below and listed in forced_match): an unused address-taken frame local (slot
 * sp+104), dist/along/across kept in the frame by address-taking helpers (JcScaleBy, JcDot), a register-pinned dead read of
 * state[12] behind an empty asm barrier (retail keeps a dead 'lbu v1,12' left by a post-reload cross-jump), two single-use
 * temporaries that only reorder (scope zoom word, lim.x factor), and a register hint on 'kind' (s6/s7 priority tie). */

/* iJoystickUpdateCamera: player camera control */
typedef struct JcVec { int32_t x, y, z, pad; } JcVec; extern JcVec sf_joystick_climb_dir_default_8010a3d0; extern void EGSDeviceControllerRead(uint8_t **out, int32_t port); extern void CameraShiftTarget(uint8_t *cam, uint8_t *pos); extern void CameraSetTarget(uint8_t *cam, uint8_t *pos); typedef struct JcLos { JcVec point; JcVec camera; } JcLos; extern void LOSGetGobjLOSTestPoint(uint8_t *obj, JcLos *out); extern void LOSOverride(JcLos *los, int32_t mode); extern void CASRequestAction(int32_t id, int32_t action); extern void iJoystickHandleTransitionToCameraBehindTheBack(uint8_t *obj); extern void iJoystickUpdateTargetAngle(uint8_t *obj, JcVec *angle, int32_t snap); extern void iJoystickAdjustCameraPitchAndDistance(uint8_t *obj); extern void iJoystickAdjustCameraLag(uint8_t *obj); extern int abs(int); static inline int32_t dirBit(uint32_t *bits, int32_t idx) { uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { idx += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = idx >> 5; mask = 1u << (idx & 0x1f); return (bits[word] & mask) != 0; } static inline int32_t JcSign(int32_t v) { return v > 0 ? 1 : v < 0 ? -1 : 0; } static inline int32_t JcMin(int32_t a, int32_t b) { int32_t r = b; if (a < r) r = a; return r; } static inline int32_t JcMax(int32_t a, int32_t b) { int32_t r = b; if (a > r) r = a; return r; } typedef struct JcStick { int32_t x, f4, z, f12; JcVec move; int32_t scale, f36, f40; } JcStick; typedef struct JcTrack { int32_t x, f4, f8, f12; JcVec dir; int32_t scale, f36, f40; JcVec vel; } JcTrack; typedef struct JcJoy { uint8_t b0; uint8_t pad0[23]; struct { uint32_t invert : 1; uint32_t b1 : 1; uint32_t hold : 1; uint32_t : 13; uint32_t lean : 8; uint32_t : 8; } w24; uint8_t pad1[4]; int32_t w32; uint8_t pad2[12]; int32_t w48; uint8_t pad3[108]; JcTrack track; JcStick stick; uint8_t pad4[208]; int32_t w472; uint8_t pad5[4]; int32_t w480; int32_t w484; uint8_t pad6[4]; uint32_t u492; uint8_t pad7[20]; int32_t w516; int32_t w520; uint8_t pad8[5]; uint8_t b529; uint8_t pad9[50]; uint32_t u580; uint8_t pad10[4]; int32_t w588; } JcJoy; /* FORCED: JcScaleBy takes dist's address only so dist lives in the frame (sp+108) like retail; 'dist = EGSMathFIXMul(dist, s)' * keeps it in a register. */ static inline void JcScaleBy(int32_t *v, int32_t scale) { *v = EGSMathFIXMul(*v, scale); } /* FORCED: JcDot returns through a pointer only so along/across live in the frame (sp+160/164) like retail. */ static inline void JcDot(int32_t *out, JcVec *a, JcVec *b) { *out = EGSMathFIXMul(a->x, b->x) + EGSMathFIXMul(a->y, b->y) + EGSMathFIXMul(a->z, b->z); } int32_t iJoystickUpdateCamera(uint8_t *obj)
{
#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define VEC(o, n) (*(JcVec *)((o) + (n)))
#define STATE P(obj, 16)
#define FLAGS (*(uint32_t **)(obj + 16))
#define HAS_SCOPE(o) ((uint8_t)SniperModeHasScope((const SfSniperOwner *)(o)))
#define AIMING (joy->b529 == 1 || dirBit(FLAGS, 1))
#define STANDING(st) ((st)[12] == 1 || (st)[12] == 2 || (st)[12] == 9)
    JcVec angle, target;
    uint8_t *pad;
    JcJoy *joy;
    uint8_t *view;
    JcTrack *track;
    JcStick *stick;
    int32_t dist, speed, lean;
    /* FORCED: register hint - global-alloc gives 'four' s6 and 'kind' s7 (priorities 143 vs 142); retail has kind in s6. */
    register int32_t kind __asm__("$22");
    uint8_t aim, low, snap, wide, four, type;

    aim = 0;
    joy = *(JcJoy **)(P(obj, 32) + 220);
    view = P(P(obj, 32), 224);
    target = sf_joystick_climb_dir_default_8010a3d0;
    track = &joy->track;
    stick = &joy->stick;
    if (AIMING)
        aim = 1;
    snap = 0;
    wide = 0;
    four = joy->u580 == 4;
    low = joy->u580 < 2;
    kind = W(P(obj, 32), 516);
    if (kind == 5 || kind == 8 || kind == 9)
        wide = 1;
    if (joy->w484 != joy->w480) {
        track->vel.x = 0;
        track->vel.y = 0;
        track->vel.z = 0;
    }
    if ((uint8_t)SniperModeHasZoomScope((const SfSniperOwner *)obj)) {
        EGSDeviceControllerRead(&pad, joy->b0);
        if (dirBit((uint32_t *)(pad + 4), joy->w32)) {
            if (joy->w516 > 0)
                joy->w516 = 0;
            else
                joy->w516 = JcMax(joy->w516 - 45, -45);
        } else if (dirBit((uint32_t *)(pad + 4), joy->w48) && joy->w516 >= 0) {
            joy->w516 = JcMin(joy->w516 + 45, 45);
        } else {
            joy->w516 = 0;
        }
        W(view, 176) = joy->w516;
        view[212] = 1;
        CameraShiftTarget(P(view, 164), view + 168);
    } else {
        joy->w516 = 0;
    }
    lean = joy->w472;
    if (lean == 9 || lean == 10 || lean == 11) {
        JcVec shift;
        JcLos los;
        uint8_t *m;
        int32_t n, spare;

        /* FORCED: spare is never used; taking its address reserves the retail frame slot sp+104 before dist (sp+108). */
        (void)&spare;
        shift = sf_joystick_climb_dir_default_8010a3d0;
        LOSGetGobjLOSTestPoint(obj, &los);
        m = *(uint8_t **)*(uint8_t **)P(P(obj, 32), 224);
        los.camera.x = W(m, 20);
        los.camera.y = W(m, 24);
        los.camera.z = W(m, 28);
        los.camera.y = -los.camera.y;
        los.point.x = los.camera.x;
        los.point.z = los.camera.z;
        n = abs(joy->w520);
        if (n == 0 || gMultiPlayerFlag || W(P(obj, 32), 516) == 9)
            LOSOverride(0, -1);
        else if (n > 0 && n < 20)
            LOSOverride(&los, 0);
        else
            LOSOverride(&los, 1);
        if (joy->w24.lean == 1) {
            if (gMultiPlayerFlag) {
                CASRequestAction(H(obj, 2), 136);
            } else {
                shift.x = 128;
                if (joy->w520 <= 0)
                    joy->w520 = 1;
                else if (joy->w520 < 20)
                    joy->w520++;
            }
        } else if (joy->w24.lean == 2) {
            if (gMultiPlayerFlag) {
                CASRequestAction(H(obj, 2), 135);
            } else {
                shift.x = -128;
                if (joy->w520 >= 0)
                    joy->w520 = -1;
                else if (joy->w520 > -20)
                    joy->w520--;
            }
        } else {
            shift.x = 0;
            joy->w520 = 0;
            if (gMultiPlayerFlag && (dirBit(FLAGS, 41) || dirBit(FLAGS, 40)))
                CASRequestAction(H(obj, 2), 137);
        }
        if (joy->w520) {
            target.x = 1;
            target.y = 0;
            target.z = 0;
            VEC(view, 176) = shift;
            VEC(view, 196) = target;
            view[212] = 0;
            CameraSetTarget(P(view, 164) + 648, view + 168);
        }
    } else {
        joy->w520 = 0;
        LOSOverride(0, -1);
        if (gMultiPlayerFlag && (dirBit(FLAGS, 41) || dirBit(FLAGS, 40)))
            CASRequestAction(H(obj, 2), 137);
    }
    iJoystickHandleTransitionToCameraBehindTheBack(obj);
    if (HAS_SCOPE(obj)) {
        speed = 0x2D000;
        dist = speed;
        goto scale;
    }
    if (!four && low) {
        if (AIMING) {
            /* FORCED: register hint + empty asm barrier keep retail's dead 'lbu v1,12(state)' (a compare deleted by a
             * post-reload cross-jump in the original); both arms set speed so CSE does not fold speed * 3 / 2. */
            register uint8_t t __asm__("$3") = STATE[12];

            __asm__ volatile ("" : : "r"(t));
            speed = 0x4C000;
        } else {
            speed = 0x4C000;
        }
        type = STATE[12];
        if (type != 10 && !dirBit(FLAGS, 15) && type != 12 && type != 7 && !dirBit(FLAGS, 13) && type != 4 && !dirBit(FLAGS, 12))
            speed = speed * 3 / 2;
    } else {
        speed = 0x4C000;
    }
    dist = speed;
    if (stick->move.x || stick->move.y || stick->move.z) {
        type = STATE[12];
        if (type == 10 || dirBit(FLAGS, 15) || type == 12 || type == 7 || dirBit(FLAGS, 13)
            || (type == 1 && AIMING)) {
            if (abs(stick->move.z) >= 2634) {
                if (!(W(P(obj, 12), 340) & 0x2000000) || !stick->move.x)
                    dist = 0;
            }
        } else if (STATE[12] == 4 || dirBit(FLAGS, 12)) {
            dist = 0;
        } else if (joy->w588 == 3 || !aim) {
            int32_t x, z, ang;

            x = stick->x;
            z = stick->z;
            if (joy->u492 >= 2)
                z = -z;
            ang = abs(ratan2(x, z));
            if (stick->f36 == 0 || stick->f36 == 2 || stick->f40 == 0 || stick->f40 == 2) {
                if (joy->w588 == 3) {
                    if (ang <= 284 || ang >= 1764)
                        ang = 0;
                    else
                        ang -= 284;
                } else {
                    ang -= 227;
                    ang = JcMax(ang, 0);
                }
            }
            ang = JcMin(ang, 1024);
            dist = dist / 1024 * ang / 4096 << 12;
        }
    }
scale:
    if (four)
        JcScaleBy(&dist, track->scale);
    else
        JcScaleBy(&dist, stick->scale);
    if ((stick->f36 == 0 || stick->f40 == 0 || stick->f36 == 2 || stick->f40 == 2) && !aim && low
        && joy->w588 != 3 && !(joy->w24.hold)) {
        track->vel.z = 0;
        track->vel.x = JcSign(track->x) * dist;
    } else {
        JcVec vel, lim, fwd, side;
        int32_t cap, along, across;

        if (four) {
            if (HAS_SCOPE(obj)) {
                uint8_t *cam = P(view, 164);
                int32_t zoom; /* FORCED: single-use temporary; reads the zoom word between the two lim stores as retail does */

                lim.y = 294;
                zoom = W(cam, 4);
                lim.z = 4096;
                if (zoom == 0)
                    lim.x = W(cam, 12);
                else
                    lim = VEC(cam, 12);
                {
                    int32_t f = lim.x; /* FORCED: single-use temporary; loads lim.x first (retail register order) */

                    lim.y = lim.y * f / 827;
                }
            } else if (kind == 7) {
                lim.y = 256;
                lim.z = 3072;
            } else if (wide) {
                lim.y = 341;
                lim.z = 4096;
            } else {
                lim.y = 128;
                lim.z = 614;
            }
        } else {
            uint8_t *st;

            if (AIMING && (st = STATE, STANDING(st))) {
                if (dirBit((uint32_t *)st, 36)) {
                    lim.y = 4096;
                    lim.z = 4096;
                } else {
                    lim.y = 409;
                    lim.z = 4096;
                }
            } else {
                lim.y = 307;
                lim.z = 4096;
            }
        }
        lim.y = JcMin(lim.y, 4096);
        lim.z = JcMin(lim.z, 4096);
        cap = lim.z;
        lim.y = EGSMathFIXMul(lim.y, dist);
        lim.z = EGSMathFIXMul(lim.z, speed);
        if (dist && lim.y < 61)
            lim.y = 61;
        if (speed && lim.z < 61)
            lim.z = 61;
        vel = track->vel;
        fwd = track->dir;
        if (fwd.x == 0 && fwd.y == 0 && fwd.z == 0 && (vel.x || vel.y || vel.z)) {
            GTEMath_VectorNormal((uint32_t *)&vel, (uint32_t *)&fwd);
            fwd.x = -fwd.x;
            fwd.y = -fwd.y;
            fwd.z = -fwd.z;
        }
        side.x = fwd.z;
        side.y = 0;
        side.z = -fwd.x;
        JcDot(&along, &vel, &fwd);
        JcDot(&across, &vel, &side);
        if (along > dist)
            along = JcMax(along - lim.z, dist);
        else if (along >= 0)
            along = JcMin(along + lim.y, dist);
        else if (cap < 4096)
            along = JcMin(along + lim.z, lim.y);
        else
            along = lim.y;
        if (across > 0)
            across = JcMax(across - lim.y, 0);
        else if (across < 0)
            across = JcMin(across + lim.y, 0);
        fwd.x = EGSMathFIXMul(fwd.x, along);
        fwd.y = EGSMathFIXMul(fwd.y, along);
        fwd.z = EGSMathFIXMul(fwd.z, along);
        side.x = EGSMathFIXMul(side.x, across);
        side.y = EGSMathFIXMul(side.y, across);
        side.z = EGSMathFIXMul(side.z, across);
        track->vel.x = fwd.x + side.x;
        track->vel.y = fwd.y + side.y;
        track->vel.z = fwd.z + side.z;
    }
    angle.x = track->vel.z;
    angle.y = track->vel.x;
    angle.z = 0;
    if (abs(angle.x) > 4096)
        angle.x /= 4096;
    else
        angle.x = JcSign(angle.x);
    if (abs(angle.y) > 4096)
        angle.y /= 4096;
    else
        angle.y = JcSign(angle.y);
    if (!(joy->w24.invert))
        angle.x = -angle.x;
    if (joy->u492 == 3) {
        angle.y = 2048;
        snap = 1;
    }
    iJoystickUpdateTargetAngle(obj, &angle, snap);
    iJoystickAdjustCameraPitchAndDistance(obj);
    iJoystickAdjustCameraLag(obj);
    return 1;
}