#include "sf/recovered.h"

/* Bulk sweep round 36: MAIN routines with SYPHON.MAP names. Three are ports of the matched SF3
 * (Syphon Filter 3) source, re-targeted to SF2's structure offsets and callee names; SysStopMovie
 * is an SF2 hand draft. Each is compiled with gcc-2.7.2-psx and checked against its retail address
 * and SHA-256; the manifest records any assembler flags. File-scope types carry per-routine
 * prefixes (SfJs*, SfPk*) so the four bodies share one translation unit. */

/* SysStopMovie (0x8002BE68): tears down a playing movie. Mutes master volume, deletes the movie
 * display, restores 384x240 / 16-bit mode and the terrain stream, pops the movie system state,
 * closes the stream and re-pages the VRAM pages it evicted, re-enables the interface fade, posts
 * the queued completion message (or end-of-level), restores volume, runs and clears the done
 * callback and marks the movie slot free. */
void SysStopMovie(void)
{


    typedef struct {
        uint8_t id;
        uint8_t msg;
        uint8_t pad2;
        uint8_t playing;
        uint8_t pad4[8];
        int32_t arg0;
        int32_t arg1;
    } MovieInfo;
    extern MovieInfo gMovieInfo;
    extern uint8_t gTexturePageMap[];
    extern int32_t sState __asm__("gSystemState");
    extern void (*gSysMovieDoneCallback)(void);
    extern void SysSoundSetMasterVolume(int32_t which, int32_t volume);
    extern void EGSDisplayMovieMalloc(int32_t a, int32_t b);
    extern void EGSDisplayFlush(void);
    extern void StreamVramPage(int32_t page, int32_t mode);
    extern void FadeCB(void);
    extern void GameSysEOL(void);
    int32_t volume = SysSoundGetMasterVolume(2);
    int32_t i;
    int32_t msg;

    SysSoundSetMasterVolume(2, 0);
    EGSDisplayDeleteMovie(gCameraArray);
    EGSDeviceGraphicsSetResolution(384, 240);
    EGSDeviceGraphicsSetColorMode(0);
    EGSDisplayMovieMalloc(0, 0);
    UnpauseTerrainStream();
    UnpauseTerrainStream();
    if (sState == 3)
        SysStatePop();
    if (gMovieInfo.playing) {
        MovieClose();
        EGSDisplayFlush();
        if (sState != 4 && !(sState == 11 || sState == 12)) {
            for (i = 0; i < 12; i++) {
                if (gTexturePageMap[i])
                    StreamVramPage(i, 0);
                if (gTexturePageMap[i + 16])
                    StreamVramPage(i + 16, 0);
            }
            StreamSynchronous();
        }
    }
    if (sState != 4) {
        InterfaceForceOff(0, 1);
        InterfaceSetMode(0, 10);
        InterfaceSetDoneCallback(0, (SfAddress)FadeCB);
    }
    msg = gMovieInfo.msg;
    gMovieInfo.playing = 0;
    if (msg != 0) {
        if (msg == 31)
            EGSDisplayQueueInterrupt((SfAddress)GameSysEOL, 2, 0);
        else
            SysPostMessage(msg, 3, gMovieInfo.arg0, gMovieInfo.arg1, 0, 0, 0, 0);
    }
    SysSoundSetMasterVolume(2, volume);
    EGSDisplayFlush();
    if (gSysMovieDoneCallback != 0) {
        void (*cb)(void) = gSysMovieDoneCallback;

        gSysMovieDoneCallback = 0;
        cb();
    }
    if (sState == 0)
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, gMovieInfo.id | 0x1E0000, 0, 0, 0);
    gMovieInfo.id = 255;
}

/* iJoystickUpdateTargetAngle (0x80053664): port of the SF3 routine. Updates the camera target
 * angles from the joystick delta, wraps each axis with a nested inline helper, and re-targets or
 * shifts the camera. SF2 keeps the joystick block at +0xDC/+0xE0 (SF3: +0xF4/+0xF8). */
typedef struct { int32_t vx, vy, vz, pad; } SfJsVec;

extern void CameraSetTarget(void *a, void *b);
extern void CameraShiftTarget(void *a, void *b);
extern void iJoystickResetRotationInfo(uint8_t *js, SfJsVec *ang);
extern void iJoystickUpdateRotationInfo(uint8_t *js, SfJsVec *ang);


void iJoystickUpdateTargetAngle(uint8_t *obj, SfJsVec *delta, uint8_t force)
{
    uint8_t *p = *(uint8_t **)(obj + 0x20);
    uint8_t *js = *(uint8_t **)(p + 0xDC);
    uint8_t *cam = *(uint8_t **)(p + 0xE0);
    auto inline void wrap(int32_t *a);
    auto inline void wrap(int32_t *a) { *a &= 0xFFF; if (*a > 0x800) *a -= 0x1000; }
    SfJsVec ang;
    SfJsVec scale;
    SfJsVec cur;
    int32_t diff;
    int32_t mode;

    cur = *(SfJsVec *)(*(uint8_t **)(obj + 0xC) + 0x80);
    if (*(int32_t *)(js + 0x234) != 0 || *(int32_t *)(js + 0x238) != 0 || *(int32_t *)(js + 0x23C) != 0)
        ang = *(SfJsVec *)(js + 0x224);
    else
        ang = cur;

    mode = *(int32_t *)(js + 0x24C);
    if (mode == 1) {
        if (*(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x8E0) == 0)
            ang.vx = *(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x918);
        else
            ang = *(SfJsVec *)(*(uint8_t **)(cam + 0xA4) + 0x918);
    } else if ((uint32_t)(mode - 2) < 2) {
        scale.vx = 1;
        scale.vy = 1;
        scale.vz = 0;
        *(SfJsVec *)(cam + 0xB0) = *delta;
        *(SfJsVec *)(cam + 0xC4) = scale;
        *(uint8_t *)(cam + 0xD4) = 1;
        CameraShiftTarget(*(uint8_t **)(cam + 0xA4) + 0x8DC, cam + 0xA8);
        if (*(int32_t *)(js + 0x24C) == 3) {
            if (*(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x8E0) == 0)
                ang.vx = *(int32_t *)(*(uint8_t **)(cam + 0xA4) + 0x918);
            else
                ang = *(SfJsVec *)(*(uint8_t **)(cam + 0xA4) + 0x918);
        } else {
            ang = cur;
        }
    } else if ((uint32_t)(mode - 4) < 2) {
        int32_t sub = *(int32_t *)(js + 0x248);
        if (sub == 1) {
            if ((*(uint8_t *)(js + 0x211) != sub
                 || (uint32_t)(*(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) - 1) >= 2
                 || *(uint8_t *)(cam + 0x129A) != 0)
                && !(*(int32_t *)(js + 0x18) & 4)
                && ((uint32_t)(*(int32_t *)(js + 0x1F4) - 2) >= 2
                    || (*(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 1
                        && *(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 2
                        && *(uint8_t *)(*(uint8_t **)(obj + 0x10) + 0xC) != 9))) {
                ang = *(SfJsVec *)(*(uint8_t **)(obj + 0xC) + 0x80);
                if (*(uint32_t *)(js + 0x1EC) >= 2) {
                    ang.vy += 0x800;
                    wrap(&ang.vy);
                }
            } else {
                uint8_t *c = *(uint8_t **)(cam + 0xA4);
                if (*(int32_t *)(c + 0x8E0) == 0)
                    ang.vx = *(int32_t *)(c + 0x918);
                else
                    ang = *(SfJsVec *)(c + 0x918);
            }
        } else if (sub == 3) {
            uint8_t *c = *(uint8_t **)(cam + 0xA4);
            if (*(int32_t *)(c + 0x8E0) == 0)
                ang.vx = *(int32_t *)(c + 0x918);
            else
                ang = *(SfJsVec *)(c + 0x918);
        }
        ang.vx += delta->vx;
        wrap(&ang.vx);
        ang.vy += delta->vy;
        wrap(&ang.vy);
        ang.vz += delta->vz;
        wrap(&ang.vz);
        if (*(int32_t *)(js + 0x18) & 4) {
            diff = *(int16_t *)(js + 0x2DC) - ang.vy;
            wrap(&diff);
            if (*(uint8_t *)(js + 0x211) != 1 && diff != 0) {
                int32_t a, b;
                a = diff;
                if (a > 0)
                    a = 1;
                else
                    a >>= 31;
                b = delta->vy;
                if (b > 0)
                    b = 1;
                else
                    b >>= 31;
                if (a == b)
                    goto done;
            }
            *(int32_t *)(js + 0x18) &= ~4;
        done:;
        }
        if (*(int32_t *)(js + 0x24C) == 5) {
            scale.vx = 1;
            scale.vy = 1;
            scale.vz = 0;
            *(SfJsVec *)(cam + 0xB0) = ang;
            *(SfJsVec *)(cam + 0xC4) = scale;
            *(uint8_t *)(cam + 0xD4) = 1;
            CameraSetTarget(*(uint8_t **)(cam + 0xA4) + 0x8DC, cam + 0xA8);
        }
    }
    if (*(int32_t *)(js + 0x24C) != *(int32_t *)(js + 0x248))
        force = 1;
    if (!force)
        iJoystickUpdateRotationInfo(js, &ang);
    else
        iJoystickResetRotationInfo(js, &ang);
}

/* ParticleDisplayPolyWorld (0x800760B4): port of the SF3 routine. Walks a particle group's live
 * list (next pointer at +0x0C in SF2), transforms each particle to screen space and emits a
 * flat or textured poly, freeing particles whose movement update expires. The camera flag test
 * reads gCameraArray+6 directly. */
void ParticleDisplayPolyWorld(uint8_t *group)
{

    typedef struct { int32_t x, y, z, pad; } SfWorldVec;
    typedef struct { uint32_t rgb : 24; uint32_t code : 8; } SfRgb;
    extern uint32_t gSystemTick[];
    extern int16_t cosTable[];
    extern void EGSDisplayTransformWorldToScreen(SfWorldVec *world, SfWorldVec *screen);
    extern int32_t ParticleUpdateMovement(uint8_t *group, uint8_t *p);
    extern void ParticleFree(uint8_t *group, uint8_t *p, uint8_t *prev);
    SfWorldVec world;
    SfWorldVec screen;
    uint8_t *next;
    uint8_t *p;
    uint8_t *prev = 0;
    uint8_t *poly = 0;
    int32_t xy1 = 0;
    int32_t xy2;
    int32_t angle;
    int32_t c, zz, cx;
    int32_t depth;
    int32_t bias;
    uint32_t code;
    uint32_t color;
    int32_t vertical = group[0x2D] == 3;

    for (p = *(uint8_t **)group; p != 0; p = next) {
        next = *(uint8_t **)(p + 0x0C);
        screen.z = 0;
        if (*(int32_t *)(group + 0x34) != 7 || ParticleUpdateMovement(group, p)) {
            angle = *(int16_t *)(p + 0x24);
            c = *(int16_t *)(p + 0x5A) * cosTable[((angle + *(int16_t *)(p + 0x58)) >> 7) & 31];
            poly = p + 0x30;
            world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x5A) * -cosTable[((angle + *(int16_t *)(p + 0x58) + 1024) >> 7) & 31]) >> 12);
            cx = c >> 12;
            zz = *(int16_t *)(p + 0x5C);
            if (vertical) {
                world.x = cx;
                world.z = zz;
            } else {
                world.z = cx;
                world.x = zz;
            }
            world.x += *(int32_t *)(p + 0);
            world.z += *(int32_t *)(p + 8);
            EGSDisplayTransformWorldToScreen(&world, &screen);
            if (screen.z > 0) {
                *(int32_t *)(poly + 0x10) = (uint16_t)screen.x - (screen.y << 16);
                c = *(int16_t *)(p + 0x5E) * cosTable[((angle + *(int16_t *)(p + 0x2A)) >> 7) & 31];
                world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x5E) * -cosTable[((angle + *(int16_t *)(p + 0x2A) + 1024) >> 7) & 31]) >> 12);
                cx = c >> 12;
                zz = *(int16_t *)(p + 0x60);
                if (vertical) {
                    world.x = cx;
                    world.z = zz;
                } else {
                    world.z = cx;
                    world.x = zz;
                }
                world.x += *(int32_t *)(p + 0);
                world.z += *(int32_t *)(p + 8);
                EGSDisplayTransformWorldToScreen(&world, &screen);
                if (screen.z > 0) {
                    c = *(int16_t *)(p + 0x62) * cosTable[((angle + *(int16_t *)(p + 0x2C)) >> 7) & 31];
                    xy1 = (uint16_t)screen.x - (screen.y << 16);
                    world.y = *(int32_t *)(p + 4) + ((*(int16_t *)(p + 0x62) * -cosTable[((angle + *(int16_t *)(p + 0x2C) + 1024) >> 7) & 31]) >> 12);
                    cx = c >> 12;
                    zz = *(int16_t *)(p + 0x64);
                    if (vertical) {
                        world.x = cx;
                        world.z = zz;
                    } else {
                        world.z = cx;
                        world.x = zz;
                    }
                    world.x += *(int32_t *)(p + 0);
                    world.z += *(int32_t *)(p + 8);
                    EGSDisplayTransformWorldToScreen(&world, &screen);
                }
            }
        }
        if (screen.z > 0) {
            depth = (screen.z >> 2) - (screen.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16);
            xy2 = (uint16_t)screen.x - (screen.y << 16);
            if (depth < 0)
                depth = 0;
            *(int16_t *)(poly + 4) = depth;
            if (*(uint32_t *)(group + 8) & 0x10000) {
                code = 0x24000000;
                *(int32_t *)(poly + 0x18) = xy1;
                *(int32_t *)(poly + 0x20) = xy2;
            } else {
                code = 0x20000000;
                *(int32_t *)(poly + 0x14) = xy1;
                *(int32_t *)(poly + 0x18) = xy2;
            }
            if (*(int16_t *)(p + 0x26) < group[0x2A])
                ((SfRgb *)(p + 0x20))->rgb -= *(uint32_t *)(group + 4);
            color = ((SfRgb *)(p + 0x20))->rgb;
            if ((*(uint32_t *)(group + 8) & 1) && !((gSystemTick[0] + p[0x29]) & 0xF)) {
                color = 0xFFFFFF;
                if (*(uint16_t *)(gCameraArray + 6) & 0x10)
                    color = 0xFF00;
            }
            *(uint32_t *)(poly + 0xC) = code | color;
            if (*(uint32_t *)(group + 8) & 0x400)
                poly[0xF] |= 2;
            prev = p;
        } else {
            ParticleFree(group, p, prev);
        }
    }
}

/* PICKUPObjDispatch (0x800AC9E0): port of the SF3 pickup object message dispatcher. Callees are
 * SF2's MAP names; three whose recovered.h prototypes differ are bound by asm-label aliases, as
 * are the object tables. SF2 registers the pickup use string with action 0x22 (SF3: 0x28). */
typedef struct { int32_t snd; uint8_t pad4[0x26]; uint8_t kind; uint8_t pad2B[5]; int32_t next; uint8_t pad34[0x16]; int16_t sub; } SfPkXEnt;
typedef struct { uint8_t pad0[4]; uint8_t *on; uint8_t pad8[0xC]; } SfPkSnd;
typedef struct { uint8_t pad0[8]; uint8_t b8; uint8_t pad9; uint8_t bA; } SfPkSub8;
typedef struct { uint8_t pad0[0x108]; int16_t x, y, z; } SfPkBody;
typedef struct { union { int32_t w; struct { uint8_t fl; uint8_t b1; int16_t type; } s; } u; uint8_t pad4[4]; SfPkSub8 *p8; SfPkBody *pC; } SfPkObj;
typedef struct { uint16_t msg; uint16_t pad2; int32_t a4; int32_t idx; union { int32_t id; int32_t *p; } arg; } SfPkMsg;
typedef struct { int32_t vx, vy, vz; } SfPkV3;

extern SfPkXEnt *pkInfo __asm__("gameObjectsInfo");
extern SfPkObj **pkGobjs __asm__("gGobjArray");
extern SfPkSnd *pkModel __asm__("gameObjectsModelInfo");

void iPickupAutomaticActionMsgHandler(int32_t a, SfPkObj *o, int32_t k, int32_t s);
void CobjAddBulletCollisionBoxGobj(SfPkObj *o, int32_t a, int32_t b, int32_t c);
void pkCobjAdd(SfPkObj *o, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("CobjAddCollisionBoxGobj");
void CobjRemoveBulletCollisionBoxGobj(SfPkObj *o);
void pkCobjRemove(SfPkObj *o) __asm__("CobjRemoveCollisionBoxGobj");
void ObjectIDGetPosition(int32_t t, SfPkV3 *v);
uint8_t UseStringAlreadyInList(int32_t id, int32_t t);
void pkPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
void PickupObjectAddUseStrings(int32_t id, SfPkObj *o, int32_t s, int32_t b);
void UseAddUseString(int32_t id, SfPkObj *o, int32_t n);
void ObjectRefMultiSYSPOSTMSG4Ex(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
void UseRemoveUseString(int32_t id, int32_t t);
void PickupObjectTake(int32_t a, int32_t b);
void PickupItemFromCrateComplete(int32_t a, int32_t i, int32_t k);
void EGSAnimShowDetailDef(SfPkSub8 *p);
void PICKUPObjInit(SfPkObj *o, int32_t k, int32_t s);

void PICKUPObjDispatch(SfPkMsg *m)
{
    SfPkObj *obj;
    int32_t kind;
    int32_t sub;
    uint8_t fl;
    int32_t id;
    int32_t snd;
    int32_t i;
    SfPkV3 v;
    SfPkV3 pos;
    SfPkBody *b;
    SfPkSub8 *p;
    int32_t msg;

    obj = pkGobjs[m->idx];
    kind = pkInfo[obj->u.s.type].kind;
    sub = pkInfo[obj->u.s.type].sub;
    msg = m->msg;
    if (msg == 9) {
        if ((obj->u.w & 0x24) == 4)
            iPickupAutomaticActionMsgHandler(m->a4, obj, kind, sub);
    } else if (msg == 5) {
        if (*pkModel[pkInfo[m->idx].snd].on != 0 && kind != 0x47) {
            CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
            pkCobjAdd(obj, 1, 0, 1, 0);
        }
    } else if (msg == 4) {
        if (*pkModel[pkInfo[m->idx].snd].on != 0 && kind != 0x47) {
            CobjRemoveBulletCollisionBoxGobj(obj);
            pkCobjRemove(obj);
        }
    } else if (msg == 16) {
        fl = obj->u.s.fl;
        if (!(fl & 4)) {
            id = m->arg.id;
            if (!(fl & 0x20)) {
                if (kind != 0x47) {
                    ObjectIDGetPosition(obj->u.s.type, &v);
                    b = pkGobjs[id]->pC;
                    pos.vx = b->x;
                    pos.vy = b->y;
                    pos.vz = b->z;
                    snd = 0x15;
                    if (v.vy < pos.vy + 0x40)
                        snd = 0x14;
                    if (!UseStringAlreadyInList(id, obj->u.s.type)) {
                        obj->u.s.fl |= 4;
                        pkPostMessage(snd, 4, obj->u.s.type, id, 0, 0, 0, 0);
                        if (kind != 0x49) {
                            PickupObjectAddUseStrings(id, obj, sub, obj->u.s.b1);
                        } else {
                            UseAddUseString(id, obj, 0x22);
                            ObjectRefMultiSYSPOSTMSG4Ex(obj->u.s.type, obj->u.s.type, 0x10, 5, id, 0, 0, 0);
                        }
                    }
                } else {
                    obj->u.s.fl = fl | 4;
                    iPickupAutomaticActionMsgHandler(id, obj, kind, sub);
                }
            }
        }
    } else if (msg == 17) {
        fl = obj->u.s.fl;
        if (fl & 4) {
            id = m->arg.id;
            if (kind == 0x47) {
                obj->u.s.fl = fl & 0xFB;
            } else if (UseStringAlreadyInList(id, obj->u.s.type)) {
                obj->u.s.fl &= 0xFB;
                UseRemoveUseString(id, obj->u.s.type);
                pkPostMessage(0x17, 4, obj->u.s.type, id, 0, 0, 0, 0);
                if (kind == 0x49)
                    ObjectRefMultiSYSPOSTMSG4Ex(obj->u.s.type, obj->u.s.type, 0x11, 5, id, 0, 0, 0);
            }
        }
    } else if (msg == 20 || msg == 21) {
        PickupObjectTake(m->a4, 1);
        if (kind == 0x49) {
            i = obj->u.s.type;
            PickupItemFromCrateComplete(m->a4, i, kind);
            while ((i = pkInfo[i].next) != -1) {
                if (!(pkGobjs[i]->u.s.fl & 0x20))
                    PickupItemFromCrateComplete(m->a4, i, pkInfo[i].kind);
            }
        }
        fl = obj->u.s.fl;
        if (fl & 0x20)
            obj->u.s.fl = fl & 0xFB;
    } else if (msg == 39) {
        *m->arg.p = obj->u.s.fl;
    } else if (msg == 40) {
        obj->u.s.fl = *m->arg.p;
        if ((obj->u.s.fl & 0x20) && *pkModel[pkInfo[m->idx].snd].on != 0) {
            p = obj->p8;
            if (p->bA & 8) {
                if (kind != 0x47)
                    EGSAnimShowDetailDef(p);
                else
                    p->b8 |= 8;
            }
        }
    } else if (msg == 2) {
        PICKUPObjInit(obj, kind, sub);
    }
}
