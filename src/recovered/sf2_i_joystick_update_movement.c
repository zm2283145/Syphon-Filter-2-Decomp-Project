#include "sf/recovered.h"

/* iJoystickUpdateMovement (SF2 0x80051B04, 2288 bytes; SYPHON.MAP name, prototype 0x8005144C, 2196 B): player stick ->
 * movement mode (camera-relative move vector, mode 6 walk/none, 7 run, 8, 9/10 sidle, run-speed ramp at joy+524).
 * Port of the SF3 twin (SF3 0x80053064, also 2288 bytes, D:/Claude/SF3 claude-main src/recovered/i_joystick_update_movement.c,
 * itself a FORCED match): SF2's player record holds the joystick block at +220 and the camera at +224 (SF3 +244/+248);
 * everything else is unchanged. FORCED MATCH (2 constructs, kept from SF3, marked FORCED below and listed in forced_match):
 * JmFlip(&dot) takes dot's address only to keep it in the frame, and the facing word joy+492 is read through the JmJoy struct
 * view in JmFlip (a second access form) only for scheduling. Natural forms tried in SF2 (inline negate, ternary, struct view
 * everywhere without the address): 2296 bytes. No register hints, asm statements, volatile or extra flags. */

/* iJoystickUpdateMovement: player stick to movement mode */
typedef struct JmVec { int32_t x, y, z, pad; } JmVec; typedef struct JmSVec { int16_t x, y, z, pad; } JmSVec; typedef struct JmMat { int16_t m[3][3]; int32_t t[3]; } JmMat; extern JmVec sf_joystick_climb_dir_default_8010a3d0; extern void RotMatrixYXZ(JmSVec *r, JmMat *m); extern void iJoystickConvertBetweenXZCameraRelativeVectorAndXZWorldVector(uint8_t *camera, JmVec *in, JmVec *out, int32_t mode); extern uint8_t JmIsRun(uint8_t *obj) __asm__("iJoystickGobjIsInRegularOrFallingRunAnimation"); extern void CASRequestAction(int32_t id, int32_t action); extern void MovementGobjRegisterCharacterMovement(uint8_t *obj, JmVec *move, int32_t mode); extern uint8_t JmDirOff(uint8_t *obj) __asm__("JoystickIsDirInputDeactivated"); extern int abs(int); static inline int32_t dirBit(uint32_t *bits, int32_t idx) { uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { idx += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = idx >> 5; mask = 1u << (idx & 0x1f); return (bits[word] & mask) != 0; } static inline int32_t JmDot(JmVec *a, JmVec *b) { return EGSMathFIXMul(a->x, b->x) + EGSMathFIXMul(a->y, b->y) + EGSMathFIXMul(a->z, b->z); } /* FORCED: JmJoy is a second access form for the facing word (joy+492, read elsewhere as U(joy, 492)); the struct view  * (MEM_IN_STRUCT) lets the load schedule above the dot store as in retail. U(joy, 492) here: 2292 bytes. */ typedef struct JmJoy { uint8_t pad[492]; uint32_t facing; } JmJoy; /* FORCED: takes the address of dot only so dot lives in the frame (sw/negu/sw/lw at sp+144 like retail);  * 'if (U(joy, 492) >= 2) dot = -dot;' gives 2296 bytes. */ static inline void JmFlip(int32_t *v, uint8_t *joy) { if (((JmJoy *)joy)->facing >= 2) *v = -*v; } int32_t iJoystickUpdateMovement(uint8_t *obj)
{
    /* FORCED: two constructs from the SF3 twin - JmFlip(&dot) takes dot's address only to keep it in the frame; JmJoy struct view is a second access form of joy+492 used only for scheduling */
#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define U(o, n) (*(uint32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define VEC(o, n) (*(JmVec *)((o) + (n)))
#define STATE P(obj, 16)
#define FLAGS (*(uint32_t **)(obj + 16))
    JmVec move, dir, stick, drift, rot;
    uint8_t *joy, *camera, *track;
    int32_t speed, arm;
    uint32_t mode;
    uint8_t prev, type, back;

    arm = 0;
    joy = P(P(obj, 32), 220);
    camera = P(P(obj, 32), 224);
    move = sf_joystick_climb_dir_default_8010a3d0;
    prev = joy[529];
    track = joy + 100;
    if (!obj || !P(obj, 12) || !W(P(obj, 12), 344))
        return 0;
    {
    JmVec spin;

    spin.x = W(P(obj, 12), 208) / 4096;
    spin.y = W(P(obj, 12), 212) / 4096;
    spin.z = W(P(obj, 12), 216) / 4096;
    rot.x = (W(P(obj, 12), 192) + spin.x) & 0xfff;
    if (rot.x > 2048)
        rot.x -= 4096;
    rot.y = (W(P(obj, 12), 196) + spin.y) & 0xfff;
    if (rot.y > 2048)
        rot.y -= 4096;
    rot.z = (W(P(obj, 12), 200) + spin.z) & 0xfff;
    if (rot.z > 2048)
        rot.z -= 4096;
    }
    {
    JmSVec angles, tmp;
    JmMat matrix;

    memset(&tmp, 0, sizeof(JmSVec));
    tmp.x = rot.x;
    tmp.y = rot.y;
    tmp.z = rot.z;
    angles = tmp;
    RotMatrixYXZ(&angles, &matrix);
    dir.x = matrix.m[0][2];
    dir.y = matrix.m[1][2];
    dir.z = matrix.m[2][2];
    }
    stick = VEC(joy, 116);
    drift = VEC(joy, 236);
    if (STATE[12] == 8) {
        move = VEC(joy, 116);
        speed = W(joy, 132);
    } else if (W(joy, 116) || W(joy, 120) || W(joy, 124)) {
        iJoystickConvertBetweenXZCameraRelativeVectorAndXZWorldVector(camera, (JmVec *)(track + 16), &move, 1);
        speed = W(track, 32);
    } else if (W(joy, 524) > 0 && JmIsRun(obj)) {
        uint8_t *a = P(P(obj, 8), 12);

        move.x = H(a, 4);
        move.y = H(a, 10);
        move.z = H(a, 16);
        move.y = -move.y;
        if (move.y) {
            move.y = 0;
            GTEMath_VectorNormal((uint32_t *)&move, (uint32_t *)&move);
        }
        speed = 4096;
    } else {
        speed = 0;
        move.x = 0;
        move.y = 0;
        move.z = 0;
    }
    H(joy, 708) = move.x;
    H(joy, 710) = move.y;
    H(joy, 712) = move.z;
    if (W(camera, 308) == 10 || (*P(P(obj, 12), 352) == 1 && STATE[12] != 8) || !(move.x || move.y || move.z)) {
        mode = 6;
    } else {
        type = STATE[12];
        if (type == 8) {
            if (abs(stick.z) < 3850)
                mode = 7;
            else
                mode = 6;
        } else if (type == 1 || type == 2 || type == 9 || type == 4 || type == 10 || type == 12) {
            int32_t dot;

            dot = JmDot(&dir, &move);
            JmFlip(&dot, joy);
            back = dot < 3548;
            if (prev == 1 && W(joy, 580) == 0 && ((W(P(obj, 12), 340) & 0x2000000) || (drift.z >= -2633 && drift.z <= 2633)) && drift.x != 0) {
                if (!dirBit(FLAGS, 1))
                    CASRequestAction(H(obj, 2), 6);
                if (drift.x > 0)
                    mode = 10;
                else
                    mode = 9;
            } else if (W(P(obj, 12), 340) & 0x2000000) {
                mode = 6;
            } else if (prev == 1 && W(joy, 580) != 0 && back && !(W(joy, 500) == 2 || W(joy, 500) == 3)) {
                mode = 6;
            } else if (U(joy, 488) >= 2 ? U(joy, 492) < 2 : U(joy, 492) >= 2) {
                mode = 6;
            } else if (H(joy, 92) >= speed || (dirBit(FLAGS, 38) && dirBit(FLAGS, 20))) {
                mode = 7;
                arm = 2;
            } else if (U(joy, 492) < 2) {
                mode = 8;
            } else {
                mode = 7;
                arm = 3;
            }
        } else {
            mode = 6;
        }
    }
    MovementGobjRegisterCharacterMovement(obj, &move, mode);
    joy[528] = prev;
    if (arm == 0) {
        switch (mode) {
        case 7:
            joy[529] = 2;
            break;
        case 8:
            joy[529] = 3;
            break;
        case 6:
        default:
            joy[529] = 1;
            break;
        }
    } else {
        joy[529] = arm;
    }
    if (JmIsRun(obj)) {
        if (stick.x || stick.y || stick.z) {
            W(joy, 524) += 819;
            W(joy, 524) = speed < W(joy, 524) ? speed : W(joy, 524);
            if (W(joy, 524) > 4096)
                W(joy, 524) = 4096;
        } else if (!JmDirOff(obj)) {
            W(joy, 524) -= 1638;
            if (W(joy, 524) < 0)
                W(joy, 524) = 0;
        } else {
            W(joy, 524) = 0;
        }
    } else {
        int32_t kind = STATE[12];

        if ((kind == 1 || kind == 2) && (dirBit(FLAGS, 2) || (kind == 2 && dirBit(FLAGS, 3))) && U(joy, 492) < 2)
            W(joy, 524) = 1024;
        else
            W(joy, 524) = 0;
    }
    return 1;
}
