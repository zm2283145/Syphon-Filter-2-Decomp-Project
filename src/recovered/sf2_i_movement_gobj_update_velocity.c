#include "sf/recovered.h"

/* iMovementGobjUpdateVelocity: SYPHON.MAP name (ported from the SF3 main-a match; SF2 retail 0x80068290, 668 bytes). For the linear
 * (movement +96 position / +112 velocity) and/or angular (+224 / +240) state: integrates a nonzero velocity into the
 * position, publishes position and velocity to +32/+48 (angular +160/+176) and clears the velocity. The zero vector is the
 * 16-byte .rodata constant at 0x8010A7BC shared with MovementGobjAttachToParent (an initialised local in the original;
 * referenced as an extern here because the constant is emitted with that earlier function).
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. */
typedef struct { int32_t vx, vy, vz, pad; } SfUvVec; typedef struct { SfUvVec pos; SfUvVec vel; } SfUvState; void iMovementGobjUpdateVelocity(uint8_t *gobj, uint8_t lin, uint8_t ang)
{
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    SfUvState s;
    extern const SfUvVec sf_rodata_zero_vec_8010a7bc;
    SfUvVec zero = sf_rodata_zero_vec_8010a7bc;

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
