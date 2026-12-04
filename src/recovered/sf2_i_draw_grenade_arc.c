#include "sf/recovered.h"

/* iDrawGrenadeArc: SYPHON.MAP name. Draws the predicted grenade arc as line primitives (24 bytes each, +3272..+4112):
 * steps the 20.12 position from 'origin' by the velocity (gravity 10518 per step, sub-stepped by the frame phase),
 * transforms both ends of each segment to the screen and sets the depth; unused segments are hidden. */
void iDrawGrenadeArc(uint8_t *iface, int32_t *origin, int32_t *target, int32_t *vel)
{
    extern void EGSDisplayTransformWorldToScreen(int32_t *in, int32_t *out);
    uint8_t *prim = iface + 3272;
    int32_t cur[3];
    int32_t pt[3];
    int32_t scr[3];
    int32_t m[3];
    int32_t d[3];
    int32_t phase;
    int32_t z;
    int16_t depth;

    if (origin != 0 && target != 0 && vel != 0) {
        cur[0] = origin[0] << 12;
        cur[1] = origin[1] << 12;
        cur[2] = origin[2] << 12;
        phase = gSystemTick[0] & 3;
        while ((vel[1] > 0 || pt[1] > target[1]) && prim < iface + 4112) {
            d[0] = vel[0] / 4;
            d[1] = vel[1] / 4;
            d[2] = vel[2] / 4;
            m[0] = d[0] * phase;
            m[1] = d[1] * phase;
            m[2] = d[2] * phase;
            pt[0] = (cur[0] + m[0]) / 4096;
            pt[1] = (cur[1] + m[1]) / 4096;
            pt[2] = (cur[2] + m[2]) / 4096;
            EGSDisplayTransformWorldToScreen(pt, scr);
            *(uint32_t *)(prim + 16) = (uint16_t)scr[0] | (-scr[1] << 16);
            z = scr[2];
            pt[0] += d[0] / 4096;
            pt[1] += d[1] / 4096;
            pt[2] += d[2] / 4096;
            EGSDisplayTransformWorldToScreen(pt, scr);
            *(uint32_t *)(prim + 20) = (uint16_t)scr[0] | (-scr[1] << 16);
            z = ((z + scr[2]) / 2 >> 3) - 18;
            depth = z;
            if (z < 0)
                depth = 0;
            *(int16_t *)(prim + 4) = depth;
            cur[0] += vel[0];
            cur[1] += vel[1];
            cur[2] += vel[2];
            prim += 24;
            vel[1] -= 10518;
        }
    }
    for (; prim < iface + 4136; prim += 24) {
        *(uint32_t *)(prim + 20) = 0x04000400;
        *(uint32_t *)(prim + 16) = 0x04000400;
    }
}
