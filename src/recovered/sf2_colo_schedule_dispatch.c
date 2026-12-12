#include "sf/recovered.h"

void SF2Mission_ColoScheduleDispatch(uint8_t *message)
{
#define I16(p, n) (*(int16_t *)((p) + (n)))
#define U16(p, n) (*(uint16_t *)((p) + (n)))
#define U32(p, n) (*(uint32_t *)((p) + (n)))
#define PTR(p, n) (*(uint8_t **)((p) + (n)))
    typedef struct {
        int32_t coord[4];
    } ColoPoint;
    extern void PathGetPoint(uint8_t *, int32_t, ColoPoint *);
    extern void MovementAddGobj(uint8_t *);
    extern uint8_t ColoMovementDone(uint8_t *);
    extern void SysSetSongVolPan(int32_t, int32_t, uint8_t *, int32_t, int32_t, int32_t);
    extern void MovementRemoveGobj(uint8_t *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void ParticleSmoke(int32_t, int32_t *, const void *, int32_t, int32_t);
    extern void SF2Mission_ColoSmokeEffect(uint8_t *);
    extern void SF2Mission_ColoTriggerChain(uint8_t *);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern void DamageGOBJDestroy(uint8_t *, uint8_t *, int32_t);
    extern void GameCameraShakeStart(uint8_t *, uint8_t *, int32_t, int32_t, uint8_t *, int32_t, ColoPoint *);
    extern int32_t PathGetVelocity(uint8_t *);
    extern void ColoSchedule(void (*)(uint8_t *), int32_t, uint8_t *);
    extern int32_t PathGetNumPoints(uint8_t *);
    extern void LevelCreateGOBJ(int32_t, SfAddress);
    extern uint8_t PathSetupEX(void *, uint8_t);
    extern void MovementGobjInit(uint8_t *, int32_t, ColoPoint *, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, int32_t, int32_t);
    extern void CollisionGobjBasicInit(uint8_t *, uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern uint8_t *colo_primary_player, *colo_camera, *colo_other_camera;
    extern uint8_t colo_multiplayer, colo_fixed_origin;
    extern uint32_t mColoSmokeState, mColoState_C964;
    extern uint8_t mColoSmokePreset[], mColoShake[], mColoShakeParams[];
    extern ColoPoint mColoShakeOrigin;
    register uint8_t *object __asm__("$17") = (uint8_t *)(uintptr_t)gGobjArray[U32(message, 8)];
    register uint8_t *shake __asm__("$19");
    register uint8_t *params __asm__("$18");
    register int32_t stop __asm__("$16");
    ColoPoint point, position;
    uint32_t kind = U16(message, 0), flags;
    int32_t index, id;

    if (kind == 9) {
        register uint32_t tick __asm__("$3");
        register uint32_t deadline __asm__("$2");
        register uint32_t due __asm__("$2");
        if (!PTR(object, 12))
            return;
        tick = gExeTick;
        __asm__ volatile("" : "=r"(tick) : "0"(tick));
        deadline = U32(object, 4);
        __asm__ volatile("" : "=r"(deadline) : "0"(deadline));
        due = deadline < tick;
        __asm__ volatile("" : "=r"(due) : "0"(due));
        stop = 0;
        if (due) {
            register uint32_t status __asm__("$2");
            register uint32_t mode __asm__("$3");
            status = object[1];
            __asm__("" : "=r"(status) : "0"(status));
            mode = status & 7;
            __asm__("" : "=r"(mode) : "0"(mode));
            if (!mode) {
                object[1] = (status & 0xf8) | 2;
                PathGetPoint(object, 1, &point);
                MovementAddGobj(object);
                I16(PTR(object, 12), 262) = point.coord[1];
            } else if (mode == 2) {
                if (!ColoMovementDone(object)) {
                    SysSetSongVolPan(0, 11, object, 0, -1, -1);
                } else {
                    object[1] = (object[1] & 0xf8) | 4;
                    MovementRemoveGobj(object);
                    PathSetPositionToPoint(object, 1);
                    ++mColoSmokeState;
                    stop = 1;
                    if (!(mColoSmokeState & 2)) {
                        SysPlaySong(1, 15, object, 0);
                    } else {
                        register uint8_t *graphics __asm__("$2");
                        register uint8_t *model __asm__("$3");
                        register int32_t owner __asm__("$4");
                        register int32_t *coords __asm__("$5");
                        register const uint8_t *preset __asm__("$6");
                        register int32_t scale __asm__("$7");
                        register int32_t x __asm__("$2");
                        int32_t y, z;
                        SysPlaySong(1, 16, object, 0);
                        graphics = PTR(object, 8);
                        __asm__ volatile("" : "=r"(graphics) : "0"(graphics));
                        /* Keep this constant in the graphics load delay slot. */
                        __asm__ volatile("li %0,-1" : "=r"(owner));
                        model = PTR(graphics, 12);
                        __asm__ volatile("" : "=r"(model) : "0"(model));
                        coords = position.coord;
                        __asm__ volatile("" : "=r"(coords) : "0"(coords));
                        x = U32(model, 20);
                        __asm__ volatile("" : "=r"(x) : "0"(x));
                        preset = mColoSmokePreset;
                        __asm__ volatile("" : "=r"(preset) : "0"(preset));
                        position.coord[0] = x;
                        __asm__ volatile("" : : "m"(position.coord[0]));
                        y = U32(model, 24);
                        __asm__ volatile("" : "=r"(y) : "0"(y));
                        scale = 4096;
                        __asm__("" : "=r"(y), "=r"(scale) : "0"(y), "1"(scale));
                        position.coord[1] = y;
                        __asm__ volatile("" : : "m"(position.coord[1]));
                        z = U32(model, 28);
                        position.coord[1] = -y;
                        position.coord[2] = z;
                        ParticleSmoke(owner, coords, preset, scale, 0);
                    }
                    if (mColoState_C964 == mColoSmokeState)
                        SF2Mission_ColoSmokeEffect(object);
                }
            }
        }
        {
            register uint32_t ended __asm__("$2") = (uint8_t)stop;
            __asm__("" : "=r"(ended) : "0"(ended));
            if (ended)
                return;
            __asm__("" : "=r"(ended) : "0"(ended));
        }
        {
            id = I16(object, 2);
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
        }
    } else if (kind == 5) {
        CobjAddBulletCollisionBoxGobj(object, 1, 0, 0);
        CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)object, 1, 0, 1, 1);
    } else if (kind == 4) {
        CobjRemoveBulletCollisionBoxGobj(object);
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)object);
    } else if (kind == 24) {
        if ((object[1] & 7) == 2) {
            register uint8_t *sender __asm__("$16");
            sender = (uint8_t *)(uintptr_t)gGobjArray[U32(message, 4)];
            if (I16(PTR(sender, 24), 8) > 0)
                DamageGOBJDestroy(sender, object, 16);
            if (I16(sender, 2) == I16(colo_primary_player, 2))
                sender[39] |= 8;
        }
    } else if (kind == 18 || kind == 16) {
        register ColoPoint *origin __asm__("$16");
        register int32_t delay __asm__("$2");
        register int32_t *camera __asm__("$4");
        register int32_t target __asm__("$6");
        register int32_t enabled __asm__("$7");
        register uint8_t *shake_arg __asm__("$5");
        register uint32_t multiple __asm__("$2");
        if (I16(PTR(object, 24), 8) <= 0 || (object[1] & 7))
            return;
        if (!colo_fixed_origin)
            mColoShakeOrigin = *(ColoPoint *)PTR(colo_primary_player, 12);
        shake = mColoShake;
        __asm__ volatile("" : "=r"(shake) : "0"(shake));
        shake_arg = shake;
        __asm__ volatile("" : "=r"(shake_arg) : "0"(shake_arg));
        target = -1;
        enabled = 1;
        __asm__ volatile("" : "=r"(target), "=r"(enabled) : "0"(target), "1"(enabled));
        params = mColoShakeParams;
        __asm__ volatile("" : "=r"(params) : "0"(params));
        camera = (int32_t *)colo_camera;
        __asm__ volatile("" : "=r"(camera) : "0"(camera));
        origin = &mColoShakeOrigin;
        __asm__ volatile("" : "=r"(origin) : "0"(origin));
        GameCameraShakeStart((uint8_t *)camera, shake_arg, target, enabled, params, 0, origin);
        multiple = colo_multiplayer;
        __asm__ volatile("" : "=r"(multiple) : "0"(multiple));
        shake_arg = shake;
        if (multiple) {
            __asm__("" : "=r"(shake_arg) : "0"(shake_arg));
            target = -1;
            __asm__ volatile("" : "=r"(target) : "0"(target));
            camera = (int32_t *)colo_other_camera;
            __asm__ volatile("" : "=r"(camera) : "0"(camera));
            GameCameraShakeStart((uint8_t *)camera, shake_arg, target, 1, params, 0, origin);
        }
        delay = object[1] & 0x80;
        __asm__("" : "=r"(delay) : "0"(delay));
        if (delay)
            delay = PathGetVelocity(object);
        else
            delay = 10;
        __asm__("" : "=r"(delay) : "0"(delay));
        ColoSchedule(SF2Mission_ColoTriggerChain, delay, object);
    } else if (kind == 39) {
        U32(PTR(message, 12), 0) = object[1];
    } else if (kind == 40) {
        flags = U32(PTR(message, 12), 0);
        object[1] = flags;
        if (I16(PTR(object, 24), 8) > 0) {
            index = 0;
            if ((flags & 7) == 4)
                index = PathGetNumPoints(object) - 1;
            PathGetPoint(object, index, &point);
            EGSFrameSetPosition((SfFrame *)PTR(PTR(object, 8), 12), 0, (const uint32_t *)&point);
        } else {
            object[39] |= 2;
        }
    } else if (kind == 2) {
        object[38] = 0;
        LevelCreateGOBJ(I16(object, 2), 0);
        PathSetupEX(object, 1);
        {
            register uint32_t state __asm__("$2");
            if (PTR(object, 12))
                state = object[1] | 0x80;
            else
                state = object[1] & 0x7f;
            __asm__("" : "=r"(state) : "0"(state));
            object[1] = state;
            __asm__ volatile("" : : "m"(object[1]));
        }
        {
            register uint8_t *actor __asm__("$4") = object;
            register int32_t zero __asm__("$5") = 0;
            __asm__ volatile("" : "=r"(actor) : "0"(actor));
            __asm__ volatile("" : "=r"(zero) : "0"(zero));
            object[38] = 6;
            U32(PTR(object, 8), 24) = 0;
            PTR(object, 8)[9] = 21;
            U32(object, 4) = 0;
            object[1] &= 0xf8;
            PathGetPoint(actor, zero, &position);
        }
        MovementGobjInit(object, 0, &position, 0, 0);
        PhysicsGobjBasicInit(object, 0x1e000, 1);
        CollisionGobjBasicInit(object, PTR(PTR(object, 12), 4), 819, 2048, 2048, 819);
    }
#undef PTR
#undef U32
#undef U16
#undef I16
}
