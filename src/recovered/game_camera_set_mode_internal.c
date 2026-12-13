#include "sf/recovered.h"

/* Select the mode's frames and offset preset, reset affected move channels,
 * then install the follow limits. The third argument is unused in retail. */
int iGameCameraSetMode(uint8_t *cam, int mode, uint8_t flag, uint8_t cut)
{
    typedef struct {
        int x, y, z, w;
    } Vec;
    typedef struct {
        int p[8];
    } Params;
    typedef struct {
        int index, pad;
        void *a, *b;
        uint8_t *target, *move;
        Params params;
        uint8_t flag;
    } Mode;
    typedef struct {
        int pad;
        Vec offset, angle;
        int zoom, extra, res;
        Vec maxV, maxA, spring, v[8];
    } Preset;
    extern const Vec cameraZero;
    extern int32_t CameraSetMoveValue(SfOffset4 *, SfOffset4 *, uint32_t, SfCameraMoveScratch *);
    extern int32_t iGameCameraGetAdditionalYOffsetDuringHang(uint8_t *, uint8_t);
    extern int32_t CameraSetTarget(SfCameraMoveChannel *, SfCameraMoveScratch *);
    extern void iGameCameraResetFrameInfo(uint8_t *, int, int);
    extern void gameCameraSetFollowSpringiness(uint8_t *, SfOffset4 *, SfOffset4 *, int32_t *, SfOffset4 *,
                                               uint8_t);
    extern void gameCameraSetFollowMaxAcceleration(uint8_t *, SfOffset4 *, int32_t *, SfOffset4 *, uint8_t);
    extern void gameCameraSetFollowMaxVelocity(uint8_t *, SfOffset4 *, int32_t *, SfOffset4 *, uint8_t);
    extern void GameCameraRequestCut(uint8_t *);
#define STATE (*(uint8_t **)(cam + 164))
#define FIRST (*(uint8_t **)(cam + 220))
#define SECOND (*(uint8_t **)(cam + 224))
#define MODE (*(int *)(cam + 308))
#define VALUE (*(Vec *)(cam + 176))
#define MASK (*(Vec *)(cam + 196))
#define ALL(a, b, c)                                                                                       \
    mask.x = (a);                                                                                          \
    mask.y = (b);                                                                                          \
    mask.z = (c)
#define APPLY(v)                                                                                           \
    VALUE = (v);                                                                                           \
    MASK = mask;                                                                                           \
    cam[212] = 1
#define SCRATCH ((SfCameraMoveScratch *)(cam + 168))
#define MOVE(i, loc, to, base)                                                                             \
    {                                                                                                      \
        uint8_t *p;                                                                                        \
        APPLY(preset->v[i]);                                                                               \
        p = STATE;                                                                                         \
        CameraSetMoveValue((SfOffset4 *)(p + loc), (SfOffset4 *)(p + to), *(uint32_t *)(p + base),         \
                           SCRATCH);                                                                       \
    }
#define TARGET(off) CameraSetTarget((SfCameraMoveChannel *)(STATE + off), SCRATCH)
#define RESET(off)                                                                                         \
    {                                                                                                      \
        uint8_t *p = STATE + off;                                                                          \
        CameraSetMoveValue((SfOffset4 *)(p + 12), 0, *(uint32_t *)(p + 4), SCRATCH);                       \
        *(int *)(p + 28) = 0;                                                                              \
        *(int *)(p + 32) = 0;                                                                              \
        *(int *)(p + 36) = 0;                                                                              \
        *(int *)(p + 44) = 0;                                                                              \
        *(int *)(p + 48) = 0;                                                                              \
        *(int *)(p + 52) = 0;                                                                              \
    }
#define LINK(obj, field)                                                                                   \
    if (obj && *(uint8_t **)(obj + 8))                                                                     \
    entry->field = *(void **)(*(uint8_t **)(obj + 8) + 12)
    Mode *entry = (Mode *)(cam + 3680 + mode * 60);
    int previous = MODE;
    Preset *preset = (Preset *)(cam + 320 + entry->index * 224);
    Vec mask = cameraZero;
    Vec offset;
    Vec angle, prev;
    Params params;
    int spring, accel, speed;
    register SfOffset4 *axes __asm__("$16");
    register uint8_t *cameraArg __asm__("$4");
    register SfOffset4 *presetArg __asm__("$5");
    register SfOffset4 *scaleArg __asm__("$6");
    register int *springPtr __asm__("$7");
    uint8_t resetAngle;
    uint8_t resetOffset;
    int zoom = preset->zoom;
    uint8_t resetZoom;
    offset = preset->offset;
    resetAngle = previous == 17;
    resetOffset = resetAngle;
    resetZoom = resetAngle;
    MODE = mode;
    ALL(1, 1, 1);
    MOVE(7, 2440, 2472, 2272);
    MOVE(6, 2424, 2456, 2272);
    switch (mode) {
    case 5:
    case 14:
        entry->a = *(void **)(cam + 232);
        entry->b = 0;
        break;
    case 6:
    case 13:
        entry->a = *(void **)(cam + 232);
        LINK(FIRST, b);
        break;
    case 3:
    case 7:
    case 17:
        LINK(FIRST, a);
        LINK(SECOND, b);
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        /* Some modes write only the active components before copying the whole packet. */
        __asm__("" : "=m"(angle), "=m"(prev));
        if ((*(uint8_t **)(FIRST + 16))[12] == 8) {
            offset.y += iGameCameraGetAdditionalYOffsetDuringHang(cam, 0);
            resetOffset = 1;
        }
        LINK(FIRST, a);
        entry->b = 0;
        ALL(1, 0, 0);
        if (mode == 11)
            angle.x = preset->angle.x;
        else {
            uint8_t *p;
            ALL(1, 1, 0);
            p = STATE;
            if (!*(int *)(p + 2272))
                prev.x = *(int *)(p + 2280);
            else
                prev = *(Vec *)(p + 2280);
            if ((preset->angle.x - prev.x >= 0 ? preset->angle.x - prev.x : prev.x - preset->angle.x) < 114)
                angle.x = preset->angle.x;
            else
                angle.x = prev.x;
            angle.y = prev.y;
        }
        APPLY(angle);
        TARGET(2268);
        break;
    case 12:
    case 15:
    case 16: {
        int off = mode * 60;
        uint8_t *p = cam + off;
        Mode *m = (Mode *)(p + 3680);
        FIRST = m->target;
        SECOND = m->move;
        params = m->params;
        angle.x = params.p[5];
        angle.y = params.p[6];
        angle.z = params.p[7];
        cam[4762] = m->flag;
    }
        switch (mode) {
        case 15:
            SECOND = 0;
            entry->a = cam + 272;
            LINK(FIRST, b);
            EGSFrameSetPosition((SfFrame *)(cam + 272), 0, (void *)&angle);
            preset->zoom = 0;
            break;
        case 12:
        case 16:
            SECOND = 0;
            LINK(FIRST, a);
            entry->b = 0;
            break;
        }
        break;
    default:
        LINK(FIRST, a);
        entry->b = entry->a;
        if (mode == 1 || mode == 4) {
            ALL(1, 0, 0);
            APPLY(preset->angle);
            TARGET(2268);
        }
    }
    ALL(1, 1, 1);
    MOVE(0, 2488, 2536, 2272);
    MOVE(1, 2504, 2552, 2272);
    MOVE(2, 2520, 2568, 2272);
    MOVE(3, 2812, 2860, 2596);
    MOVE(4, 2828, 2876, 2596);
    MOVE(5, 2844, 2892, 2596);
    iGameCameraResetFrameInfo(cam, 0, (int)entry->a);
    iGameCameraResetFrameInfo(cam, 1, (int)entry->b);
    ALL(1, 1, 1);
    APPLY(offset);
    TARGET(648);
    if (resetOffset) {
        VALUE = offset;
        MASK = mask;
        RESET(648);
    }
    ALL(1, 1, 1);
    APPLY(preset->angle);
    TARGET(2592);
    if (resetAngle) {
        VALUE = preset->angle;
        MASK = mask;
        RESET(2592);
    }
    VALUE.x = preset->zoom;
    cam[212] = 1;
    TARGET(1944);
    if (resetZoom) {
        VALUE.x = preset->zoom;
        RESET(1944);
    }
    if (preset->extra >= 0) {
        VALUE.x = preset->extra;
        cam[212] = 1;
        TARGET(0);
    }
    cameraArg = cam;
    presetArg = (SfOffset4 *)&preset->spring;
    scaleArg = 0;
    springPtr = &spring;
    ALL(1, 1, 1);
    /* Retail takes the shared mask address after preparing the four register arguments. */
    __asm__("la %0,%1"
            : "=r"(axes)
            : "m"(mask), "r"(cameraArg), "r"(presetArg), "r"(scaleArg), "r"(springPtr));
    spring = preset->spring.x;
    accel = preset->maxA.x;
    speed = preset->maxV.x;
    gameCameraSetFollowSpringiness(cameraArg, presetArg, scaleArg, springPtr, axes, 1);
    gameCameraSetFollowMaxAcceleration(cam, (SfOffset4 *)&preset->maxA, &accel, axes, 1);
    gameCameraSetFollowMaxVelocity(cam, (SfOffset4 *)&preset->maxV, &speed, axes, 1);
    if (cut == 1)
        GameCameraRequestCut(cam);
    preset->zoom = zoom;
    cam[312] = 1;
#undef STATE
#undef FIRST
#undef SECOND
#undef MODE
#undef VALUE
#undef MASK
#undef ALL
#undef APPLY
#undef SCRATCH
#undef MOVE
#undef TARGET
#undef RESET
#undef LINK
    return 1;
}
