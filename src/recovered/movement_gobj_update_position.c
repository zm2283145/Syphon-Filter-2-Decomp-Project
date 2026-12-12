#include "sf/recovered.h"

/* Adapted from SF1 MovementGobjUpdatePosition (demo_map_matches.c,
 * 7bfebaa). SF2 also reconciles the movement state with the frame
 * and supports axis-angle rotation. Only observed fields are named. */
void MovementGobjUpdatePosition(uint8_t *gobj, uint8_t translation, uint8_t rotation)
{
    typedef struct SfMvVec {
        int32_t vx, vy, vz, pad;
    } SfMvVec;
    typedef struct SfMvAxis {
        SfMvVec pos;
        SfMvVec delta;
        uint8_t pad20[32];
        SfMvVec nextPos;
        SfMvVec nextDelta;
        uint8_t pad60[32];
    } SfMvAxis;
    typedef struct SfMvState {
        SfMvAxis move;
        SfMvAxis turn;
    } SfMvState;
    extern const SfMvVec sfMvZero __asm__("D_8010A7BC");
    extern int32_t EGSFrameSetRotationYXZ(void *frame, void *reference, void *angles);
#define SF_MV (*(SfMvState **)(gobj + 12))
#define SF_FRAME (*(void **)(*(uint8_t **)(gobj + 8) + 12))
    SfMvState *mv = SF_MV;
    SfMvVec prev, actual, delta;
    SfMvVec pos;
    SfMvVec zero = sfMvZero;

    typedef struct {
        int16_t r[9], pad;
        int32_t x, y, z;
    } Mat;
    typedef struct {
        int16_t x, y, z, pad;
    } Angle;
    extern void EGSGeometry_RotationMatrixToAngleYXZ(Mat *, SfMvVec *);
    extern void EGSFrameSetRotationMatrix(void *, void *, Mat *);
    extern void clear(void *, int, int) __asm__("memset");
    extern void RotMatrixYXZ(Angle *, Mat *);
    extern void MatrixNormal_0(Mat *, Mat *);
    extern void MulMatrix0(Mat *, Mat *, Mat *);

    extern void EGSQuatFromAngleAxis(SfMvVec *, SfMvVec *);
    extern void EGSQuatToMatrixRot(SfMvVec *, Mat *);
    Mat mat;
    SfFrame *frame = SF_FRAME;
#define DIFFER(a, b) ((a).vx != (b).vx || (a).vy != (b).vy || (a).vz != (b).vz)
#define ATTACHED (*(int32_t *)((uint8_t *)SF_MV + 0x184))
#define RELATIVE                                                                                        \
    (ATTACHED ? 0                                                                                       \
              : (*(uint8_t **)((uint8_t *)frame + 32)                                                   \
                     ? *(SfFrame **)(*(uint8_t **)((uint8_t *)frame + 32) + 32)                         \
                     : 0))
#define READ_POS(p)                                                                                     \
    (p).vx = ((Mat *)frame)->x;                                                                         \
    (p).vy = ((Mat *)frame)->y;                                                                         \
    (p).vz = ((Mat *)frame)->z;                                                                         \
    (p).vy = -(p).vy
#define READ_ROT(m)                                                                                     \
    m.r[0] = ((Mat *)frame)->r[0];                                                                      \
    m.r[1] = -((Mat *)frame)->r[1];                                                                     \
    m.r[2] = ((Mat *)frame)->r[2];                                                                      \
    m.r[3] = -((Mat *)frame)->r[3];                                                                     \
    m.r[4] = ((Mat *)frame)->r[4];                                                                      \
    m.r[5] = -((Mat *)frame)->r[5];                                                                     \
    m.r[6] = ((Mat *)frame)->r[6];                                                                      \
    m.r[7] = -((Mat *)frame)->r[7];                                                                     \
    m.r[8] = ((Mat *)frame)->r[8]
    if (translation) {
        prev = mv->move.pos;
        READ_POS(actual);
        pos = mv->move.nextPos;
        delta = mv->move.nextDelta;
        mv->move.delta = delta;
        if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
            delta.vx /= 4096;
            delta.vy /= 4096;
            delta.vz /= 4096;
            pos.vx += delta.vx;
            pos.vy += delta.vy;
            pos.vz += delta.vz;
            mv->move.nextPos = pos;
        }
        if (DIFFER(pos, prev) || DIFFER(pos, actual)) {
            if (!ATTACHED || DIFFER(mv->move.nextDelta, *(SfMvVec *)((uint8_t *)mv + 0x164))) {
                EGSFrameSetPosition(frame, RELATIVE, (uint32_t *)&pos);
            } else {
                READ_POS(pos);
                mv->move.nextPos = pos;
            }
            mv->move.pos = pos;
        }
        mv->move.nextDelta = zero;
    }
    if (rotation)
        switch (*((uint8_t *)mv + 0x101)) {
        /* Apply Euler deltas, wrapping one turn at 4096. */
        case 3:
            prev = mv->turn.pos;
            pos = mv->turn.nextPos;
            delta = mv->turn.nextDelta;
            mv->turn.delta = delta;
            if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
                delta.vx /= 4096;
                delta.vy /= 4096;
                delta.vz /= 4096;
                pos.vx = (pos.vx + delta.vx) & 4095;
                if (pos.vx > 2048) {
                    pos.vx -= 4096;
                }
                pos.vy = (pos.vy + delta.vy) & 4095;
                if (pos.vy > 2048) {
                    pos.vy -= 4096;
                }
                pos.vz = (pos.vz + delta.vz) & 4095;
                if (pos.vz > 2048) {
                    pos.vz -= 4096;
                }
                mv->turn.nextPos = pos;
            }

            if (DIFFER(pos, prev) || ATTACHED) {
                if (!ATTACHED || DIFFER(mv->turn.nextDelta, *(SfMvVec *)((uint8_t *)mv + 0x174))) {
                    EGSFrameSetRotationYXZ(frame, RELATIVE, &pos);
                } else {

                    READ_ROT(mat);
                    EGSGeometry_RotationMatrixToAngleYXZ(&mat, &pos);
                    mv->turn.nextPos = pos;
                }
                mv->turn.pos = pos;
            }
            mv->turn.nextDelta = zero;
            break;
        /* Compose a rotation from the normalized delta and its length. */
        case 7: {
            Mat base, rot;
            Angle small, tmp;
            SfMvVec quat, axis, unit;
            register SfMvVec *q __asm__("$19");
            register SfMvVec *aa __asm__("$16");
            int32_t length;
            prev = mv->turn.pos;
            pos = mv->turn.nextPos;
            delta = mv->turn.nextDelta;
            mv->turn.delta = delta;
            if (delta.vx || delta.vy || delta.vz || DIFFER(prev, pos)) {
                if (!(DIFFER(prev, pos))) {
                    EGSFrameUpdateNode(frame);
                    READ_ROT(base);
                } else {
                    clear(&tmp, 0, 8);
                    tmp.x = pos.vx;
                    tmp.y = pos.vy;
                    tmp.z = pos.vz;
                    small = tmp;
                    RotMatrixYXZ(&small, &base);
                }
                length = (int32_t)EGSMath_VectorGetModulusAndNormalize((SfOffset4 *)&delta,
                                                                       (uint32_t *)&unit);
                q = &quat;
                aa = &axis;
                axis.vx = length / 4096;
                axis.vy = unit.vx;
                axis.vz = unit.vy;
                axis.pad = unit.vz;
                EGSQuatFromAngleAxis(aa, q);
                /* Preserve a block boundary so GCC recomputes the temporary
                 * matrix address after the conversion call. */
                __asm__("" : : "i"(&&compose));
                EGSQuatToMatrixRot(q, &rot);
            compose:
                MulMatrix0(&rot, &base, &base);
                MatrixNormal_0(&base, &base);
                EGSGeometry_RotationMatrixToAngleYXZ(&base, &pos);
                mv->turn.nextPos = pos;
                mv->turn.pos = pos;
                EGSFrameSetRotationMatrix(frame, 0, &base);
            }
            mv->turn.nextDelta = zero;
            break;
        }
        }
#undef SF_MV
#undef SF_FRAME
#undef ATTACHED
#undef RELATIVE
#undef DIFFER
#undef READ_ROT
#undef READ_POS
}
