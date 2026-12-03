#include "sf/recovered.h"

int iGameCameraModeUpdateDisplay_ScratchPad(uint8_t *camera)
{
    struct vec4 { int x, y, z, w; };
    extern void EGSCameraSetProjectionAngle(uint8_t *, int);
    extern void GameCameraGetCurrentPosition(uint8_t *, struct vec4 *);
    extern void GameCameraGetCurrentOrientation(uint8_t *, struct vec4 *, int *);
    extern void EGSFrameSetOrientation(uint8_t *, int, struct vec4 *, int);
    extern void iGameCameraUpdateShake(uint8_t *);
    extern void iGameCameraScrimUpdate(uint8_t *);
    extern void EGSLensFlareUpdateCamera(uint8_t *);
    uint8_t *mode = *(uint8_t **)(camera + 164);
    struct vec4 pos;
    struct { struct vec4 v; int pad[2]; int roll; } orientation;
    struct { int x, y; } proj;
    uint8_t *frame;
    if (!*(int *)(mode + 4))
        proj.x = *(int *)(mode + 12);
    else
        *(struct vec4 *)&proj = *(struct vec4 *)(mode + 12);
    EGSCameraSetProjectionAngle(*(uint8_t **)camera, proj.x);
    frame = **(uint8_t ***)camera;
    GameCameraGetCurrentPosition(camera, &pos);
    EGSFrameSetPosition((SfFrame *)frame, 0, (void *)&pos);
    GameCameraGetCurrentOrientation(camera, &orientation.v, &orientation.roll);
    EGSFrameSetOrientation(frame, 0, &orientation.v, orientation.roll);
    iGameCameraUpdateShake(camera);
    iGameCameraScrimUpdate(camera);
    EGSLensFlareUpdateCamera(*(uint8_t **)camera);
    return 1;
}
