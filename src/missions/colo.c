#include "sf/recovered.h"

void iColoTimerEndCallback(void)
{
    extern int32_t gLevelGameObjCount;
    extern SF2PlayerInfoView gPlayerInfo;
    extern uint8_t mColoTimerRunning;
    extern void ObjectExplosion(SfVector3Words12 *position, int32_t radius);
    extern void InterfaceCountdownAbort(SfAddress value);
    extern void LevelObjectiveComplete(int32_t value);
    SfVector3Words12 position;
    int32_t found = -1;
    int32_t i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        uint8_t kind = ((SF2MissionEntry76 *)gameObjectsInfo)[i].kind;
        if (kind == 112 || kind == 11) {
            SF2MissionActor *actor;
            if (kind == 11)
                found = i;
            actor = (SF2MissionActor *)gGobjArray[i];
            actor->health->current = -1;
            actor->flags_27 |= 2;
        }
    }
    if (found != -1) {
        SfMatrixTranslation32View *frame = ((SF2MissionActor *)gGobjArray[found])->node->frame;
        position.word[0] = frame->translation.word[0];
        position.word[1] = frame->translation.word[1];
        position.word[2] = frame->translation.word[2];
        position.word[1] = -position.word[1];
        ObjectExplosion(&position, 0x1800);
    }
    InterfaceCountdownAbort(gPlayerInfo.countdown_d8);
    mColoTimerRunning = 0;
    LevelObjectiveComplete(3);
}

/* SF2 COLO mission overlay routines (agent ovl-b). ColoInit and the callee/
 * global names are January 2000 prototype SYPHON.MAP names. The prototype map
 * lists no static COLO symbols, so iColoDamageDestroyedCallback,
 * iColoUseCallback and the mColo* statics are AUTHORED
 * names (not original). Struct field names are authored observations. */
void iColoDamageDestroyedCallback(int16_t index)
{
    extern uint8_t mColoTimerRunning;
    uint8_t *gobj = (uint8_t *)gGobjArray[index];
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 11
        && (gobj[0] & 0x20) && mColoTimerRunning)
        iColoTimerEndCallback();
}

void iColoUseCallback(int16_t index)
{
    extern uint8_t mColoTimerRunning;
    extern uint8_t *gLevData2;
    extern SF2PlayerInfoView gPlayerInfo;
    extern void InterfaceStartCountdown(SfAddress countdown, int32_t time,
                                        int32_t mode, void (*callback)(void));
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 11) {
        mColoTimerRunning = 1;
        InterfaceStartCountdown(gPlayerInfo.countdown_d8,
                                *(int16_t *)(gLevData2 + 42), 0,
                                iColoTimerEndCallback);
    }
}

void ColoInit(void)
{
    extern uint8_t mColoTimerRunning;
    extern int32_t mColoState_C964;
    extern int32_t mColoState_C968;
    extern uint8_t mColoFlag_C96C;
    extern SF2PlayerInfoView gPlayerInfo;
    extern void CASRequestAction(int16_t id, int32_t action);
    extern void iColoDamageDestroyedCallback(int16_t index);
    extern void iColoUseCallback(int16_t index);
    mColoState_C964 = 0;
    mColoState_C968 = 0;
    mColoFlag_C96C = 0;
    mColoTimerRunning = 0;
    DamageSetDestroyedCallback((uint32_t)iColoDamageDestroyedCallback);
    UseSetLevSpecObjCallback((uint32_t)iColoUseCallback);
    if (gContinueLevel[0] == 0)
        CASRequestAction((*(int16_t **)&gPlayerInfo)[1], 114);
}

void SF2Mission_ColoFireDispatch(uint8_t *message)
{
#define I16(base, offset) (*(int16_t *)((base) + (offset)))
#define U16(base, offset) (*(uint16_t *)((base) + (offset)))
#define I32(base, offset) (*(int32_t *)((base) + (offset)))
#define U32(base, offset) (*(uint32_t *)((base) + (offset)))
#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define POSITION(vector) do {                       \
    uint8_t *model = PTR(PTR(object, 8), 12);       \
    int32_t y, z;                                   \
    (vector).x = I32(model, 20);                    \
    y = I32(model, 24);                             \
    (vector).y = y;                                 \
    __asm__ volatile("" : : "m"((vector).y));       \
    z = I32(model, 28);                             \
    (vector).y = -y;                                \
    (vector).z = z;                                 \
} while (0)
    typedef struct {
        int32_t x, y, z;
        uint32_t opaque;
    } ColoPoint;
    extern int32_t PathHandleEx(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t, uint8_t *);
    extern void ParticleFireMove(int16_t, int32_t *);
    extern void ParticleFireHide(int16_t);
    extern char *ParticleFindGroup(int32_t);
    extern void ParticleInitEmitterPoint(void *);
    extern void ParticleInitDirection(int32_t *, int32_t, int32_t);
    extern uint8_t *ParticleInitEffectTexture(int32_t, int32_t, int32_t);
    extern uint8_t *ParticleExplosion(int32_t, int32_t *, int32_t, int32_t, int32_t);
    extern uint8_t *ParticleFireShow(int16_t, int32_t *, int32_t, int32_t);
    extern void ObjectSavePosition(uint8_t *, uint8_t *);
    extern int32_t ObjectRestorePositionNPathInfo(uint8_t *, const uint8_t *);
    extern void LevelCreateGOBJ(int32_t, SfAddress);
    extern uint8_t PathSetupEX(void *, uint8_t);
    extern int32_t rand(void);
    extern int32_t particleInitFlag;
    extern uint8_t sf_colo_path_options[];
    extern ColoPoint sf_colo_fire_direction[];
    struct {
        uint8_t end;
        uint8_t unused[7];
        ColoPoint position;
        ColoPoint direction;
    } scratch;
    register uint8_t *object __asm__("$17");
    register uint8_t *group __asm__("$18");
    register ColoPoint *direction __asm__("$19");
    int32_t kind, id, draw;
    uint8_t *emitter;

    object = (uint8_t *)(uintptr_t)gGobjArray[I32(message, 8)];
    kind = U16(message, 0);
    if (kind == 9) {
        if (!PTR(object, 12) || !(object[0] & 8))
            return;
        PathHandleEx(object, (int32_t)(uintptr_t)sf_colo_path_options, 1, 0, -1, -1, &scratch.end);
        if (!scratch.end) {
            {
                register ColoPoint *point __asm__("$16") = &scratch.position;
                if (object[39] & 2)
                    goto hide;
                __asm__("" : "=r"(point) : "0"(point));
                POSITION(scratch.position);
                ParticleFireMove(I16(object, 2), &point->x);
                ParticleFireMove((int16_t)(U16(object, 2) | 0x1000), &point->x);
            }
            if (gExeTick == 32) {
                register int32_t n __asm__("$16") = 0;
                register int32_t group_id __asm__("$4");
                /* Keep the counter and stack pointer live across the group lookup. */
                __asm__("" : "=r"(n) : "0"(n));
                group_id = I16(object, 2);
                __asm__ volatile("" : "=r"(group_id) : "0"(group_id));
                direction = &scratch.direction;
                group = (uint8_t *)ParticleFindGroup(group_id);
                __asm__("" : "=r"(direction) : "0"(direction));
                do {
                    register int32_t extent __asm__("$3");
                    scratch.direction = sf_colo_fire_direction[0];
                    ParticleInitLifeColorNoInfrared(16, 0x808080);
                    ParticleInitEmitterPoint(&scratch.position);
                    draw = rand();
                    extent = (I32(PTR(group, 0), 16) >> 1) + 31;
                    __asm__("" : "=r"(extent) : "0"(extent));
                    scratch.direction.x = (draw & 63) - extent;
                    draw = rand();
                    extent = (I32(PTR(group, 0), 24) >> 1) + 31;
                    __asm__("" : "=r"(extent) : "0"(extent));
                    scratch.direction.z = (draw & 63) - extent;
                    scratch.direction.y = rand() & 63;
                    particleInitFlag = 0;
                    ParticleInitDirection(&direction->x, 0, 0);
                    emitter = ParticleInitEffectTexture(7, 1365, -1);
                    if (emitter) {
                        U32(emitter, 4) = 0x80004000U;
                        I16(emitter, 20) = 2;
                    }
                    n++;
                } while (n < 2);
                ParticleExplosion(-1, &scratch.position.x, 0, 8192, 1);
            }
            id = I16(object, 2);
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
        } else {
hide:
            object[0] &= 0xf7;
            I16(PTR(object, 24), 8) = -1;
            object[39] = (object[39] & 0xfe) | 2;
            ParticleFireHide(I16(object, 2));
            ParticleFireHide((int16_t)(U16(object, 2) | 0x1000));
        }
    } else if (kind == 5) {
        object[0] |= 0x40;
    } else if (kind == 4) {
        object[0] &= 0xbf;
    } else if (kind == 16) {
        register uint32_t flags __asm__("$4") = object[0];
        __asm__("" : "=r"(flags) : "0"(flags));
        if (!(flags & 8) && I16(PTR(object, 24), 8) > 0) {
            register uint32_t enabled __asm__("$2");
            register uint8_t *graphics __asm__("$3") = PTR(object, 8);
            enabled = flags | 8;
            __asm__("" : "=r"(enabled) : "0"(enabled));
            __asm__("" : "=r"(graphics) : "0"(graphics));
            object[0] = enabled;
            graphics[8] &= 0xf7;
            id = I16(object, 2);
            object[39] |= 1;
            SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
            {
                register ColoPoint *point __asm__("$16");
                register int32_t *position __asm__("$5");
                register int32_t strength __asm__("$6");
                register uint8_t *model __asm__("$3") = PTR(PTR(object, 8), 12);
                register int32_t component __asm__("$2");
                register int32_t z __asm__("$3");
                __asm__ volatile("" : "=r"(model) : "0"(model));
                point = &scratch.direction;
                __asm__ volatile("" : "=r"(point) : "0"(point));
                component = I32(model, 20);
                __asm__ volatile("" : "=r"(component) : "0"(component));
                position = &point->x;
                __asm__ volatile("" : "=r"(position) : "0"(position));
                scratch.direction.x = component;
                __asm__ volatile("" : : "m"(scratch.direction.x));
                component = I32(model, 24);
                __asm__ volatile("" : "=r"(component) : "0"(component));
                strength = 4096;
                __asm__ volatile("" : "=r"(strength) : "0"(strength));
                scratch.direction.y = component;
                __asm__ volatile("" : : "m"(scratch.direction.y));
                z = I32(model, 28);
                __asm__ volatile("" : "=r"(z) : "0"(z));
                scratch.direction.y = -component;
                scratch.direction.z = z;
                emitter = ParticleFireShow(I16(object, 2), position, strength, 17);
                I16(emitter, 26) = 0;
                emitter = ParticleFireShow((int16_t)(U16(object, 2) | 0x1000), &point->x, 6144, 16);
            }
            I16(emitter, 26) = 0;
        }
    } else if (kind == 39) {
        ObjectSavePosition(object, message);
    } else if (kind == 40) {
        if ((uint8_t)ObjectRestorePositionNPathInfo(object, message)) {
            id = I16(object, 2);
            object[0] &= 0xf7;
            SysPostMessage(16, 5, id, id, 0, 0, 0, 0);
        } else if (I16(PTR(object, 24), 8) > 0) {
            PTR(object, 8)[8] |= 8;
        } else {
            object[39] |= 2;
        }
    } else if (kind == 2) {
        register uint8_t *actor __asm__("$4");
        register uint8_t *graphics __asm__("$3");
        register int32_t reset __asm__("$2");
        register uint32_t flags __asm__("$2");
        object[38] = 0;
        LevelCreateGOBJ(I16(object, 2), 0);
        actor = object;
        __asm__("" : "=r"(actor) : "0"(actor));
        reset = 255;
        __asm__("" : "=r"(reset) : "0"(reset));
        actor[37] = reset;
        __asm__("" : : "m"(actor[37]));
        flags = actor[0];
        __asm__("" : "=r"(flags) : "0"(flags));
        graphics = PTR(actor, 8);
        __asm__("" : "=r"(graphics) : "0"(graphics));
        actor[0] = flags & 0xb7;
        graphics[8] |= 8;
        PathSetupEX(actor, 1);
    }
#undef POSITION
#undef PTR
#undef U32
#undef I32
#undef U16
#undef I16
}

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

void SF2Mission_ColoTriggerChain(uint8_t *start)
{
    typedef struct {
        uint8_t reserved[48];
        int32_t next;
        uint8_t tail[24];
    } TriggerInfo;
    extern int32_t mColoState_C964;
    extern void SysPlaySong(int32_t bank, int32_t cue, void *source, int32_t flags);
    extern int32_t PathGetVelocity(void *object);
    register uint8_t *object __asm__("$16") = start;
    register int32_t next __asm__("$17");
    register uint32_t tick __asm__("$18") = gExeTick;
    register uint8_t *origin __asm__("$19");
    int32_t id;
    register int32_t first __asm__("$3");

    *(uint32_t *)(object + 4) = tick;
    SysPlaySong(0, 11, object, 0);
    id = *(int16_t *)(object + 2);
    SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    first = *(int16_t *)(object + 2);
    mColoState_C964 = 1;
    next = ((TriggerInfo *)gameObjectsInfo)[first].next;
    origin = object;
    while (next != -1) {
        register uint32_t flags __asm__("$2");
        object = (uint8_t *)(uintptr_t)gGobjArray[next];
        flags = object[1] & 0x80;
        __asm__("" : "=r"(flags) : "0"(flags));
        if (flags) {
            tick += PathGetVelocity(object);
        } else {
            register int32_t fallback __asm__("$2") = 10;
            __asm__("" : "=r"(fallback) : "0"(fallback));
            tick += fallback;
        }
        *(uint32_t *)(object + 4) = tick;
        SysPostMessage(9, 4, *(int16_t *)(origin + 2), next, 0, 0, 0, 0);
        next = ((TriggerInfo *)gameObjectsInfo)[*(int16_t *)(object + 2)].next;
        mColoState_C964++;
    }
}

void SF2Mission_ColoSmokeEffect(uint8_t *object)
{
    extern void ParticleSmoke(int32_t owner, int32_t *position,
                              const void *preset, int32_t scale, int32_t flags);
    extern void GameCameraShakeStop(uint8_t *shake);
    extern void SysStopSong(int32_t bank, int32_t song);
    extern int32_t mColoSmokeState;
    extern uint8_t mColoSmokePreset[], mColoShake[];
    int32_t point[4];
    register uint8_t *graphics __asm__("$2");
    register uint8_t *model __asm__("$3");
    register int32_t owner __asm__("$4");
    register int32_t *position __asm__("$5");
    register const uint8_t *preset __asm__("$6");
    register int32_t scale __asm__("$7");
    register int32_t x __asm__("$2");
    int32_t y, z;

    graphics = *(uint8_t **)(object + 8);
    owner = -1;
    __asm__("" : "=r"(graphics), "=r"(owner) : "0"(graphics), "1"(owner));
    model = *(uint8_t **)(graphics + 12);
    __asm__ volatile("" : "=r"(model) : "0"(model));
    position = point;
    __asm__ volatile("" : "=r"(position) : "0"(position));
    x = *(int32_t *)(model + 20);
    __asm__ volatile("" : "=r"(x) : "0"(x));
    preset = mColoSmokePreset;
    __asm__ volatile("" : "=r"(preset) : "0"(preset));
    point[0] = x;
    __asm__ volatile("" : : "m"(point[0]));
    y = *(int32_t *)(model + 24);
    __asm__ volatile("" : "=r"(y) : "0"(y));
    scale = 4096;
    __asm__("" : "=r"(y), "=r"(scale) : "0"(y), "1"(scale));
    mColoSmokeState = 0;
    point[1] = y;
    __asm__ volatile("" : : "m"(point[1]));
    z = *(int32_t *)(model + 28);
    point[1] = -y;
    point[2] = z;
    ParticleSmoke(owner, position, preset, scale, 0);
    GameCameraShakeStop(mColoShake);
    SysStopSong(0, 11);
}
