#include "sf/recovered.h"

void iGameCameraUpdateTargetLookAtPoint(uint8_t *cam)
{
    struct v4 { int32_t v[4]; };
    extern struct v4 sf_game_camera_look_at_up_8010941c;
    extern void EGSGeometry_VectorRotateYXZ(struct v4 *in, struct v4 *rot, struct v4 *out);
    extern void CameraSetTarget(uint8_t *camera, uint8_t *target);
    struct v4 pos;
    struct v4 rot;
    struct v4 off;
    struct v4 sum;
    struct v4 up = sf_game_camera_look_at_up_8010941c;
    uint8_t *gobj;

    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 2272) == 0) {
        rot.v[0] = *(int32_t *)(gobj + 2280);
    } else {
        rot = *(struct v4 *)(gobj + 2280);
    }
    off.v[0] = 0;
    off.v[1] = 0;
    off.v[2] = 704;
    EGSGeometry_VectorRotateYXZ(&off, &rot, &off);
    gobj = *(uint8_t **)(cam + 164);
    if (*(int32_t *)(gobj + 328) == 0) {
        pos.v[0] = *(int32_t *)(gobj + 384);
    } else {
        pos = *(struct v4 *)(gobj + 384);
    }
    sum.v[0] = pos.v[0] + off.v[0];
    sum.v[1] = pos.v[1] + off.v[1];
    sum.v[2] = pos.v[2] + off.v[2];
    *(struct v4 *)(cam + 176) = sum;
    *(struct v4 *)(cam + 196) = up;
    cam[212] = 0;
    CameraSetTarget(*(uint8_t **)(cam + 164) + 972, cam + 168);
}
