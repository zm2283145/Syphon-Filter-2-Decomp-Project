#include "sf/recovered.h"

/* iJoystickUpdateStrafeState: records the previous strafe state (+0x1F0) and picks the new one (+0x1F4): unless the controller type (+12 of the pad block) is 8, scans the first three of four 28-byte stick records for a non-zero direction (bit 7 of each word cleared on a stack copy through the tagged bit-array macro) with a non-zero vector, then sets 1 (found, or mode 3/4), the mode itself (2) or 3 when the strafe mode byte (+0x1A) is set; otherwise keeps a 2/3 state for pad types 1/2 when nothing was found, else clears it. The register-asm hint on st ($9) emits no instruction; it keeps the state block in t1 as retail does */
void iJoystickUpdateStrafeState(uint8_t *joy)
{
    #define BIT_CLEAR(ptr, idx) { \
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
            bits_[word_] &= ~mask_; \
        }
    /* Register hint: retail keeps the strafe state block in t1. */
    register uint8_t *st __asm__("$9") = *(uint8_t **)(*(uint8_t **)(joy + 0x20) + 0xDC);
    uint8_t found;
    int32_t i;
    int32_t *base;
    uint8_t mode;

    *(int32_t *)(st + 0x1F0) = *(int32_t *)(st + 0x1F4);
    found = 0;
    base = *(int32_t **)(st + 0x60);
    if ((*(uint8_t **)(joy + 0x10))[0xC] != 8) {
        for (i = 0; i < 4; i++) {
            int32_t *e = &base[i * 7];
            int32_t a = e[0], b = e[1];
            BIT_CLEAR(&a, 7);
            BIT_CLEAR(&b, 7);
            if (i != 3 && (a != 0 || b != 0) && (e[2] != 0 || e[3] != 0 || e[4] != 0)) {
                found = 1;
                break;
            }
        }
        mode = st[0x1A];
        if (mode != 0) {
            if (found || mode == 3 || mode == 4)
                *(int32_t *)(st + 0x1F4) = 1;
            else if (mode == 2)
                *(int32_t *)(st + 0x1F4) = mode;
            else
                *(int32_t *)(st + 0x1F4) = 3;
            return;
        }
        if (!found) {
            uint8_t c = (*(uint8_t **)(joy + 0x10))[0xC];
            if ((c == 1 || c == 2) && (*(int32_t *)(st + 0x1F4) == 2 || *(int32_t *)(st + 0x1F4) == 3))
                return;
        }
    }
    *(int32_t *)(st + 0x1F4) = 0;
}

void iJoystickUpdateLookState(const uint8_t *object)
{
    const uint8_t *owner =
        (const uint8_t *)(uintptr_t)*(const SfAddress *)(object + 0x20);
    uint8_t *input =
        (uint8_t *)(uintptr_t)*(const SfAddress *)(owner + 0xdc);
    *(uint32_t *)(input + 0x1f8) = 0;
}

void iJoystickConvertBetweenXZCameraRelativeVectorAndXZWorldVector(
    uint8_t *context, int32_t *local, int32_t *world, uint32_t mode)
{
    struct {
        int32_t x[4], y[4], z[4];
        volatile int16_t rotation[9];
        uint8_t pad[14];
    } scratch;
    register int32_t *input __asm__("$18") = local;
    register int32_t *output __asm__("$19") = world;
    register uint32_t direction __asm__("$16") = mode;
    register const volatile uint16_t *matrix __asm__("$2");
    register int32_t xX __asm__("$7");
    register int32_t yX __asm__("$6");
    register int32_t zX __asm__("$10");
    register int32_t xY __asm__("$5");
    register int32_t yY __asm__("$8");
    register int32_t zY __asm__("$9");
    register int32_t xZ __asm__("$4");
    register int32_t yZ __asm__("$3");
    register int32_t zZ __asm__("$2");
    register int32_t *xAxis __asm__("$6");
    register int32_t threshold __asm__("$5");
    register uint32_t finalMode __asm__("$3");

    __asm__ ("" : "=r"(input), "=r"(output), "=r"(direction)
                : "0"(input), "1"(output), "2"(direction));
    if ((uint8_t)direction == 1) {
        if (!input[0] && !input[2]) {
            output[0] = 0;
            output[1] = 0;
            output[2] = 0;
            return;
        }
    }
    if ((uint8_t)direction == 0 && !output[0] && !output[2]) {
        input[0] = 0;
        input[1] = 0;
        input[2] = 0;
        return;
    }

    matrix = **(const volatile uint16_t ***)context;
    __asm__ ("" : "=r"(matrix) : "0"(matrix));
#define SAVE_HALFWORD(v, i) do { \
        scratch.rotation[i] = v; \
        v = (uint32_t)v << 16; \
        __asm__ ("" : "=r"(v) : "0"(v) : "memory"); \
    } while (0)
    xX = matrix[0];
    SAVE_HALFWORD(xX, 0);
    yX = matrix[1];
    xX >>= 16;
    yX = -yX;
    SAVE_HALFWORD(yX, 1);
    zX = matrix[2];
    yX >>= 16;
    SAVE_HALFWORD(zX, 2);
    xY = matrix[3];
    zX >>= 16;
    xY = -xY;
    SAVE_HALFWORD(xY, 3);
    yY = matrix[4];
    xY >>= 16;
    SAVE_HALFWORD(yY, 4);
    zY = matrix[5];
    yY >>= 16;
    zY = -zY;
    SAVE_HALFWORD(zY, 5);
    xZ = matrix[6];
    zY >>= 16;
    SAVE_HALFWORD(xZ, 6);
    yZ = matrix[7];
    xZ >>= 16;
    yZ = -yZ;
    SAVE_HALFWORD(yZ, 7);
    zZ = matrix[8];
    yZ >>= 16;
    __asm__ ("" : "=r"(zZ), "=r"(yZ) : "0"(zZ), "1"(yZ));

    scratch.y[0] = yX;
    xAxis = scratch.x;
    __asm__ ("" : "=r"(xAxis) : "0"(xAxis));
    *(volatile int32_t *)&scratch.x[1] = xY;
    if (xY < 0)
        xY = -xY;
    threshold = xY < 2896;
    __asm__ ("" : "=r"(threshold) : "0"(threshold) : "memory");
    scratch.x[0] = xX;
    scratch.x[2] = xZ;
    scratch.y[1] = yY;
    scratch.y[2] = yZ;
    scratch.z[0] = zX;
    scratch.z[1] = zY;
    __asm__ ("" : : : "memory");
    SAVE_HALFWORD(zZ, 8);
    scratch.z[2] = zZ >> 16;
#undef SAVE_HALFWORD
    if (!threshold) {
        __asm__ ("" : : : "$5");
        if (zY != 0) {
            scratch.z[1] = 0;
            GTEMath_VectorNormal((uint32_t *)scratch.z, (uint32_t *)scratch.z);
        }
        scratch.x[1] = 0;
        scratch.x[0] = scratch.z[2];
        scratch.x[2] = -scratch.z[0];
    } else {
        if (*(volatile int32_t *)&scratch.x[1] != 0) {
            scratch.x[1] = 0;
            GTEMath_VectorNormal((uint32_t *)xAxis, (uint32_t *)xAxis);
        }
        scratch.z[1] = 0;
        scratch.z[0] = -scratch.x[2];
        scratch.z[2] = scratch.x[0];
    }
    finalMode = (uint8_t)direction;
    __asm__ ("" : "=r"(finalMode) : "0"(finalMode));
    if (finalMode == 1) {
        register int32_t next __asm__("$4");
        register int32_t scale __asm__("$5");
        register int32_t product __asm__("$2");
        product = EGSMathFIXMul(scratch.x[0], input[0]);
        next = scratch.x[1];
        scale = input[0];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        scratch.x[0] = product;
        product = EGSMathFIXMul(next, scale);
        next = scratch.x[2];
        __asm__ ("" : "=r"(next), "=r"(product) : "0"(next), "1"(product));
        scratch.x[1] = product;
        product = EGSMathFIXMul(next, input[0]);
        next = scratch.z[0];
        __asm__ ("" : "=r"(next), "=r"(product) : "0"(next), "1"(product));
        scratch.x[2] = product;
        product = EGSMathFIXMul(next, input[2]);
        next = scratch.z[1];
        scale = input[2];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        scratch.z[0] = product;
        product = EGSMathFIXMul(next, scale);
        next = scratch.z[2];
        __asm__ ("" : "=r"(next), "=r"(product) : "0"(next), "1"(product));
        scratch.z[1] = product;
        product = EGSMathFIXMul(next, input[2]);
        scratch.z[2] = product;
        output[0] = scratch.x[0] + scratch.z[0];
        output[1] = scratch.x[1] + scratch.z[1];
        output[2] = scratch.x[2] + scratch.z[2];
    } else {
        register int32_t x __asm__("$16");
        register int32_t y __asm__("$17");
        register int32_t product __asm__("$2");
        register int32_t next __asm__("$4");
        register int32_t scale __asm__("$5");
        int32_t z;
        product = EGSMathFIXMul(output[0], scratch.x[0]);
        next = output[1];
        scale = scratch.x[1];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        x = product;
        product = EGSMathFIXMul(next, scale);
        next = output[2];
        scale = scratch.x[2];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        y = product;
        z = EGSMathFIXMul(next, scale);
        x += y;
        x += z;
        input[0] = x;
        input[1] = 0;
        product = EGSMathFIXMul(output[0], scratch.z[0]);
        next = output[1];
        scale = scratch.z[1];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        x = product;
        product = EGSMathFIXMul(next, scale);
        next = output[2];
        scale = scratch.z[2];
        __asm__ ("" : "=r"(next), "=r"(scale), "=r"(product) : "0"(next), "1"(scale), "2"(product));
        y = product;
        z = EGSMathFIXMul(next, scale);
        x += y;
        x += z;
        input[2] = x;
    }
}

/* Adapted from the SF3 project's MIT-licensed matching C. */
int32_t iJoystickGobjIsInRegularOrFallingRunAnimation(uint8_t *object)
{
    uint8_t *animation = *(uint8_t **)(object + 0x10);
    uint32_t type = animation[0x0c];
    register int32_t result __asm__("$5") = 0;
    register uint32_t one __asm__("$6") = 1;

    if (type == one || type == 10) {
        register uintptr_t aligned __asm__("$4") = (uintptr_t)animation;
        register int32_t bit __asm__("$3") = 3;
        uint32_t offset = aligned & 3;
        int32_t word_index;
        uint32_t word;
        if (offset) {
            register uint32_t shifted __asm__("$2") = offset << 3;
            __asm__ volatile ("" : "+r" (shifted));
            bit = shifted + 3;
            aligned &= ~(uintptr_t)3;
        }
        word_index = bit >> 5;
        bit &= 31;
        word = *(uint32_t *)(aligned + word_index * 4);
        if (word & (one << bit))
            result = 1;
    }
    return result;
}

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

void iJoystickHandleTransitionToCameraBehindTheBack(uint8_t *joy)
{
    struct vec4 { int x, y, z, w; } v;
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(joy + 32) + 220);
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(joy + 32) + 224);
    if (*(int *)(cam + 588) != 5) {
        *(int *)(cam + 24) &= ~4;
        return;
    }
    if (*(int *)(cam + 584) == 1 && cam[529] != 1 && *(unsigned int *)(cam + 492) < 2 && !info[4762]) {
        *(int *)(cam + 24) |= 4;
        v = *(struct vec4 *)(*(uint8_t **)(joy + 12) + 128);
        *(short *)(cam + 732) = v.y;
    }
}

/* iJoystickUpdateTargetAngle (0x80053664): port of the SF3 routine. Updates the camera target
 * angles from the joystick delta, wraps each axis with a nested inline helper, and re-targets or
 * shifts the camera. SF2 keeps the joystick block at +0xDC/+0xE0 (SF3: +0xF4/+0xF8). */
typedef struct { int32_t vx, vy, vz, pad; } SfJsVec; extern void CameraSetTarget(void *a, void *b); extern void CameraShiftTarget(void *a, void *b); extern void iJoystickResetRotationInfo(uint8_t *js, SfJsVec *ang); extern void iJoystickUpdateRotationInfo(uint8_t *js, SfJsVec *ang); void iJoystickUpdateTargetAngle(uint8_t *obj, SfJsVec *delta, uint8_t force)
{
    uint8_t *p = *(uint8_t **)(obj + 0x20);
    uint8_t *js = *(uint8_t **)(p + 0xDC);
    uint8_t *cam = *(uint8_t **)(p + 0xE0);
    auto inline void wrap(int32_t *a);
    auto inline void wrap(int32_t *a) { *a &= 0xFFF; if (*a > 0x800) *a -= 0x1000; }
    SfJsVec ang;
    SfJsVec scale;
    SfJsVec cur;
    int32_t diff;
    int32_t mode;

    cur = *(SfJsVec *)(*(uint8_t **)(obj + 0xC) + 0x80);
    if (*(int32_t *)(js + 0x234) != 0 || *(int32_t *)(js + 0x238) != 0 || *(int32_t *)(js + 0x23C) != 0)
        ang = *(SfJsVec *)(js + 0x224);
    else
        ang = cur;

    mode = *(int32_t *)(js + 0x24C);
    if (mode == 1) {
        if (*(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x8E0) == 0)
            ang.vx = *(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x918);
        else
            ang = *(SfJsVec *)(*(uint8_t **)(cam + 0xA4) + 0x918);
    } else if ((uint32_t)(mode - 2) < 2) {
        scale.vx = 1;
        scale.vy = 1;
        scale.vz = 0;
        *(SfJsVec *)(cam + 0xB0) = *delta;
        *(SfJsVec *)(cam + 0xC4) = scale;
        *(uint8_t *)(cam + 0xD4) = 1;
        CameraShiftTarget(*(uint8_t **)(cam + 0xA4) + 0x8DC, cam + 0xA8);
        if (*(int32_t *)(js + 0x24C) == 3) {
            if (*(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x8E0) == 0)
                ang.vx = *(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x918);
            else
                ang = *(SfJsVec *)(*(uint8_t **)(cam + 0xA4) + 0x918);
        } else {
            ang = cur;
        }
    } else if ((uint32_t)(mode - 4) < 2) {
        int32_t sub = *(int32_t *)(js + 0x248);
        if (sub == 1) {
            if ((*(uint8_t *)(js + 0x211) != sub
                 || (uint32_t)(*(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) - 1) >= 2
                 || *(uint8_t *)(cam + 0x129A) != 0)
                && !(*(int32_t *)(js + 0x18) & 4)
                && ((uint32_t)(*(int32_t *)(js + 0x1F4) - 2) >= 2
                    || (*(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 1
                        && *(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 2
                        && *(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 9))) {
                ang = *(SfJsVec *)(*(uint8_t **)(obj + 0xC) + 0x80);
                if (*(uint32_t *)(js + 0x1EC) >= 2) {
                    ang.vy += 0x800;
                    wrap(&ang.vy);
                }
            } else {
                uint8_t *c = *(uint8_t **)(cam + 0xA4);
                if (*(int32_t *)(c + 0x8E0) == 0)
                    ang.vx = *(int32_t *)(c + 0x918);
                else
                    ang = *(SfJsVec *)(c + 0x918);
            }
        } else if (sub == 3) {
            uint8_t *c = *(uint8_t **)(cam + 0xA4);
            if (*(int32_t *)(c + 0x8E0) == 0)
                ang.vx = *(int32_t *)(c + 0x918);
            else
                ang = *(SfJsVec *)(c + 0x918);
        }
        ang.vx += delta->vx;
        wrap(&ang.vx);
        ang.vy += delta->vy;
        wrap(&ang.vy);
        ang.vz += delta->vz;
        wrap(&ang.vz);
        if (*(int32_t *)(js + 0x18) & 4) {
            diff = *(int16_t *)(js + 0x2DC) - ang.vy;
            wrap(&diff);
            if (*(uint8_t *)(js + 0x211) != 1 && diff != 0) {
                int32_t a, b;
                a = diff;
                if (a > 0)
                    a = 1;
                else
                    a >>= 31;
                b = delta->vy;
                if (b > 0)
                    b = 1;
                else
                    b >>= 31;
                if (a == b)
                    goto done;
            }
            *(int32_t *)(js + 0x18) &= ~4;
        done:;
        }
        if (*(int32_t *)(js + 0x24C) == 5) {
            scale.vx = 1;
            scale.vy = 1;
            scale.vz = 0;
            *(SfJsVec *)(cam + 0xB0) = ang;
            *(SfJsVec *)(cam + 0xC4) = scale;
            *(uint8_t *)(cam + 0xD4) = 1;
            CameraSetTarget(*(uint8_t **)(cam + 0xA4) + 0x8DC, cam + 0xA8);
        }
    }
    if (*(int32_t *)(js + 0x24C) != *(int32_t *)(js + 0x248))
        force = 1;
    if (!force)
        iJoystickUpdateRotationInfo(js, &ang);
    else
        iJoystickResetRotationInfo(js, &ang);
}

void iJoystickAdjustCameraPitchAndDistance(uint8_t *joy)
{
    struct q { int v[4]; };
    struct mv { struct q a; struct q b; };
    extern struct q sf_joystick_camera_move_8010a3f0;
    extern void CameraSetTarget(uint8_t *, uint8_t *);
    extern void CameraSetMoveValue(uint8_t *, uint8_t *, int, uint8_t *);
    uint8_t *p = *(uint8_t **)(joy + 32);
    uint8_t *cam = *(uint8_t **)(p + 224);

    if (*(uint32_t *)(*(uint8_t **)(p + 220) + 492) >= 2
        && (*(int *)(cam + 308) == 0 || *(int *)(cam + 308) == 3)) {
        uint8_t *move;
        uint8_t *ref;
        int dist;
        GameCameraCurrentModeGetDefaultDistance(cam, (uint32_t *)&dist);
        move = cam + 168;
        ref = *(uint8_t **)(cam + 164) + 1944;
        dist /= 2;
        *(int *)(move + 8) = dist;
        move[44] = 0;
        CameraSetTarget(ref, move);
    }
    if (*(int *)(cam + 308) == 0) {
        uint8_t *move = cam + 168;
        struct mv m;
        m.a = sf_joystick_camera_move_8010a3f0;
        m.b.v[0] = 1;
        m.b.v[1] = 0;
        m.b.v[2] = 0;
        *(struct q *)(move + 8) = m.a;
        *(struct q *)(move + 28) = m.b;
        move[44] = 0;
        CameraSetMoveValue(*(uint8_t **)(cam + 164) + 2424, *(uint8_t **)(cam + 164) + 2456, *(int *)(*(uint8_t **)(cam + 164) + 2272), move);
    }
}

/* iJoystickAdjustCameraLag: Blends the joystick camera position and target toward their desired values, with lag reduced while the player is turning or aiming. */
void iJoystickAdjustCameraLag(uint8_t *joy)
{
    struct q { int32_t v[4]; };
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        if ((uint32_t)bits_ & 3) { \
            index_ += ((uint32_t)bits_ & 3) << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern struct q sf_joystick_climb_dir_default_8010a3d0;
    extern uint8_t iJoystickIsThereAnyDirectionalInput(uint8_t *joy);
    extern void CameraSetMoveValue(uint8_t *, uint8_t *, int, uint8_t *);
    extern void gameCameraSetFollowMaxAcceleration(uint8_t *cam, struct q *a, struct q *b, struct q *c, int32_t e);
    extern void gameCameraSetFollowSpringiness(uint8_t *cam, struct q *v, struct q *s, struct q *c, struct q *m, int32_t e);
    struct q accel;
    struct q accelMask;
    struct q spring;
    struct q springMask;
    struct q flags;
    struct q v;
    struct q w;
    uint8_t *p = *(uint8_t **)(joy + 32);
    uint8_t *st = *(uint8_t **)(p + 220);
    uint8_t *cam = *(uint8_t **)(p + 224);

    if (*(int32_t *)(st + 492) == 3)
        *(uint32_t *)(st + 24) |= 2;
    if ((*(uint32_t *)(st + 24) & 2) &&
        (iJoystickIsThereAnyDirectionalInput(joy) || *(int32_t *)(st + 484) != *(int32_t *)(st + 480) ||
         (uint8_t)((*(uint8_t **)(joy + 16))[12] - 1) >= 2))
        *(uint32_t *)(st + 24) &= ~2;
    if (*(uint32_t *)(st + 472) < 2) {
        accelMask = sf_joystick_climb_dir_default_8010a3d0;
        springMask = sf_joystick_climb_dir_default_8010a3d0;
        if ((*(uint32_t *)(st + 24) & 2) || BIT_ARRAY_TEST(*(uint8_t **)(joy + 16), 36)) {
            accel.v[0] = -1; accel.v[1] = -1; accel.v[2] = -1;
            accelMask.v[0] = 1; accelMask.v[1] = 1; accelMask.v[2] = 1;
            if (*(uint32_t *)(st + 24) & 2) { spring.v[0] = 0x600; spring.v[1] = 0x600; spring.v[2] = 0x600; } else { spring.v[0] = 0x8CC; spring.v[1] = 0x8CC; spring.v[2] = 0x8CC; }
            springMask.v[0] = 1; springMask.v[1] = 1; springMask.v[2] = 1;
            if (*(uint32_t *)(st + 24) & 2) { flags.v[0] = 1; flags.v[1] = 1; flags.v[2] = 0; } else { flags.v[0] = 0; flags.v[1] = 1; flags.v[2] = 0; }
            v.v[0] = 0x18E000; v.v[1] = 0x18E000;
            v.v[2] = 0;
            *(struct q *)(cam + 176) = v;
            *(struct q *)(cam + 196) = flags;
            cam[212] = 0;
            CameraSetMoveValue(*(uint8_t **)(cam + 164) + 0x9B8, *(uint8_t **)(cam + 164) + 0x9E8, *(int32_t *)(*(uint8_t **)(cam + 164) + 0x8E0), cam + 168);
            v.v[0] = -1; v.v[1] = -1;
            v.v[2] = 0;
            *(struct q *)(cam + 176) = v;
            *(struct q *)(cam + 196) = flags;
            cam[212] = 0;
            CameraSetMoveValue(*(uint8_t **)(cam + 164) + 0x9C8, *(uint8_t **)(cam + 164) + 0x9F8, *(int32_t *)(*(uint8_t **)(cam + 164) + 0x8E0), cam + 168);
            w.v[0] = 0x1000; w.v[1] = 0x1000;
            w.v[2] = 0;
            *(struct q *)(cam + 176) = w;
            *(struct q *)(cam + 196) = flags;
            cam[212] = 0;
            CameraSetMoveValue(*(uint8_t **)(cam + 164) + 0x9D8, *(uint8_t **)(cam + 164) + 0xA08, *(int32_t *)(*(uint8_t **)(cam + 164) + 0x8E0), cam + 168);
        } else if (st[0x211] == 1) {
            spring.v[0] = 0x733;
            spring.v[1] = 0;
            spring.v[2] = 0x733;
            springMask.v[0] = 1;
            springMask.v[1] = 0;
            springMask.v[2] = 1;
        }
        if (accelMask.v[0] || accelMask.v[1] || accelMask.v[2])
            gameCameraSetFollowMaxAcceleration(cam, &accel, &accel, &accelMask, 0);
        if (springMask.v[0] || springMask.v[1] || springMask.v[2])
            gameCameraSetFollowSpringiness(cam, &spring, 0, &spring, &springMask, 0);
    }
#undef BIT_ARRAY_TEST
}

void JoystickSetFlightControls(char *gobj, int flag)
{
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    extern struct { int a, b; unsigned int flags; char pad[56]; } gMpGameInfo[];
    int player = gobj == gPlayerInfo[0].gobj ? 0 : gobj == gPlayerInfo[1].gobj ? 1 : -1;
    unsigned int *joystick = *(unsigned int **)(*(char **)(gobj + 0x20) + 0xdc);
    joystick[6] = (joystick[6] & ~1) | (flag & 1);
    gMpGameInfo[player].flags = (gMpGameInfo[player].flags & ~0x200) | ((flag & 1) << 9);
}

void iJoystickUpdateFlightControls(uint8_t *joystick)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFlightVector;
    typedef struct {
        SfFlightVector target;
        int32_t unknown_10[5];
        int32_t mode_24;
        int32_t mode_28;
        SfFlightVector current;
    } SfFlightControls;
    extern void EGSMathFIX_VectorClipToLength(SfFlightVector *vector, int32_t length, SfFlightVector *out);
    SfFlightControls *fc = (SfFlightControls *)(*(uint8_t **)(*(uint8_t **)(joystick + 32) + 220) + 400);
    SfFlightVector delta;

    if (fc->target.vx != 0 || fc->target.vy != 0 || fc->target.vz != 0 ||
        fc->current.vx != 0 || fc->current.vy != 0 || fc->current.vz != 0) {
        if ((fc->mode_24 == 0 || fc->mode_24 == 2) && (fc->mode_28 == 0 || fc->mode_28 == 2)) {
            fc->current = fc->target;
        } else {
            delta.vx = fc->target.vx - fc->current.vx;
            delta.vy = fc->target.vy - fc->current.vy;
            delta.vz = fc->target.vz - fc->current.vz;
            EGSMathFIX_VectorClipToLength(&delta, 1638, &delta);
            fc->current.vx += delta.vx;
            fc->current.vy += delta.vy;
            fc->current.vz += delta.vz;
        }
    }
}

void iJoystickResetRotationInfo(char *joystick, int *rotation)
{
    struct vec4 { int w[4]; };
    extern void EGSGeometry_AngleToVectorYX(int *, char *);
    if (rotation) {
        *(struct vec4 *)(joystick + 0x224) = *(struct vec4 *)rotation;
        EGSGeometry_AngleToVectorYX(rotation, joystick + 0x234);
    }
    *(int *)(joystick + 0x214) = 0;
    *(int *)(joystick + 0x218) = *(int *)(joystick + 0x228);
    *(int *)(joystick + 0x21c) = 0;
    *(int *)(joystick + 0x220) = *(int *)(joystick + 0x228);
}

void iJoystickUpdateRotationInfo(char *joystick, int *rotation)
{
    struct vec4 { int w[4]; };
    extern void EGSGeometry_AngleToVectorYX(int *, char *);
    int delta;
    *(int *)(joystick + 0x218) = *(int *)(joystick + 0x228);
    *(int *)(joystick + 0x214) = *(int *)(joystick + 0x21c);
    if (rotation)
        *(int *)(joystick + 0x220) = rotation[1];
    delta = (-*(int *)(joystick + 0x218) + *(int *)(joystick + 0x220)) & 0xfff;
    *(int *)(joystick + 0x21c) = delta;
    if (delta > 2048)
        *(int *)(joystick + 0x21c) = delta - 4096;
    if (rotation) {
        *(struct vec4 *)(joystick + 0x224) = *(struct vec4 *)rotation;
        EGSGeometry_AngleToVectorYX(rotation, joystick + 0x234);
    }
}

void iJoystickGobjPrepareGetBehind(char *gobj)
{
    struct vec4 { int w[4]; };
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void iJoystickResetRotationInfo(int, struct vec4 *);
    struct vec4 rotation;
    int info;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        info = *(int *)(*(char **)(gobj + 0x20) + 0xdc);
        rotation = *(struct vec4 *)(*(char **)(gobj + 12) + 0x80);
        iJoystickResetRotationInfo(info, &rotation);
    }
}

/* iJoystickUpdateRetreatState: Updates the joystick retreat state from the stick position, the camera block and the player's action flags. */
void iJoystickUpdateRetreatState(uint8_t *gobj)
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
    struct v4 { int32_t a, b, c, d; };
    uint8_t *info = *(uint8_t **)(gobj + 32);
    register uint8_t *joy asm("$6") = *(uint8_t **)(info + 220);
    uint8_t *cam = *(uint8_t **)(info + 224);
    uint32_t old = *(uint32_t *)(joy + 492);
    struct v4 s = *(struct v4 *)(joy + 296);
    uint8_t *sub = joy + 280;
    uint32_t state;
    register int32_t lo asm("$4");
    int32_t hi;

    if (joy[529] != 1 && BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 1))
        state = 0;
    lo = -2633;
    hi = 2633;
    do {
        if (*(uint32_t *)(joy + 492) >= 2 && *(int32_t *)(joy + 504) == 3) {
            state = 4;
            if (old == 5)
                state = 5;
        } else {
            state = 0;
            if ((uint32_t)((*(uint8_t **)(gobj + 16))[12] - 1) < 2 && *(int32_t *)(cam + 308) == 0 && joy[26] == 0) {
                if (s.a || s.b || s.c) {
                    if (old < 2) {
                        if (s.c >= lo) {
                            state = 0;
                            break;
                        }
                    } else {
                        if (s.c > hi) {
                            state = 0;
                            break;
                        }
                    }
                    if (old == 1) {
                        *(int32_t *)(sub + 52) = -1;
                        state = 2;
                    } else if (old == 2) {
                        if (*(int32_t *)(sub + 52) < -2) {
                            state = 4;
                        } else {
                            *(int32_t *)(sub + 52) = *(int32_t *)(sub + 52) - 1;
                            state = 2;
                        }
                    } else {
                        state = 5;
                        if (old == 4)
                            state = 4;
                    }
                } else {
                    state = 1;
                    if (old == 2)
                        state = 3;
                }
            }
        }
    } while (0);
    *(uint32_t *)(joy + 488) = old;
    *(uint32_t *)(joy + 492) = state;
#undef BIT_ARRAY_TEST
}

/* The extractor takes the tagged-bit helper from the function declaration line.
 * The initial rotation matrix shares its stack space with the camera vectors. */
static inline int32_t dirBit(void *ptr, int32_t idx) { uint32_t *bits = (uint32_t *)ptr; int32_t index = idx; uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = index >> 5; mask = 1u << (index & 0x1f); return (bits[word] & mask) != 0; } void iJoystickUpdateMovementDirection(uint8_t *obj)
{
    typedef struct {
        int x, y, z, pad;
    } Vec;
    typedef struct {
        short x, y, z, pad;
    } ShortVec;
    typedef struct {
        short m[3][3];
        short pad;
        int t[3];
    } Matrix;
    typedef struct {
        int state[2];
        Vec move, face, last;
    } Motion;
    extern uint8_t *gPlayerInfo, *gOtherPlayerInfo;
    extern uint8_t statusTable[];
    extern Vec D_8010A400;
    extern Matrix *RotMatrixYXZ(ShortVec *, Matrix *);
    extern void GameCameraGetDirectionToTarget(uint8_t *, int32_t *);
    extern void OuterProduct12(Vec *, Vec *, Vec *);
#define P(o, n) (*(uint8_t **)((o) + (n)))
#define W(o, n) (*(int32_t *)((o) + (n)))
#define H(o, n) (*(int16_t *)((o) + (n)))
#define STATE P(obj, 16)
#define BIT(n) dirBit(STATE, n)
#define COPYTO(v, p)                                                                                       \
    {                                                                                                      \
        H(joy, p) = v.x;                                                                                   \
        H(joy, p + 2) = v.y;                                                                               \
        H(joy, p + 4) = v.z;                                                                               \
    }
#define COPYFROM(v, p)                                                                                     \
    {                                                                                                      \
        v.x = H(joy, p);                                                                                   \
        v.y = H(joy, p + 2);                                                                               \
        v.z = H(joy, p + 4);                                                                               \
    }
#define NEG(v, u)                                                                                          \
    {                                                                                                      \
        v.x = -u.x;                                                                                        \
        v.y = -u.y;                                                                                        \
        v.z = -u.z;                                                                                        \
    }
#define NONZERO(v) (v.x || v.y || v.z)
#define V(v) ((uint32_t *)&(v))
#define MATRIX(a, m)                                                                                       \
    {                                                                                                      \
        ShortVec angles, tmp;                                                                              \
        memset(&tmp, 0, 8);                                                                                \
        tmp.x = a.x;                                                                                       \
        tmp.y = a.y;                                                                                       \
        tmp.z = a.z;                                                                                       \
        angles = tmp;                                                                                      \
        RotMatrixYXZ(&angles, &m);                                                                         \
    }
    uint8_t *joy = P(P(obj, 32), 220);
    uint8_t *camera = P(P(obj, 32), 224);
    Motion *motion;
    Vec rot, front, right;
    union {
        Matrix matrix;
        struct {
            Vec dir, angle;
        } v;
    } work;
    Motion *initial;
    if (!obj || !P(obj, 12) || !(initial = (Motion *)P(P(obj, 12), 344)))
        return;
    motion = initial;
    rot = *(Vec *)(joy + 548);
    rot.x = 0;
    rot.z = 0;
    {
        MATRIX(rot, work.matrix);
        front.x = work.matrix.m[0][2];
        front.y = work.matrix.m[1][2];
        front.z = work.matrix.m[2][2];
        right.x = front.z;
        right.y = 0;
        right.z = -front.x;
    }
    if ((uint8_t)iJoystickGobjShouldAllowTurning(obj)) {
        if (BIT(32)) {
            COPYFROM(motion->face, 600);
        } else if (STATE[12] != 4 && !BIT(12) && !BIT(23) && !BIT(15) && STATE[12] != 17 && !BIT(34) &&
                   !(P(obj, 12) && P(P(obj, 12), 352) && *P(P(obj, 12), 352) == 1) &&
                   !(STATE[12] == 9 && BIT(10) && joy[529] == 1)) {
            if (W(joy, 588) == 1 || W(joy, 588) == 3) {
                if (NONZERO(motion->move))
                    motion->face = motion->move;
                else if (W(joy, 588) == 3)
                    motion->face = front;
                else if (W(joy, 472) == 2) {
                    int mode = obj == gPlayerInfo || obj == gOtherPlayerInfo
                                   ? W(P(obj, 32), 204)
                                   : (*(uint16_t *)(gameObjectsInfo + H(obj, 2) * 76 + 36) & 63);
                    int skip = 0;
                    if (mode == 0 || mode == 19 || mode == 20 || !statusTable[mode * 36] || mode == 22 ||
                        mode == 23)
                        skip = 1;
                    if (!skip) {
                        Vec cross;
                        int dot;
                        int dotResult[2];
                        GameCameraGetDirectionToTarget(camera, &work.v.dir.x);
                        dot = EGSMathFIXMul(motion->face.x, work.v.dir.x) +
                              EGSMathFIXMul(motion->face.y, work.v.dir.y) +
                              EGSMathFIXMul(motion->face.z, work.v.dir.z);
                        dotResult[0] = dot;
                        if (dot < 0) {
                            work.v.angle = D_8010A400;
                            if (work.v.dir.y) {
                                work.v.dir.y = 0;
                                GTEMath_VectorNormal(V(work.v.dir), V(work.v.dir));
                            }
                            OuterProduct12(&work.v.dir, &motion->face, &cross);
                            if (cross.y) {
                                Matrix transform;
                                if (cross.y < 0)
                                    work.v.angle.y = -work.v.angle.y;
                                {
                                    register uint8_t *matrix __asm__("$4");
                                    MATRIX(work.v.angle, transform);
                                    /* Retail recomputes the address instead of caching it across
                                     * RotMatrixYXZ. */
                                    __asm__("la %0,%1" : "=r"(matrix) : "m"(transform));
                                    ApplyMatrixLV(matrix, V(work.v.dir), V(motion->face));
                                }
                            }
                        }
                        /* Preserve the dot-product spill in the branch delay slot. */
                        __asm__("" : : "m"(dotResult[0]));
                    }
                }
                if (STATE[12] == 9 || BIT(10)) {
                    if (W(joy, 500) == 2) {
                        NEG(motion->face, right);
                    } else if (W(joy, 500) == 3)
                        motion->face = right;
                }
            } else if (!(W(joy, 24) & 4))
                motion->face = front;
        }
    }
    if (W(joy, 588) == 5 && !(W(joy, 24) & 4) && NONZERO(motion->move)) {
        if ((uint32_t)W(joy, 492) < 2)
            motion->move = front;
        else
            NEG(motion->move, front);
    }
    COPYTO(motion->move, 716);
    COPYTO(motion->face, 724);
    if ((W(P(obj, 12), 340) & 0x4000002) == 0x4000002 && joy[529] != 1 && !BIT(1) &&
        !(uint8_t)JoystickIsDirInputDeactivated(obj)) {
        COPYFROM(work.v.angle, 700);
        EGSGeometry_VectorProjectOnPlane(V(motion->face), V(work.v.angle), V(motion->face));
        GTEMath_VectorNormal(V(motion->face), V(motion->face));
        EGSGeometry_VectorProjectOnPlane(V(motion->move), V(work.v.angle), V(motion->move));
        GTEMath_VectorNormal(V(motion->move), V(motion->move));
    }
    if (NONZERO(motion->move))
        motion->last = motion->move;
#undef MATRIX
#undef V
#undef NONZERO
#undef NEG
#undef COPYFROM
#undef COPYTO
#undef BIT
#undef STATE
#undef H
#undef W
#undef P
}

/* iJoystickHandleLongJump: long-jump request for a player at a grab edge: clears jump flag 8 (+0x18 of the jump record at +0x20 -> +0xDC); when type bit 35 is set, control flag 0x40000 (+0x154) is set, the jump vector (+0x2C4) is nonzero and the forward edge test passes, it takes the stick vector (when strafing and nonzero) or the frame facing (y negated) as the direction, aligns it with the stored jump direction (+0x260, flipped when the XZ dot product is negative) or tests it against the grab edge normal, and when the dot product reaches 0x800 flattens and normalises it, stores it at +0x258, sets flag 8, releases the taser pause for weapon 18 and requests action 109. Fresh C; the direction and its dot product share one stack record (retail keeps the dot product in memory right after the vector) */
void iJoystickHandleLongJump(uint8_t *gobj)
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
    typedef struct { int32_t x, y, z, pad; } SfLjVec;
    typedef struct { SfLjVec dir; int32_t dot; } SfLjDir;
    extern uint8_t sfEdge(uint8_t *gobj, int32_t dir, int32_t flag) __asm__("FriendlyGobjEdgeProcess");
    extern int32_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *gobj);
    extern void sfNormal(SfLjVec *in, SfLjVec *out) __asm__("GTEMath_VectorNormal");
    extern void sfAction(int16_t id, int32_t action) __asm__("CASRequestAction");
    extern int16_t particleTaserState;
    uint8_t *jmp = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 220);
    SfLjVec stick;
    SfLjDir jd;
    SfLjVec v;
    int32_t *edge;
    int16_t *f;
    uint8_t ok;

    *(uint32_t *)(jmp + 24) &= ~8;
    if (BIT_ARRAY_TEST(*(uint8_t **)(gobj + 16), 35) && (*(uint32_t *)(*(uint8_t **)(gobj + 12) + 340) & 0x40000)
        && (*(int16_t *)(jmp + 708) != 0 || *(int16_t *)(jmp + 710) != 0 || *(int16_t *)(jmp + 712) != 0)
        && sfEdge(gobj, 3, 0)) {
        ok = 0;
        stick = *(SfLjVec *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 8);
        sfEdge(gobj, 3, 1);
        edge = EdgeGobjGetUpdatedGrabEdge(gobj);
        if ((uint8_t)JoystickGobjIsStrafeKeyPressedAndInPureStrafe(gobj) && (stick.x != 0 || stick.y != 0 || stick.z != 0)) {
            jd.dir = stick;
        } else {
            f = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
            jd.dir.x = f[2];
            jd.dir.y = f[5];
            jd.dir.z = f[8];
            jd.dir.y = -jd.dir.y;
        }
        if (*(int16_t *)(jmp + 608) != 0 || *(int16_t *)(jmp + 610) != 0 || *(int16_t *)(jmp + 612) != 0) {
            v.x = *(int16_t *)(jmp + 608);
            v.y = *(int16_t *)(jmp + 610);
            v.z = *(int16_t *)(jmp + 612);
            
jd.dot = EGSMathFIXMul(jd.dir.x, v.x) + EGSMathFIXMul(jd.dir.z, v.z);

            jd.dir = v;
            if (jd.dot < 0) {
                jd.dot = -jd.dot;
                jd.dir.x = -jd.dir.x;
                jd.dir.y = -jd.dir.y;
                jd.dir.z = -jd.dir.z;
            }
            if (jd.dot >= 2048)
                goto edgetest;
        } else {
        edgetest:
            
jd.dot = EGSMathFIXMul(jd.dir.x, edge[8]) + EGSMathFIXMul(jd.dir.z, edge[10]);

            ok = jd.dot >= 2048;
        }
        if (ok) {
            if (jd.dir.y != 0) {
                jd.dir.y = 0;
                sfNormal(&jd.dir, &jd.dir);
            }
            *(uint32_t *)(jmp + 24) |= 8;
            *(int16_t *)(jmp + 600) = jd.dir.x;
            *(int16_t *)(jmp + 602) = jd.dir.y;
            *(int16_t *)(jmp + 604) = jd.dir.z;
            if (*(int32_t *)(*(uint8_t **)(gobj + 32) + 204) == 18 && particleTaserState != 0)
                sf2_pause_object_mode((SfAddress)gobj, 0);
            sfAction(*(int16_t *)(gobj + 2), 109);
        }
    }
#undef BIT_ARRAY_TEST
}

/* Map controller input into six directional slots before updating movement state. */
void iJoystickHandleDirectionalInput(uint8_t *object, const uint8_t *input)
{
    typedef struct {
        int32_t x, y, z, pad;
    } AxisVector;
    typedef struct {
        AxisVector value, normal;
        int32_t length, xSource, zSource;
        uint8_t rest[16];
    } MappedAxis;
    typedef struct {
        uint32_t firstMask, secondMask;
        int32_t x, unused, z;
        uint8_t rest[8];
    } InputAxes;
    typedef struct {
        uint8_t unused0[24];
        uint32_t flags;
        int32_t directionalBit;
        uint8_t unused1[64];
        uint8_t *axisState;
        MappedAxis axes[6];
        uint8_t unused2[20];
        int32_t previousAngle, angle;
    } Controller;
    extern void joyUpdateStrafeDir(uint8_t *, const uint8_t *);
    extern void joyMapInput(Controller *, const int32_t *, int32_t, int32_t *);
    extern void joyUpdateDeactivation(Controller *);
    extern void joySetStrafe(uint8_t *, int32_t, int32_t);
    extern void joyModifyDestination(uint8_t *);
    extern void joyVectorLength(AxisVector *, int32_t *);
    extern void joyModifyTurn(Controller *);
    extern void joyUpdateStrafeState(uint8_t *);
    extern void joyUpdateRetreat(uint8_t *);
    extern void joyUpdate51B04(uint8_t *);
    extern void joyUpdate523F4(uint8_t *);
    extern void iJoystickUpdateMovementDirection(uint8_t *);
    extern void joyUpdateFlight(uint8_t *);
    extern void joyLongJump(uint8_t *);
    extern void joyWallCollision(uint8_t *);
    extern void joyMoveCAS(int32_t, int32_t);
    register uint8_t *gobj __asm__("$18") = object;
    register const uint8_t *argPad __asm__("$5") = input;
    register const uint8_t *pad __asm__("$19");
    register uint8_t *movement __asm__("$3");
    register Controller *controller __asm__("$17");
    register uint8_t *angles __asm__("$3");
    register int32_t oldAngle __asm__("$2");
    register int32_t bit __asm__("$7");
    register uint8_t *state __asm__("$16");
    register const uint8_t *buttons __asm__("$8");
    register MappedAxis *axes __asm__("$20");
    register MappedAxis *axis __asm__("$3");
    register int32_t bank __asm__("$12");
    register const InputAxes *mapped __asm__("$7");
    register MappedAxis *current __asm__("$16");
    register MappedAxis *end __asm__("$19");
    register int32_t i __asm__("$9");
    register uint32_t alignedMask __asm__("$15");
    register uint32_t bitOne __asm__("$14");

#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND_AFTER(v, prior) __asm__ ("" : "=r"(v) : "0"(v), "r"(prior))
#define WORD_AT(ptr, offset) (*(int32_t *)((ptr) + (offset)))
#define BIT_OFFSET(ptr) ((uint32_t)(ptr) & 3)
    BIND(gobj);
    movement = *(uint8_t *volatile *)(gobj + 32);
    __asm__ ("move %0,%1" : "=r"(pad) : "r"(argPad), "r"(movement));
    BIND(movement);
    controller = *(Controller **)(movement + 220);
    angles = *(uint8_t **)(movement + 224);
    BIND(angles);
    bit = *(volatile int32_t *)&controller->directionalBit;
    oldAngle = *(volatile int32_t *)&controller->angle;
    state = *(uint8_t *volatile *)&controller->axisState;
    __asm__ ("addiu %0,%1,4" : "=r"(buttons) : "r"(pad), "r"(oldAngle), "r"(state));
    BIND_AFTER(buttons, state);
    controller->previousAngle = oldAngle;
    controller->angle = WORD_AT(angles, 308);
    {
        register uint32_t misalignment __asm__("$2") = BIT_OFFSET(buttons);
        axes = controller->axes;
        if (misalignment) {
            bit += misalignment * 8;
            buttons = (const uint8_t *)((uint32_t)buttons & ~3u);
        }
    }
    BIND(axes);
    {
        register uint8_t *argObject __asm__("$4") = gobj;
        register const uint8_t *argInput __asm__("$5") = pad;
        register int32_t clearFlag __asm__("$2") = ~16;
        register uint32_t flags __asm__("$6") = *(volatile uint32_t *)&controller->flags;
        register int32_t set __asm__("$2");
        register uint32_t one __asm__("$3");
        register uint32_t *field __asm__("$2");
        register int32_t wordIndex __asm__("$2");
        BIND(argObject);
        BIND(argInput);
        BIND(clearFlag);
        BIND(flags);
        __asm__ ("li %0,1" : "=r"(one) : "r"(flags), "r"(clearFlag));
        flags &= clearFlag;
        BIND(flags);
        wordIndex = bit >> 5;
        bit &= 31;
        BIND(wordIndex);
        BIND(bit);
        field = (uint32_t *)(((uint32_t)wordIndex * 4) + (uint32_t)buttons);
        BIND(field);
        set = (*field & (one << bit)) != 0;
        BIND(set);
        controller->flags = flags | (set << 4);
        joyUpdateStrafeDir(argObject, argInput);
    }
    bank = 0;
    BIND(bank);
    {
        register int32_t unassigned __asm__("$4") = -1;
        BIND(unassigned);
        axis = axes;
        BIND(axis);
        do {
            axis->value.x = 0;
            axis->value.y = 0;
            axis->value.z = 0;
            axis->zSource = unassigned;
            axis->xSource = unassigned;
            __asm__ ("" : : : "memory");
            ++bank;
            BIND(bank);
            ++axis;
        } while (bank < 6);
    }
    joyMapInput(controller, (const int32_t *)(pad + 12), 0, (int32_t *)(state + 36));
    {
        int32_t mode = ((uint8_t *)controller)[26];
        if (mode == 1)
            WORD_AT(state, 92) = 4096;
        else if (mode == 2)
            WORD_AT(state, 92) = -4096;
        else
            WORD_AT(state, 92) = 0;
    }
    *(volatile int32_t *)(state + 96) = 0;
    *(volatile int32_t *)(state + 100) = 0;
    {
        register int32_t kind __asm__("$2");
        __asm__ ("" : : : "memory");
        kind = pad[2];
        BIND(kind);
        if (kind) {
            joyMapInput(controller, (const int32_t *)(pad + 28), 1, (int32_t *)(state + 8));
            joyMapInput(controller, (const int32_t *)(pad + 44), 1, (int32_t *)(state + 64));
        } else {
            register int32_t cleared __asm__("$0");
            __asm__ ("" : "=r"(cleared));
            WORD_AT(state, 8) = cleared;
            WORD_AT(state, 12) = cleared;
            WORD_AT(state, 16) = cleared;
            WORD_AT(state, 64) = cleared;
            WORD_AT(state, 68) = cleared;
            WORD_AT(state, 72) = cleared;
        }
    }
    joyUpdateDeactivation(controller);
    {
        register uint8_t *argObject __asm__("$4");
        register int32_t strafe __asm__("$5");
        if (((uint8_t *)controller)[26] || WORD_AT(state, 64) ||
            WORD_AT(state, 68) || WORD_AT(state, 72)) {
            argObject = gobj;
            BIND(argObject);
            strafe = 1;
            goto set_strafe;
        }
        strafe = 0;
        BIND(strafe);
        argObject = gobj;
set_strafe:
        joySetStrafe(argObject, strafe, 0);
    }
    joyModifyDestination(gobj);
    bank = 0;
    BIND(bank);
    alignedMask = ~3u;
    bitOne = 1;
    BIND(alignedMask);
    BIND(bitOne);
    __asm__ ("move %0,%1" : "=r"(mapped) : "r"(state), "r"(alignedMask), "r"(bitOne));
    do {
        register const InputAxes *values __asm__("$8");
        register const uint8_t *secondMask __asm__("$13");
        register MappedAxis *slot __asm__("$10");
        i = 0;
        values = mapped;
        secondMask = (const uint8_t *)&mapped->secondMask;
        slot = axes;
        BIND(i);
        BIND(values);
        BIND(secondMask);
        BIND(slot);
        do {
            register const uint8_t *zMask __asm__("$6");
            register uint32_t xAllowed __asm__("$11");
            register uint32_t zAllowed __asm__("$3");
            register uint8_t coupled __asm__("$4");
            register int32_t isCoupled __asm__("$2");
            {
                register const uint8_t *xMask __asm__("$4") = (const uint8_t *)&values->firstMask;
                register int32_t xBit __asm__("$3");
                register uint32_t *field __asm__("$2");
                register uint32_t mask __asm__("$3");
                register uint32_t bits __asm__("$2");
                register uint32_t misalignment __asm__("$2");
                BIND(xMask);
                misalignment = BIT_OFFSET(values);
                xBit = i;
                if (misalignment) {
                    misalignment *= 8;
                    BIND(misalignment);
                    xBit = i + misalignment;
                    xMask = (const uint8_t *)((uint32_t)values & alignedMask);
                }
                BIND(xMask);
                __asm__ ("move %0,%1" : "=r"(zMask) : "r"(secondMask), "r"(xMask));
                {
                    register int32_t wordIndex __asm__("$2") = xBit >> 5;
                    BIND(wordIndex);
                    xBit &= 31;
                    BIND_AFTER(wordIndex, xBit);
                    field = (uint32_t *)((uint32_t)wordIndex * 4 + (uint32_t)xMask);
                }
                BIND(field);
                bits = *field;
                mask = bitOne << xBit;
                __asm__ ("" : "=r"(bits), "=r"(mask) : "0"(bits), "1"(mask));
                xAllowed = bits & mask;
                BIND(xAllowed);
            }
            {
                register int32_t zBit __asm__("$5");
                register uint32_t *field __asm__("$2");
                register uint32_t mask __asm__("$3");
                register uint32_t bits __asm__("$2");
                register uint32_t misalignment __asm__("$2");
                misalignment = BIT_OFFSET(zMask);
                zBit = i;
                if (misalignment) {
                    misalignment *= 8;
                    BIND(misalignment);
                    zBit = i + misalignment;
                    zMask = (const uint8_t *)((uint32_t)zMask & alignedMask);
                }
                BIND(zMask);
                coupled = 0;
                BIND_AFTER(coupled, zMask);
                {
                    register int32_t wordIndex __asm__("$2") = zBit >> 5;
                    BIND(wordIndex);
                    mask = zBit & 31;
                    BIND_AFTER(wordIndex, mask);
                    field = (uint32_t *)((uint32_t)wordIndex * 4 + (uint32_t)zMask);
                }
                BIND(field);
                bits = *field;
                mask = bitOne << mask;
                __asm__ ("" : "=r"(bits), "=r"(mask) : "0"(bits), "1"(mask));
                zAllowed = bits & mask;
            }
            if (xAllowed && zAllowed && (values->x || values->z))
                coupled = 1;
            isCoupled = coupled;
            if (isCoupled)
                goto copy_x;
            BIND(coupled);
            if (!xAllowed) {
                isCoupled = coupled;
                goto select_z;
            }
            {
                register int32_t xValue __asm__("$2") = values->x;
                BIND(xValue);
                BIND(coupled);
                if (!xValue) {
                    isCoupled = coupled;
                    goto select_z;
                }
            }
copy_x:
            {
                register int32_t xValue __asm__("$2") = values->x;
                slot->xSource = bank;
                slot->value.x = xValue;
            }
            BIND(coupled);
            isCoupled = coupled;
select_z:
            BIND(isCoupled);
            if (isCoupled || (zAllowed && values->z)) {
                slot->zSource = bank;
                slot->value.z = values->z;
            }
            ++i;
            BIND(i);
            ++slot;
        } while (i < 6);
        ++bank;
        BIND(bank);
        ++mapped;
    } while (bank < 4);
    current = axes;
    BIND(current);
    end = current + 6;
    BIND(end);
    do {
        joyVectorLength(&current->value, &current->length);
        if (current->length)
            GTEMath_VectorNormal((const uint32_t *)&current->value, (uint32_t *)&current->normal);
        else {
            current->normal.x = 0;
            current->normal.y = 0;
            current->normal.z = 0;
        }
        if (current->length > 4096)
            current->value = current->normal;
        ++current;
        BIND(current);
    } while ((int32_t)current < (int32_t)end);
    joyModifyTurn(controller);
    joyUpdateStrafeState(gobj);
    iJoystickUpdateLookState(gobj);
    joyUpdateRetreat(gobj);
    joyUpdate51B04(gobj);
    joyUpdate523F4(gobj);
    iJoystickUpdateMovementDirection(gobj);
    joyUpdateFlight(gobj);
    joyLongJump(gobj);
    joyWallCollision(gobj);
    joyMoveCAS(*(int16_t *)(gobj + 2), 5);
#undef BIT_OFFSET
#undef WORD_AT
#undef BIND_AFTER
#undef BIND
}

#include <stdint.h>

/* JoystickGobjTurn: SF2 prototype SYPHON.MAP name (SF2 entry after iJoystickHandleDirectionalInput, same
 * 0x524-byte size; SF2's iMovementGobjTurn calls it with the controller's direction vector). Fresh C.
 * Copies the pad's direction into *dir and, unless it is zero, accumulates a yaw velocity into the
 * object's +0xF0 vector: direct ratan2 steering when object flag 0x24 is set, otherwise the eased
 * turn toward the stick angle relative to the (optionally lock-on-offset) facing, with the 1/32,
 * 1/20 or 1/26 blends selected by controller mode. Field names are guesses.
 * Frame notes: the unused 24-byte array reproduces retail's empty slot at sp+0x10, and the 8-byte
 * yaw array is retail's sp+0x48 slot; wrap() is the same nested auto inline helper used by
 * i_joystick_update_target_angle.c, which is why the wrapped angles live in memory. */
void JoystickGobjTurn(uint8_t *gobj, void *dir0)
{
#define OBJ_FLAG(g, n) ({ uint32_t f_ = *(uint32_t *)((g) + 0x10); uint32_t *b_ = (uint32_t *)f_; int32_t i_ = (n); int32_t x_; if (f_ & 3) { i_ = (f_ & 3) * 8 + (n); b_ = (uint32_t *)(f_ & ~3); } x_ = i_ >> 5; i_ &= 0x1F; { uint32_t m_ = 1 << i_; b_[x_] & m_; } })

typedef struct { int32_t vx, vy, vz, pad; } Vec;
typedef struct { int16_t vx, vy, vz, pad; } SVec;
typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;

extern int32_t ratan2(int32_t y, int32_t x);
extern void *memset(void *p, int32_t c, uint32_t n);
extern Mat *RotMatrixYXZ(SVec *r, Mat *m);
extern Vec D_8010A3D0;

    Vec *dir = (Vec *)dir0;

    uint8_t *js = *(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xDC);
    auto inline void wrap(int32_t *a);
    auto inline void wrap(int32_t *a) { *a &= 0xFFF; if (*a > 0x800) *a -= 0x1000; }
    int32_t unused[6];
    Vec turn;
    Vec cur;
    int32_t yaw[2];
    uint8_t *pad;

    if (gobj == 0 || *(uint8_t **)(gobj + 0xC) == 0)
        return;
    pad = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158);
    if (pad == 0)
        return;
    *dir = *(Vec *)(pad + 0x18);
    if (dir->vx == 0 && dir->vy == 0 && dir->vz == 0)
        return;
    turn = D_8010A3D0;
    if (OBJ_FLAG(gobj, 0x24)) {
        cur = *(Vec *)(*(uint8_t **)(gobj + 0xC) + 0x80);
        yaw[0] = ratan2(dir->vx, dir->vz);
        turn.vy = (yaw[0] - cur.vy) << 12;
    } else {
        uint8_t lock;
        Vec pos;
        Vec fwd;
        Mat m;
        SVec rot;
        SVec tmp;
        int32_t ang;
        int32_t d;
        int32_t amt;
        int32_t ad;
        int32_t py;
        uint8_t near;

        lock = 0;
        if (*(int32_t *)(js + 0x24C) == 5 || *(int32_t *)(js + 0x24C) == 3)
            lock = 1;
        cur = *(Vec *)(*(uint8_t **)(gobj + 0xC) + 0xA0);
        pos = *(Vec *)(*(uint8_t **)(gobj + 0xC) + 0x80);
        if (lock) {
            pos.vy = -*(int32_t *)(js + 0x218) + pos.vy;
            wrap(&pos.vy);
            cur.vy -= *(int32_t *)(js + 0x214) << 12;
        }
        memset(&tmp, 0, 8);
        tmp.vx = pos.vx;
        tmp.vy = pos.vy;
        tmp.vz = pos.vz;
        rot = tmp;
        RotMatrixYXZ(&rot, &m);
        fwd.vx = m.m[0][2];
        fwd.vy = m.m[1][2];
        fwd.vz = m.m[2][2];
        py = pos.vy;
        ang = ratan2(dir->vx, dir->vz);
        if (lock) {
            ang -= *(int32_t *)(js + 0x220);
            wrap(&ang);
        }
        d = ang - py;
        wrap(&d);
        amt = d << 12;
        if ((d < 0 ? -d : d) >= 0x78F) {
            if (*(uint8_t *)(*(uint8_t **)(gobj + 0x10) + 0xC) == 9)
                amt = 0;
            else if ((uint32_t)(*(int32_t *)(js + 0x1F4) - 2) < 2
                     && ((*(uint8_t *)(js + 0x1A) == 1 && d < 0) || (*(uint8_t *)(js + 0x1A) == 2 && d > 0)))
                amt = -amt;
        }
        if (*(uint8_t *)(js + 0x211) != 1) {
            near = 0;
            if (*(int32_t *)(js + 0x88) == 0 || *(int32_t *)(js + 0x88) == 2
                || *(int32_t *)(js + 0x8C) == 0 || *(int32_t *)(js + 0x8C) == 2)
                near = 1;
            ad = (d >= 0) ? d : -d;
            if (*(int32_t *)(js + 0x24C) == 1 && ad < 0x438 && !near)
                turn.vy = (cur.vy * 8 + amt * 3) / 32;
            else if ((uint32_t)(*(int32_t *)(js + 0x1F4) - 2) < 2 || (*(int32_t *)(js + 0x1F4) != 0 && ad >= 0x3C8))
                turn.vy = (cur.vy * 8 + amt * 3) / 20;
            else
                turn.vy = (cur.vy * 5 + amt * 10) / 26;
        } else
            turn.vy = (cur.vy * 5 + amt * 10) / 26;
        if (lock)
            turn.vy += *(int32_t *)(js + 0x21C) << 12;
    }
    *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0xF0) += turn.vx;
    *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0xF4) += turn.vy;
    *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0xF8) += turn.vz;
}

/* iJoystickDoWeaponSel: SYPHON.MAP name. Weapon-select input for a player: a new press of the previous/next buttons
 * (joystick map bits +40/+44) gives the scroll direction; the select flag is set while the joystick-map entry for
 * weapon slot 8 is held without button 11 on a connected pad. Feeds both to InterfaceWeaponSelect. */
int iJoystickDoWeaponSel(uint8_t *gobj)
{
    typedef struct { int map[9]; } JoyMap;
    extern JoyMap gJoyMap[];
    extern uint16_t sf_joystick_prev_weapon_buttons_8011f120[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern int32_t EGSDeviceControllerRead_l(uint8_t **out, uint32_t port) __asm__("EGSDeviceControllerRead");
    extern void InterfaceWeaponSelect_l(int iface, int select, int dir) __asm__("InterfaceWeaponSelect");
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *p_ = (uint32_t *)(ptr); \
        int32_t i_ = (idx); \
        int32_t w_; \
        uint32_t m_; \
        uint32_t t_ = (uint32_t)p_ & 3; \
        uint32_t *b_ = p_; \
        if (t_) { \
            i_ += t_ << 3; \
            b_ = (uint32_t *)((uint32_t)p_ & ~3u); \
        } \
        w_ = i_ >> 5; \
        m_ = 1 << (i_ & 0x1f); \
        (b_[w_] & m_); \
    })
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(gobj + 32) + 220);
    uint8_t *ctrl;
    int p;
    int dir = 0;
    uint32_t i;
    uint8_t prev;
    uint8_t next;

    p = (gobj == gPlayerInfo[0]) ? 0 : (gobj == sf_gPlayer2Info) ? 1 : -1;
    EGSDeviceControllerRead_l(&ctrl, joy[0]);
    if (sf_joystick_prev_weapon_buttons_8011f120[p] != *(uint16_t *)(ctrl + 4)) {
        prev = BIT_ARRAY_TEST(ctrl + 4, *(int *)(joy + 40));
        next = BIT_ARRAY_TEST(ctrl + 4, *(int *)(joy + 44));
        if (prev) {
            if (!next) {
                dir = -1;
            }
        } else if (next) {
            dir = 1;
        }
        sf_joystick_prev_weapon_buttons_8011f120[p] = *(uint16_t *)(ctrl + 4);
    }
    for (i = 0; i < 9; i++) {
        if (((JoyMap *)((int)gJoyMap + p * 36))->map[i] == 8) {
            break;
        }
    }
    if (i >= 9 || !BIT_ARRAY_TEST(ctrl + 4, i) || BIT_ARRAY_TEST(ctrl + 4, 11) || ctrl[0] == 255) {
        InterfaceWeaponSelect_l(*(int *)(*(uint8_t **)(gobj + 32) + 216), 0, dir);
    } else {
        InterfaceWeaponSelect_l(*(int *)(*(uint8_t **)(gobj + 32) + 216), 1, dir);
    }
    return 1;
}

void JoystickCameraRequestGetBehind(uint8_t *joy)
{
    struct vec4 { int x, y, z, w; };
    extern struct vec4 sf_get_behind_offset_8010a410;
    extern void CameraSetTarget(uint8_t *, uint8_t *);
    extern void iJoystickGobjPrepareGetBehind(uint8_t *);
    struct vec4 pos;
    struct vec4 offset = sf_get_behind_offset_8010a410;
    pos = *(struct vec4 *)(*(uint8_t **)(joy + 12) + 128);
    *(struct vec4 *)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 224) + 176) = pos;
    *(struct vec4 *)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 224) + 196) = offset;
    (*(uint8_t **)(*(uint8_t **)(joy + 32) + 224))[212] = 1;
    {
        uint8_t *info = *(uint8_t **)(*(uint8_t **)(joy + 32) + 224);
        CameraSetTarget(*(uint8_t **)(info + 164) + 2268, info + 168);
    }
    iJoystickGobjPrepareGetBehind(joy);
}

void JoystickCameraRequestCutToBehind(char *joystick)
{
    extern void JoystickCameraRequestGetBehind(char *);
    GameCameraRequestCut(*(uint8_t **)(*(char **)(joystick + 0x20) + 0xe0));
    JoystickCameraRequestGetBehind(joystick);
}

void JoystickGobjPrepareTeleport(char *gobj)
{
    extern struct { char *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void JoystickCameraRequestCutToBehind(char *);
    extern void iJoystickGobjReset(int);
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        JoystickCameraRequestCutToBehind(gobj);
        iJoystickGobjReset(*(int *)(*(char **)(gobj + 0x20) + 0xdc));
    }
}

/* iJoystickSetCamtrollerMode: SF3 port (relocation-masked match). SetOrClearState
 * writes the highest active mode back through &mode; the caller stores the return
 * value at offset 472 in its camera state. */
int iJoystickSetCamtrollerMode(uint8_t *joy, int mode, int on)
{
    extern int SetOrClearState(uint32_t *states, int count, int index, unsigned char set, int *highest);
    extern int JoystickSetMode(uint8_t *joy, int mode);

    if ((unsigned char)SetOrClearState((uint32_t *)(joy + 0x1dc), 19, mode, (uint8_t)on, &mode))
        JoystickSetMode(joy,
             *(int *)(*(uint8_t **)(joy + 0x1d4) + mode * 12));
    *(int *)(joy + 0x244) = *(int *)(*(uint8_t **)(joy + 0x1d4) + mode * 12 + 8);
    return mode;
}

void JoystickSetCamtrollerMode(uint8_t *joy, int index, int mode, int a, int b, int c, int d, int e, unsigned char f, unsigned char g)
{
    struct camentry { int a; int mode; int c; };
    extern int iJoystickSetCamtrollerMode(uint8_t *, int, int);
    extern void GameCameraSetMode(uint8_t *, int, int, int, int, int, int, int, int);
    uint8_t *cam = *(uint8_t **)(*(uint8_t **)(joy + 32) + 220);
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(joy + 32) + 224);
    if (mode == -1)
        mode = (*(struct camentry **)(cam + 468))[index].mode;
    *(int *)(cam + 472) = iJoystickSetCamtrollerMode(cam, index, f);
    GameCameraSetMode(info, mode, a, b, c, d, e, f, g);
}
