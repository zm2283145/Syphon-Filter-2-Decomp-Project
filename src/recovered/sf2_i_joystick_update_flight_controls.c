#include "sf/recovered.h"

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