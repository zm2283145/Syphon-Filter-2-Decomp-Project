#include "sf/recovered.h"

/* Sweep round 41: MAIN routine ported from the SF1 match. Compiled with
 * plain gcc-2.7.2-psx and checked against its SF2 retail address and
 * SHA-256. Types sit inside the function body. */

/* ===== iCameraSeekToTarget (SF2 0x8003009C) ===== */
/* January SYPHON.MAP name (same 0x708-byte span, directly before
 * seekToTarget as in retail). Ported from SF1's exact sub_8001A0A4 (SF1
 * 0x8001A0A4, the per-move camera step called by the move-info list update):
 * the same instruction stream once relocations are masked. When the move is
 * active it runs seekToTarget on X only, or by move mode seekToXYZTarget on
 * the vector, seekToXZTarget followed by a Y scalar seek, or three scalar
 * seeks on X, Y and Z, copying value, velocity and acceleration through the
 * shared spring scratch blocks. Returns 0 for an unknown mode. */
uint8_t iCameraSeekToTarget(void *moveArg)
{
    typedef struct SfCamVec4 { int32_t vx, vy, vz, pad; } SfCamVec4;
    typedef struct SfCamSpringScalarT {
        int32_t value, vel, accel, target, targetVel, targetAccel, maxVel, maxAccel, gain;
    } SfCamSpringScalarT;
    typedef struct SfCamSpringVectorT {
        SfCamVec4 value, vel, accel, target, targetVel, targetAccel;
        int32_t maxVel, maxAccel, gain;
    } SfCamSpringVectorT;
    typedef struct SfCamMoveInfo {
        uint8_t active;
        uint8_t pad01[3];
        int32_t type;
        int32_t mode;
        SfCamVec4 value, vel, accel;
        uint8_t pad3c[32];
        SfCamVec4 motionValue, motionVel, motionAccel;
        uint8_t pad8c[80];
        SfCamVec4 limit[3];
    } SfCamMoveInfo;
    /* The scalar and vector spring scratch blocks are the BSS records at
     * 0x801282FC and 0x8012832C used by seekToTarget and the XYZ/XZ seeks. */
    extern SfCamSpringScalarT SfCamSpringScalar;
    extern SfCamSpringVectorT SfCamSpringVector;
    void seekToTarget(SfCamSpringScalarT *);
    void seekToXYZTarget(SfCamSpringVectorT *);
    void seekToXZTarget(SfCamSpringVectorT *);
    SfCamMoveInfo *move = moveArg;
    uint8_t ret = 1;

    if (move->active == 1) {
        if (move->type == 0) {
            SfCamSpringScalar.value = move->value.vx;
            SfCamSpringScalar.vel = move->vel.vx;
            SfCamSpringScalar.accel = move->accel.vx;
            SfCamSpringScalar.target = move->motionValue.vx;
            SfCamSpringScalar.targetVel = move->motionVel.vx;
            SfCamSpringScalar.targetAccel = move->motionAccel.vx;
            SfCamSpringScalar.maxVel = move->limit[0].vx;
            SfCamSpringScalar.maxAccel = move->limit[1].vx;
            SfCamSpringScalar.gain = move->limit[2].vx;
            seekToTarget(&SfCamSpringScalar);
            move->value.vx = SfCamSpringScalar.value;
            move->vel.vx = SfCamSpringScalar.vel;
            move->accel.vx = SfCamSpringScalar.accel;
        } else {
            switch (move->mode) {
            case 0:
                SfCamSpringVector.value = move->value;
                SfCamSpringVector.vel = move->vel;
                SfCamSpringVector.accel = move->accel;
                SfCamSpringVector.target = move->motionValue;
                SfCamSpringVector.targetVel = move->motionVel;
                SfCamSpringVector.targetAccel = move->motionAccel;
                SfCamSpringVector.maxVel = move->limit[0].vx;
                SfCamSpringVector.maxAccel = move->limit[1].vx;
                SfCamSpringVector.gain = move->limit[2].vx;
                seekToXYZTarget(&SfCamSpringVector);
                move->value = SfCamSpringVector.value;
                move->vel = SfCamSpringVector.vel;
                move->accel = SfCamSpringVector.accel;
                break;
            case 1:
                SfCamSpringVector.value = move->value;
                SfCamSpringVector.vel = move->vel;
                SfCamSpringVector.accel = move->accel;
                SfCamSpringVector.target = move->motionValue;
                SfCamSpringVector.targetVel = move->motionVel;
                SfCamSpringVector.targetAccel = move->motionAccel;
                SfCamSpringVector.maxVel = move->limit[0].vx;
                SfCamSpringVector.maxAccel = move->limit[1].vx;
                SfCamSpringVector.gain = move->limit[2].vx;
                seekToXZTarget(&SfCamSpringVector);
                move->value = SfCamSpringVector.value;
                move->vel = SfCamSpringVector.vel;
                move->accel = SfCamSpringVector.accel;
                SfCamSpringScalar.value = move->value.vy;
                SfCamSpringScalar.vel = move->vel.vy;
                SfCamSpringScalar.accel = move->accel.vy;
                SfCamSpringScalar.target = move->motionValue.vy;
                SfCamSpringScalar.targetVel = move->motionVel.vy;
                SfCamSpringScalar.targetAccel = move->motionAccel.vy;
                SfCamSpringScalar.maxVel = move->limit[0].vy;
                SfCamSpringScalar.maxAccel = move->limit[1].vy;
                SfCamSpringScalar.gain = move->limit[2].vy;
                seekToTarget(&SfCamSpringScalar);
                move->value.vy = SfCamSpringScalar.value;
                move->vel.vy = SfCamSpringScalar.vel;
                move->accel.vy = SfCamSpringScalar.accel;
                break;
            case 2:
                SfCamSpringScalar.value = move->value.vx;
                SfCamSpringScalar.vel = move->vel.vx;
                SfCamSpringScalar.accel = move->accel.vx;
                SfCamSpringScalar.target = move->motionValue.vx;
                SfCamSpringScalar.targetVel = move->motionVel.vx;
                SfCamSpringScalar.targetAccel = move->motionAccel.vx;
                SfCamSpringScalar.maxVel = move->limit[0].vx;
                SfCamSpringScalar.maxAccel = move->limit[1].vx;
                SfCamSpringScalar.gain = move->limit[2].vx;
                seekToTarget(&SfCamSpringScalar);
                move->value.vx = SfCamSpringScalar.value;
                move->vel.vx = SfCamSpringScalar.vel;
                move->accel.vx = SfCamSpringScalar.accel;
                SfCamSpringScalar.value = move->value.vy;
                SfCamSpringScalar.vel = move->vel.vy;
                SfCamSpringScalar.accel = move->accel.vy;
                SfCamSpringScalar.target = move->motionValue.vy;
                SfCamSpringScalar.targetVel = move->motionVel.vy;
                SfCamSpringScalar.targetAccel = move->motionAccel.vy;
                SfCamSpringScalar.maxVel = move->limit[0].vy;
                SfCamSpringScalar.maxAccel = move->limit[1].vy;
                SfCamSpringScalar.gain = move->limit[2].vy;
                seekToTarget(&SfCamSpringScalar);
                move->value.vy = SfCamSpringScalar.value;
                move->vel.vy = SfCamSpringScalar.vel;
                move->accel.vy = SfCamSpringScalar.accel;
                SfCamSpringScalar.value = move->value.vz;
                SfCamSpringScalar.vel = move->vel.vz;
                SfCamSpringScalar.accel = move->accel.vz;
                SfCamSpringScalar.target = move->motionValue.vz;
                SfCamSpringScalar.targetVel = move->motionVel.vz;
                SfCamSpringScalar.targetAccel = move->motionAccel.vz;
                SfCamSpringScalar.maxVel = move->limit[0].vz;
                SfCamSpringScalar.maxAccel = move->limit[1].vz;
                SfCamSpringScalar.gain = move->limit[2].vz;
                seekToTarget(&SfCamSpringScalar);
                move->value.vz = SfCamSpringScalar.value;
                move->vel.vz = SfCamSpringScalar.vel;
                move->accel.vz = SfCamSpringScalar.accel;
                break;
            default:
                ret = 0;
                break;
            }
        }
    }
    return ret;
}
