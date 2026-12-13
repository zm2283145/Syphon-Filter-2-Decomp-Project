#include "sf/recovered.h"

/* Keep both inline helpers on the declaration line for the per-function build. */
static inline void makeRotation(int *v, int16_t *m) { typedef struct { short x, y, z, pad; } S; extern void RotMatrixYXZ(S *, int16_t *); S copy, small; memset(&small, 0, 8); small.x = v[0]; small.y = v[1]; small.z = v[2]; copy = small; RotMatrixYXZ(&copy, m); } static inline void wrap(int from, int to, int *out) { int d = (to - from) & 4095; *out = d; if (d > 2048) *out = d - 4096; } void iAnimateGobjSimple(uint8_t *request)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    extern Vec zeroVector;
    extern int EGSGeometryINT_VectorGetAngleFromXZPlane(int *, int *);
    extern int32_t EGSFrameSetRotationParentYXZ(void *, void *);
    extern void RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(int16_t *);
    extern int EGSFrameSetRotationMatrix(void *, void *, int16_t *);
    extern void EGSFrameUpdateHierarchy(void *);
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define H(p,n) (*(int16_t *)((p)+(n)))
#define FRAME(n) PTR(PTR(PTR(obj,8),24),n)
#define WRAP(axis) wrap(current.axis, angles.axis, &delta.axis)
    uint8_t *obj = PTR(request,4);
    uint8_t update = request[0];
    Vec offset, extra, forward;
    int32_t dot[2];
    Vec origin, dir, angles;
    int32_t mode;
    uint8_t active;
    uint8_t *matrix;
    if ((uint32_t)(obj[38]-1) >= 2 || !(W(PTR(PTR(obj,8),16),40) & 0x400000) ||
        (PTR(obj,8)[8] & 16) || !PTR(obj,12))
        return;
    offset = zeroVector;
    extra = zeroVector;
    mode = W(request,44);
    active = W(request,12) && (uint32_t)(mode-1) < 2;
    matrix = PTR(PTR(obj,8),12);
    forward.x = H(matrix,4);
    forward.y = H(matrix,10);
    forward.z = H(matrix,16);
    forward.y = -forward.y;
    if (update) {
        Vec current, delta;
        int32_t amount;
        if (W(request,72) && active) {
            amount = mode == 1 ? -56 : -79;
            amount = -amount;
            amount = amount * W(request,72) / 10;
            offset.x += amount;
            if (mode == 1) {
                amount = 79;
                extra.x += W(request,72) * amount / 10;
            }
        }
        if (W(request,80)) {
            amount = -170;
            dot[0] = W(request,84) * forward.x + W(request,92) * forward.z;
            if (dot[0] > 0)
                amount = 170;
            amount = -amount;
            amount = amount * W(request,80) / 10;
            offset.x += amount;
        }
        if (active) {
            if (W(request,20) == 2) {
                uint8_t *frame = 0;
                current = zeroVector;
                if (mode == 1)
                    frame = FRAME(44);
                else if (mode == 2)
                    frame = FRAME(32);
                origin.x = W(frame,20);
                origin.y = W(frame,24);
                origin.z = W(frame,28);
                origin.y = -origin.y;
                dir.x = W(request,24) - origin.x;
                dir.y = W(request,28) - origin.y;
                dir.z = W(request,32) - origin.z;
                angles.y = ratan2(dir.x,dir.z);
                EGSGeometryINT_VectorGetAngleFromXZPlane(&dir.x,&angles.x);
                angles.z = 0;
                current.y = ratan2(forward.x,forward.z);
                WRAP(x);
                WRAP(y);
                WRAP(z);
                if (delta.y < -512)
                    delta.y = -512;
                else if (delta.y > 512)
                    delta.y = 512;
                if (mode == 2)
                    offset.x += -delta.x / 2;
                angles.x = current.x + delta.x;
                angles.y = current.y + delta.y;
                angles.z = current.z + delta.z;
                if (mode == 1)
                    angles.x += 56;
                angles.z -= 1024;
                *(Vec *)(request+52) = angles;
            } else
                active = 0;
        }
        if (offset.x || offset.y || offset.z) {
            angles.x = -H(PTR(PTR(obj,8),36),104);
            angles.y = H(PTR(PTR(obj,8),36),106);
            angles.z = -H(PTR(PTR(obj,8),36),108);
            angles.x += offset.x;
            angles.y += offset.y;
            angles.z += offset.z;
            EGSFrameSetRotationParentYXZ(FRAME(52),&angles);
        }
        if (extra.x || extra.y || extra.z || (active && mode == 1)) {
            angles.x = 113;
            angles.y = 0;
            angles.z = 0;
            angles.x += extra.x;
            angles.y += extra.y;
            angles.z += extra.z;
            EGSFrameSetRotationParentYXZ(FRAME(36),&angles);
        }
    } else {
        if (active) {
            struct { int16_t rotation[9], pad; int32_t translation[3]; } m;

            uint8_t *frame = 0;
            dir = *(Vec *)(request+52);
            if (mode == 1)
                frame = FRAME(44);
            else if (mode == 2)
                frame = FRAME(32);
            makeRotation(&dir.x, m.rotation);
            if (mode == 1)
                RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(m.rotation);
            else if (mode == 2)
                RUARM_MATRIX_TRANSFORM_BEFORE_SET_cobj_copy(m.rotation);
            if (!PTR(frame,32)) {
                H(frame,0) = m.rotation[0];
                H(frame,2) = -m.rotation[1];
                H(frame,4) = m.rotation[2];
                H(frame,6) = -m.rotation[3];
                H(frame,8) = m.rotation[4];
                H(frame,10) = -m.rotation[5];
                H(frame,12) = m.rotation[6];
                H(frame,14) = -m.rotation[7];
                H(frame,16) = m.rotation[8];
            } else
                EGSFrameSetRotationMatrix(frame, 0, m.rotation);
        }
        EGSFrameUpdateHierarchy(PTR(PTR(obj,8),12));
    }
#undef PTR
#undef W
#undef H
#undef FRAME
#undef WRAP
}
