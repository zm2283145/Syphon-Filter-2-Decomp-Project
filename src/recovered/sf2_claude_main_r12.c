#include "sf/recovered.h"

/* Claude MAIN matcher round 12: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iGameCameraUpdateTargetCircleAngle: circle camtroller target angle: with a watch gobj, mode 0 takes the scripted angle parameter (+2328, scalar or vector per +2272) with the circle offset (+2604) as yaw and up (1, 1, 0); when lead and watch are the same object, converts its rotation matrix (odd elements negated for the y-down frame) to angles plus the circle offset, up (1, 1, 1); otherwise aims along the direction to the target (ratan2 yaw, XZ-plane pitch) through func_80033410, up (1, 1, 0). Without a watch gobj, mode slots of kind 4 (camera +3684 + mode * 60) take the lead matrix angles and kind 7 the scripted angle raised by 34 with the circle offset; other kinds leave the target unchanged. Sets the target angle, up vector and the mode's circle slot (+2268) through CameraSetTarget. The mode-slot kind is read as an array member of the camera block, which gives retail's address operand order */
void iGameCameraUpdateTargetCircleAngle(uint8_t *cam)
{
    struct v4 { int32_t x, y, z, w; };
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    extern struct v4 sf_iGameCameraUpdateTargetOffset_default_8010940c;
    extern void EGSGeometry_RotationMatrixToAngleYXZ(Mat *m, struct v4 *a);
    typedef struct { int32_t kind; int32_t pad[14]; } CamSlot;
    typedef struct { uint8_t pad[3684]; CamSlot slots[8]; } CamBlock;
    struct v4 dir;
    struct v4 ang = sf_iGameCameraUpdateTargetOffset_default_8010940c;
    struct v4 up = sf_iGameCameraUpdateTargetOffset_default_8010940c;
    struct v4 off;
    Mat m;
    struct v4 off2;
    Mat m2;
    uint8_t *mode;
    uint8_t *lead = *(uint8_t **)(*(uint8_t **)(cam + 156) + 0);
    uint8_t *watch = *(uint8_t **)(*(uint8_t **)(cam + 156) + 140);
    int32_t kind;

    if (watch != 0) {
        if (*(int32_t *)(cam + 308) == 0) {
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2272))
                ang.x = *(int32_t *)(mode + 2328);
            else
                ang = *(struct v4 *)(mode + 2328);
            up.x = 1;
            up.y = 1;
            up.z = 0;
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2596))
                off.x = *(int32_t *)(mode + 2604);
            else
                off = *(struct v4 *)(mode + 2604);
            ang.x = off.x;
        } else if (lead == watch) {
            m.m[0][0] = ((int16_t *)lead)[0];
            m.m[0][1] = -((int16_t *)lead)[1];
            m.m[0][2] = ((int16_t *)lead)[2];
            m.m[1][0] = -((int16_t *)lead)[3];
            m.m[1][1] = ((int16_t *)lead)[4];
            m.m[1][2] = -((int16_t *)lead)[5];
            m.m[2][0] = ((int16_t *)lead)[6];
            m.m[2][1] = -((int16_t *)lead)[7];
            m.m[2][2] = ((int16_t *)lead)[8];
            EGSGeometry_RotationMatrixToAngleYXZ(&m, &ang);
            up.x = 1;
            up.y = 1;
            up.z = 1;
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2596))
                off2.x = *(int32_t *)(mode + 2604);
            else
                off2 = *(struct v4 *)(mode + 2604);
            ang.x += off2.x;
        } else {
            GameCameraGetDirectionToTarget(cam, &dir);
            ang.y = ratan2(dir.x, dir.z);
            EGSGeometryINT_VectorGetAngleFromXZPlane(&dir, &ang);
            ang.z = 0;
            func_80033410(cam, &ang);
            up.x = 1;
            up.y = 1;
            up.z = 0;
        }
    } else {
        kind = ((CamBlock *)cam)->slots[*(int32_t *)(cam + 308)].kind;
        if (kind == 4) {
            m2.m[0][0] = ((int16_t *)lead)[0];
            m2.m[0][1] = -((int16_t *)lead)[1];
            m2.m[0][2] = ((int16_t *)lead)[2];
            m2.m[1][0] = -((int16_t *)lead)[3];
            m2.m[1][1] = ((int16_t *)lead)[4];
            m2.m[1][2] = -((int16_t *)lead)[5];
            m2.m[2][0] = ((int16_t *)lead)[6];
            m2.m[2][1] = -((int16_t *)lead)[7];
            m2.m[2][2] = ((int16_t *)lead)[8];
            EGSGeometry_RotationMatrixToAngleYXZ(&m2, &ang);
            up.x = 1;
            up.y = 1;
            up.z = 1;
        } else if (kind == 7) {
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2272))
                ang.x = *(int32_t *)(mode + 2328);
            else
                ang = *(struct v4 *)(mode + 2328);
            ang.y += 34;
            mode = *(uint8_t **)(cam + 164);
            if (!*(int32_t *)(mode + 2596))
                off.x = *(int32_t *)(mode + 2604);
            else
                off = *(struct v4 *)(mode + 2604);
            up.x = 1;
            up.y = 1;
            up.z = 0;
            ang.x = off.x;
        } else
            return;
    }
    *(struct v4 *)(cam + 176) = ang;
    *(struct v4 *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 2268, cam + 168);
}
