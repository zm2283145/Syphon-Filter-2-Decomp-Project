#include "sf/recovered.h"

/* iCollisionGobjGetRelativeVelocityAndRelativeForce (SYPHON.MAP; EGSMathFIXMul). Relative velocity of the gobj
 * against the other gobj (velocity +0x60 of each collision object) and the relative force: the gobj's force
 * (+0x70) scaled by its mass factor (+0x120, 4096 = 1.0) minus the change of momentum (other velocity scaled minus
 * own velocity scaled). Without another collision object the other velocity counts as zero. Returns 1. Local
 * names are authored. */

int32_t iCollisionGobjGetRelativeVelocityAndRelativeForce(uint8_t *gobj, uint8_t *other, int32_t *relVelocity, int32_t *relForce)
{
    typedef struct { int32_t vx, vy, vz, pad; } RvVector;
    RvVector velocity;
    RvVector otherVelocity;
    RvVector force;
    RvVector otherForce;
    RvVector momentum;
    RvVector otherMomentum;
    RvVector change;
    int32_t mass;

    velocity = *(RvVector *)(*(uint8_t **)(gobj + 0xC) + 0x60);
    force = *(RvVector *)(*(uint8_t **)(gobj + 0xC) + 0x70);
    mass = *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0x120);
    if (mass == 4096) {
        momentum = velocity;
    } else {
        momentum.vx = EGSMathFIXMul(velocity.vx, mass);
        momentum.vy = EGSMathFIXMul(velocity.vy, mass);
        momentum.vz = EGSMathFIXMul(velocity.vz, mass);
    }
    if (other && *(uint8_t **)(other + 0xC)) {
        otherVelocity = *(RvVector *)(*(uint8_t **)(other + 0xC) + 0x60);
        otherForce = *(RvVector *)(*(uint8_t **)(other + 0xC) + 0x70);
        relVelocity[0] = velocity.vx - otherVelocity.vx;
        relVelocity[1] = velocity.vy - otherVelocity.vy;
        relVelocity[2] = velocity.vz - otherVelocity.vz;
        if (mass == 4096) {
            otherMomentum = otherVelocity;
        } else {
            otherMomentum.vx = EGSMathFIXMul(otherVelocity.vx, mass);
            otherMomentum.vy = EGSMathFIXMul(otherVelocity.vy, mass);
            otherMomentum.vz = EGSMathFIXMul(otherVelocity.vz, mass);
        }
    } else {
        otherForce.vx = 0;
        otherForce.vy = 0;
        otherForce.vz = 0;
        *(RvVector *)relVelocity = velocity;
        otherMomentum.vx = 0;
        otherMomentum.vy = 0;
        otherMomentum.vz = 0;
    }
    change.vx = otherMomentum.vx - momentum.vx;
    change.vy = otherMomentum.vy - momentum.vy;
    change.vz = otherMomentum.vz - momentum.vz;
    if (mass == 4096) {
        *(RvVector *)relForce = force;
    } else {
        relForce[0] = EGSMathFIXMul(force.vx, mass);
        relForce[1] = EGSMathFIXMul(force.vy, mass);
        relForce[2] = EGSMathFIXMul(force.vz, mass);
    }
    relForce[0] -= change.vx;
    relForce[1] -= change.vy;
    relForce[2] -= change.vz;
    return 1;
}