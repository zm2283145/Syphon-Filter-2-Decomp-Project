#include "sf/recovered.h"

void iJoystickAdjustCameraPitchAndDistance(uint8_t *joy)
{
    struct q { int v[4]; };
    struct mv { struct q a; struct q b; };
    extern struct q sf_joystick_camera_move_8010a3f0;
    extern void CameraSetTarget(uint8_t *, uint8_t *);
    extern void CameraSetMoveValue(uint8_t *, uint8_t *, int, uint8_t *);
    uint8_t *p = *(uint8_t **)(joy + 32);
    uint8_t *cam = *(uint8_t **)(p + 224);

    if (*(uint32_t *)(*(uint8_t **)(p + 220) + 492) >= 2
        && (*(int *)(cam + 308) == 0 || *(int *)(cam + 308) == 3)) {
        uint8_t *move;
        uint8_t *ref;
        int dist;
        GameCameraCurrentModeGetDefaultDistance(cam, (uint32_t *)&dist);
        move = cam + 168;
        ref = *(uint8_t **)(cam + 164) + 1944;
        dist /= 2;
        *(int *)(move + 8) = dist;
        move[44] = 0;
        CameraSetTarget(ref, move);
    }
    if (*(int *)(cam + 308) == 0) {
        uint8_t *move = cam + 168;
        struct mv m;
        m.a = sf_joystick_camera_move_8010a3f0;
        m.b.v[0] = 1;
        m.b.v[1] = 0;
        m.b.v[2] = 0;
        *(struct q *)(move + 8) = m.a;
        *(struct q *)(move + 28) = m.b;
        move[44] = 0;
        CameraSetMoveValue(*(uint8_t **)(cam + 164) + 2424, *(uint8_t **)(cam + 164) + 2456, *(int *)(*(uint8_t **)(cam + 164) + 2272), move);
    }
}
