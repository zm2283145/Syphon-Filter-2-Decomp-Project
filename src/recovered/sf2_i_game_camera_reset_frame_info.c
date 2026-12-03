#include "sf/recovered.h"

void iGameCameraResetFrameInfo(uint8_t *camera, int frame, int value)
{
    extern uint8_t *iGameCameraGetGobjFromFrameNumber(uint8_t *, int);
    extern void GameCameraGobjGetDefaultFrameOffset(uint8_t *, uint8_t *, int *);
    extern void CameraResetFrameInfo(uint8_t *, int, int, int *);
    struct cam { char pad[308]; int current; char pad2[3376]; struct { int a; int b; char pad[52]; } info[4]; } *cam = (struct cam *)camera;
    int offset[4];
    uint8_t *gobj;
    int *p;
    switch (frame) {
    case 0:
        cam->info[cam->current].a = value;
        break;
    case 1:
        cam->info[cam->current].b = value;
        break;
    default:
        return;
    }
    gobj = iGameCameraGetGobjFromFrameNumber(camera, frame);
    p = offset;
    GameCameraGobjGetDefaultFrameOffset(camera, gobj, p);
    CameraResetFrameInfo(camera, frame, value, p);
}
