#include "sf/recovered.h"

void BillboardAnimate(uint8_t *billboard)
{
    struct banim { unsigned char count; unsigned char delay; short frame; int last; short *uv; };
    extern int dTicks;
    struct banim *anim = *(struct banim **)(billboard + 24);
    uint8_t *poly;
    short *uv;
    int u;
    int v;
    if (!anim->delay)
        return;
    if (dTicks < anim->last + anim->delay)
        return;
    anim->last = dTicks;
    poly = *(uint8_t **)(*(uint8_t **)(billboard + 16) + 32);
    uv = &anim->uv[anim->frame++ * 2];
    u = uv[0] << 1;
    v = uv[1];
    *(int *)(poly + 40) = ((v + 31) << 8) + u + 31;
    *(int *)(poly + 68) = (v << 8) + u;
    *(int *)(poly + 32) = (*(short *)(poly + 34) << 16) + ((v + 31) << 8) + u;
    *(int *)(poly + 36) = (*(short *)(poly + 38) << 16) + (v << 8) + u;
    *(int *)(poly + 60) = (*(short *)(poly + 62) << 16) + (v << 8) + u + 31;
    *(int *)(poly + 64) = (*(short *)(poly + 66) << 16) + ((v + 31) << 8) + u + 31;
    if (anim->frame == anim->count)
        anim->frame = 0;
}

int FuzzyXZDistancePoint2Point(int *left, int *right)
{
    int x = left[0] - right[0];
    int z;
    int sum;
    int diff;
    int half;
    int quarter;
    if (x < 0)
        x = right[0] - left[0];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    sum = x + z;
    diff = x - z;
    half = sum >> 1;
    quarter = sum >> 2;
    if (diff < 0)
        diff = z - x;
    if (diff < half)
        sum -= quarter;
    else if (half + quarter >= diff)
        sum -= sum >> 3;
    return sum;
}

typedef struct SgMat { union { int16_t m[3][3]; int16_t flat[9]; } rot; int16_t pad; int32_t t[3]; } SgMat; typedef struct SgVec { int32_t x, y, z, pad; } SgVec; typedef struct SgSVec { int16_t x, y, z, pad; } SgSVec; typedef struct SgFrame { union { int16_t m[3][3]; int16_t flat[9]; } rot; int16_t pad; int32_t t[3]; void *parent; } SgFrame; typedef struct SgInfo { uint8_t pad0[32]; void *hmd; void *hmd2; uint32_t flags; } SgInfo; typedef struct SgColor { uint8_t pad0[4]; uint16_t r, g, b; } SgColor; typedef struct SgObj { void *p0; struct SgObj *parent; uint8_t flags8, flags9, flags10, flags11; SgFrame *frame; SgInfo *info; uint16_t id; union { uint16_t h; int8_t c; } m16; int32_t w18; SgColor *color; } SgObj; typedef struct SgList { SgObj *obj; uint8_t pad4[4]; struct SgList *next; } SgList; typedef struct SgCamera { SgFrame *frame; uint8_t pad4[2]; uint16_t flags; uint8_t pad8; uint8_t sniper; uint8_t pad10[130]; int32_t p8c; uint8_t pad90[12]; SgObj *p9c; uint8_t padA0[260]; SgObj *p1a4; } SgCamera; typedef struct SgOT { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } SgOT; typedef struct SgFL { int32_t x, y, z; union { uint32_t word; int16_t low; } angle; } SgFL; typedef struct SgGobj { uint8_t pad0[32]; uint8_t *info; uint8_t b24; } SgGobj; typedef struct SgObjInfo { uint8_t pad0[42]; uint8_t type; uint8_t pad43[33]; } SgObjInfo; extern uint32_t gTerrainFog; extern int32_t gFogFlag; extern int32_t gGameTick; extern SgObj *D_801205E0; extern uint8_t D_8011F4B0; extern uint32_t *D_8011EC64; extern int32_t D_8011F4E4; extern int16_t D_8011F4EC; extern SgFL D_801212F0[]; extern int16_t D_8011EDA4; extern SgObj *D_80122C60[]; extern int16_t D_80122C78[]; extern uint32_t *D_80122E80[]; extern void *contactList; extern int16_t gSysInfo; extern int32_t dTicks; extern SgGobj **sg_gGobjArray __asm__("gGobjArray"); extern SgOT sg_gOtbl[] __asm__("gOtbl"); extern SgObjInfo *sg_gameObjectsInfo __asm__("gameObjectsInfo"); extern int sg_VectorNormal(SgVec *in, SgVec *out) __asm__("GTEMath_VectorNormal"); extern SgObj *sg_GetPointSector(SgCamera *camera, SgVec *pos) __asm__("EGSDisplayGetPointSector"); extern void sg_AnimateHMD(SgObj *obj) __asm__("EGSDisplayAnimateHMD"); extern void EGSMath_RotationMatrixOrthonormalizeYXZ(SgMat *in, SgMat *out); extern void EGSGeometry_UnitVectorToRotationMatrix(SgVec *v, int a, SgMat *m); extern void EGSFrameSetRotationMatrix(SgFrame *frame, void *ref, SgMat *m); extern int FuzzyXZDistancePoint2Point(SgVec *a, SgFL *b); extern void EGSDisplayTMDSetupGTE(SgFrame *frame); extern int EGSDisplayTMDOnScreen(int range, int limit); extern void EGSDisplayCalculateHMDTerrainLighting(void *list, SgObj *obj, SgSVec *col); extern void BillboardAnimate(SgObj *obj); extern void EGSFrameUpdateHierarchy(SgFrame *frame); extern void DoSortHMD(void *hmd, int key, uint32_t *ot, SgObj *obj); extern void EGSDisplaySortGMD(void *model, int flags, uint32_t *ot, int key); static inline void SgDir(SgVec *v, SgFrame *f) { v->x = f->rot.m[0][2]; v->y = f->rot.m[1][2]; v->z = f->rot.m[2][2];  v->y = -v->y; } static inline void SgFlip(int16_t *d, int16_t *s) { d[0] = s[0]; d[1] = -s[1]; d[2] = s[2]; d[3] = -s[3]; d[4] = s[4]; d[5] = -s[5]; d[6] = s[6]; d[7] = -s[7]; d[8] = s[8]; } static inline void SgSetRot(SgFrame *frame, SgMat *m) { if (!frame->parent) SgFlip(frame->rot.flat, m->rot.flat); else EGSFrameSetRotationMatrix(frame, 0, m); } static inline void SgCols(SgMat *m, SgVec *a, SgVec *b, SgVec *c) { m->rot.m[0][0] = a->x; m->rot.m[1][0] = a->y; m->rot.m[2][0] = a->z; m->rot.m[0][1] = b->x; m->rot.m[1][1] = b->y; m->rot.m[2][1] = b->z; m->rot.m[0][2] = c->x; m->rot.m[1][2] = c->y; m->rot.m[2][2] = c->z; } static inline int SgMinI(int a, int b) { if (a < b) return a; return b; } static inline int SgMax(int a, int b) { if (a < b) a = b; return a; } void SortGs(SgCamera *camera, SgList *list, int otIndex)
{
    /* FORCED: Preserve PS1 matrix publication, stack reuse, lighting reloads
       and the separate saved and call-argument lifetimes of the target. */
    SgVec pos;
    SgMat tilt;
    SgMat upright;
    SgMat facing;
    SgVec v;
    SgMat cam;
    SgVec right;
    SgVec up;
    SgVec fwd;
    union { SgVec e; SgSVec col; } work;
    SgInfo *info;
    uint32_t iflags;
    uint32_t *org;
    int sniper;
    int start;
    int far;
    int range;
    int fogOn;
    SgObj *player;
    uint8_t run;
    int camFlags;
    uint8_t same;
    int sectFlag;
    int camSect;
    uint32_t fog;
    int falloff;
    SgObj *sector;
    SgObj *obj;
    SgFrame *frame;

    fog = gTerrainFog;
    start = fog & 0xFFFF;
    sniper = camera->sniper;
    org = sg_gOtbl[otIndex].org;
    if (sniper)
        start += start >> 3;
    falloff = ((int)fog >> 16) - 1;
    fogOn = gFogFlag;
    far = start + ((4096 - start) >> falloff);
    range = far - start;
    player = D_801205E0;
    run = D_8011F4B0;
    same = 0;
    camFlags = camera->flags;
    camSect = camera->p1a4 ? camera->p1a4->info->flags & 0x20000 : 0;
    if (fogOn && range <= 0)
        fogOn = 0;
    SgDir(&v, camera->frame);
    ratan2(v.z, v.x);
    {
        SgFrame *f = camera->frame;
        v.x = f->t[0];
        v.y = f->t[1];
        v.z = f->t[2];
        v.y = -v.y;
    }
    sector = sg_GetPointSector(camera, &v);
    sectFlag = sector ? sector->info->flags & 0x20000 : 666;
    if (sectFlag == camSect && sectFlag != 666)
        same = 1;
    if (gGameTick < 9)
        return;
    D_8011EC64 = org;
    if (camera->p8c) {
        SgFrame *f = camera->frame;
        {
            SgMat *matrix = &cam;
            cam.rot.m[0][0] = f->rot.m[0][0];
            __asm__("" : : "m"(cam.rot.m[0][0]));
            cam.rot.m[0][1] = -f->rot.m[0][1];
            cam.rot.m[0][2] = f->rot.m[0][2];
            cam.rot.m[1][0] = -f->rot.m[1][0];
            cam.rot.m[1][1] = f->rot.m[1][1];
            cam.rot.m[1][2] = -f->rot.m[1][2];
            cam.rot.m[2][0] = f->rot.m[2][0];
            cam.rot.m[2][1] = -f->rot.m[2][1];
            cam.rot.m[2][2] = f->rot.m[2][2];
            cam.t[0] = f->t[0];
            cam.t[1] = -f->t[1];
            __asm__("" : "=r"(matrix) : "0"(matrix), "m"(cam));
            cam.t[2] = f->t[2];
            EGSMath_RotationMatrixOrthonormalizeYXZ(matrix, matrix);
            right.x = cam.rot.m[0][0];
            right.y = cam.rot.m[1][0];
            right.z = cam.rot.m[2][0];
            up.x = cam.rot.m[0][1];
            up.y = cam.rot.m[1][1];
            up.z = cam.rot.m[2][1];
            fwd.x = cam.rot.m[0][2];
            fwd.y = cam.rot.m[1][2];
            fwd.z = cam.rot.m[2][2];
            right.x = -right.x;
            right.y = -right.y;
            right.z = -right.z;
            right.y = 0;
            sg_VectorNormal(&right, &right);
            fwd.y = 4096;
            fwd.x = -right.z;
            fwd.z = right.x;
            sg_VectorNormal(&fwd, &work.e);
            EGSGeometry_UnitVectorToRotationMatrix(&work.e, 0, &tilt);
        }
        fwd.x = cam.rot.m[0][2];
        fwd.y = cam.rot.m[1][2];
        fwd.z = cam.rot.m[2][2];
        fwd.x = -fwd.x;
        fwd.y = -fwd.y;
        fwd.z = -fwd.z;
        SgCols(&facing, &right, &up, &fwd);
        up.x = 0;
        up.y = 4096;
        up.z = 0;
        fwd.x = -right.z;
        fwd.y = 0;
        fwd.z = right.x;
        SgCols(&upright, &right, &up, &fwd);
    }
    while (list) {
        obj = list->obj;
        info = obj->info;
        iflags = info->flags;
        frame = obj->frame;
        if ((iflags & 0x6000000) && !(obj->flags8 & 8)) {
            int add;
            SgObj *target;
            int objFar;
            int objRange;
            int8_t sortFlags;
            int onRange;
            int addG;
            int addB;
            int idx;
            int spillSlot;
            int depth;
            int16_t off;
            int level;
            int16_t r, g, b;
            int i;

            add = 0;
            target = 0;
            objFar = far;
            objRange = range;
            sortFlags = obj->flags9;
            addG = 0;
            addB = 0;
            idx = -1;
            if (iflags & 0x10000) {
                target = (SgObj *)obj->w18;
                onRange = 2000;
                if (target)
                    onRange = 4500;
                else if (info->hmd2) {
                    if (obj->m16.h & 0x40)
                        SgSetRot(frame, &upright);
                    else
                        SgSetRot(frame, &tilt);
                }
            } else {
                SgGobj *gobj = sg_gGobjArray[obj->id & 0x3FF];
                if (gobj->b24 & 8)
                    SgSetRot(frame, &facing);
                else if (gobj->b24 & 0x20)
                    SgSetRot(frame, &upright);
                onRange = 0x2000;
            }
            /* Reserve the unused compiler spill slot between idx and the OT index. */
            __asm__ volatile("" : "=g"(spillSlot) : : "$2", "$3");
            if (!(iflags & 0x100000)) {
                for (i = 0; i < D_8011F4E4; i++) {
                    register SgVec *pt __asm__("$4") = &pos;
                    register int offLight __asm__("$3") = i * sizeof(SgFL);
                    register SgFL *baseLight __asm__("$2") = D_801212F0;
                    register SgFL *e __asm__("$17") = (SgFL *)((uintptr_t)baseLight + offLight);
                    uint8_t flag = e->angle.word >> 31;
                    register int ang __asm__("$23") = e->angle.low;
                    int dist;
                    __asm__("" : "=r"(target) : "0"(target), "r"(pt), "r"(add));
                    {
                        pos.x = frame->t[0];
                        pos.y = frame->t[1];
                        pos.z = frame->t[2];
                        pos.y = -pos.y;
                        dist = FuzzyXZDistancePoint2Point(pt, e);
                    }
                    if (!obj->parent || D_8011F4EC == i || !(obj->parent->info->flags & 0x100000)) {
                        int close = flag ? (dist < 1281) : (dist < 2081);
                        if (close) {
                            int d;
                            pos.x -= e->x;
                            pos.y -= e->y;
                            pos.z -= e->z;
                            d = ratan2(pos.z, pos.x) - ang;
                            if (d < 0)
                                d += 4096;
                            if (d > 2048)
                                d = 4096 - d;
                            if (d < 600) {
                                int amt = (600 - d) >> SgMax(2, dist >> 9);
                                if (!flag) {
                                    add += amt;
                                    {
                                        int blue = addB;
                                        addG += amt;
                                        __asm__ volatile("" : : "r"(blue) : "memory");
                                        addB = blue + amt;
                                    }
                                } else {
                                    __asm__("" : : "r"(amt));
                                    add = amt >> 2;
                                    addG += amt >> 4;
                                    addB += amt >> 4;
                                }
                            }
                        }
                    }
                }
            }
            if (obj->flags9 & 0x80) {
                objFar += objFar >> 1;
                objRange = objFar - start;
            }
            EGSDisplayTMDSetupGTE(frame);
            if (obj->flags10 & 0x20)
                depth = EGSDisplayTMDOnScreen(onRange, 1024);
            else
                depth = EGSDisplayTMDOnScreen(onRange, sniper ? 140 : 400);
            if (!depth || (fogOn && objFar < depth)) {
                list = list->next;
                continue;
            }
            level = ((obj->flags9 & 0x10) ? (obj->flags9 & 0xF) << 8 : 0xC00);
            level += add * 16;
            {
                int cap = 4095;
                if (level < cap)
                    cap = level;
                level = cap;
            }
            if (camFlags & 0x10) {
                r = 0;
                g = 0x3FF;
                b = (obj->flags11 & 0x80) ? 400 : 0;
            } else if (obj->flags9 & 0x40) {
                int packed = obj->w18;
                int cr, cg, cb;
                if (!packed) {
                    EGSDisplayCalculateHMDTerrainLighting(contactList, obj, &work.col);
                    packed = (work.col.x >> 4) * 65536 + (work.col.y >> 4) * 256 + (work.col.z >> 4);
                    obj->w18 = packed;
                    if (!packed)
                        obj->w18 = 1;
                }
                cr = packed >> 16;
                cg = (packed >> 8) & 0xFF;
                cb = packed & 0xFF;
                r = cr;
                g = cg;
                b = cb;
                if (add) {
                    r = SgMinI(cr + add, 255);
                    g = SgMinI(cg + addG, 255);
                    b = SgMinI(cb + addB, 255);
                }
                r = (uint32_t)r << 4;
                g = (uint32_t)g << 4;
                b = (uint32_t)b << 4;
            } else {
                b = level;
                if (add > 30 && addB < add) {
                    r = SgMax(level >> 6, SgMinI(add, 255)) << 4;
                    b = 0;
                    g = 0;
                } else {
                    g = b;
                    r = b;
                }
            }
            __asm__ volatile("" : : "g"(spillSlot));
            if (fogOn && start < depth && objRange > 0) {
                int t = objFar - depth;
                gte_ldbkdir(r * t / objRange, g * t / objRange, b * t / objRange);
            } else
                gte_ldbkdir(r, g, b);
            obj->flags10 &= 0x7F;
            if (target) {
                SgObj *t = target;
                SgColor *c = t->color;
                if (!run || !t->p0 || !(t->flags8 & 0x40)) {
                    list = list->next;
                    continue;
                }
                if (t == player && !sg_gGobjArray[t->id & 0x3FF]->info[0x398]) {
                    list = list->next;
                    continue;
                }
                obj->flags10 = (obj->flags10 & 0xF) | (target->flags10 & 0xF0) | 0x80;
                if (target->flags9 & 0x20)
                    sortFlags |= 0x20;
                if (!(camFlags & 0x10))
                    gte_ldbkdir(c->r, c->g, c->b);
                for (i = 0; i < D_8011EDA4; i++) {
                    if (D_80122C60[i] == t) {
                        idx = i;
                        break;
                    }
                }
                off = -60;
                if (!(t->flags11 & 0x10))
                    off = EGSDisplayHMDSortOffset(gCameraArray, (const uint8_t *)t);
                if (depth < 60 && off < 0)
                    off = 0;
            } else if (obj->m16.c == 1)
                off = (int8_t)player->m16.c;
            else if (iflags & 0x4000000) {
                if (obj->flags10 & 0x40)
                    off = 10;
                else if (obj->flags11 & 1) {
                    if (gSysInfo == 2 && sg_gameObjectsInfo[obj->id & 0x3FF].type == 50)
                        off = -40;
                    else
                        off = -24;
                } else
                    off = -10;
            } else
                off = -10;
            if (same && obj->parent && sectFlag != (obj->parent->info->flags & 0x20000))
                off += 24;
            sg_gOtbl[otIndex].org = org + off;
            if (iflags & 0x10000000)
                BillboardAnimate(obj);
            else if (!(iflags & 0x10000))
                obj->m16.c = 0;
            else if (obj->flags8 & 0x20)
                EGSFrameUpdateHierarchy(frame);
            if (iflags & 0x400000) {
                sg_AnimateHMD(obj);
                DoSortHMD(info->hmd, (uint32_t)camera->flags << 16, sg_gOtbl[otIndex].org, obj);
            } else {
                void *model = (obj->flags10 & 4) ? info->hmd2 : info->hmd;
                if ((iflags & 0x10000) && !target && info->hmd2) {
                    int tick = dTicks & 0xF;
                    int c;
                    if (tick >= 8)
                        c = 4095 - (15 - tick) * 250;
                    else
                        c = 4095 - tick * 250;
                    if (!(camFlags & 0x10))
                        gte_ldbkdir(c, c, c);
                    model = info->hmd2;
                } else if ((iflags & 0x10000) && target == camera->p9c
                           && *(int32_t *)(sg_gGobjArray[target->id & 0x3FF]->info + 0x204))
                    sortFlags = 0x42;
                if (idx != -1)
                    EGSDisplaySortGMD(model, obj->flags10, D_80122E80[idx], ((uint32_t)D_80122C78[idx] << 16) | sortFlags);
                else
                    EGSDisplaySortGMD(model, obj->flags10, sg_gOtbl[otIndex].org, sortFlags);
            }
            if (off)
                sg_gOtbl[otIndex].org = org;
        }
        list = list->next;
    }
    __asm__ volatile("" : : : "$13", "$14", "$15");
}

extern uint32_t sf_registered_level_word;
void EGSDisplayRegisterLevel(uint32_t value)
{
    sf_registered_level_word = value;
}

/* The array is observed as ten 4-byte heads at a 20-byte stride. */
int32_t EGSDisplayInit(void)
{
    int32_t offset;
    EGSListInit();
    EGSHAnimationInit();
    gCameraID = 0;
    for (offset = 0xB4; offset >= 0; offset -= 0x14)
        *(uint32_t *)(gOtbl + offset) = 0;
    EGSDisplayClear();
    EGSDeviceRender();
    EGSDeviceRender();
    gHMDVertTriplets = 0;
    return 0;
}

/* The observed movie field is a halfword at offset 6. */
int32_t EGSDisplayAddMovie(uint8_t *movie)
{
    uint16_t flags = *(uint16_t *)(movie + 6);
    if (flags & 2)
        return 29;
    *(uint16_t *)(movie + 6) = flags | 2;
    return 0;
}

/* Adapted from the SF1 project's MIT-licensed upstream_named_reuse.c. */
int32_t EGSDisplayDeleteMovie(uint8_t *movie)
{
    *(uint16_t *)(movie + 6) &= ~2u;
    return 0;
}

/* These views cover only the observed list fields and saved node handles. */
int32_t EGSDisplayAddChar(uint8_t *display, uint8_t *object)
{
    *(SfAddress *)object = EGSListAdd((SfAddress *)(display + 0x94),
                                      (SfAddress)(uintptr_t)object);
    return 0;
}

/* The saved handle fields are the minimum views observed in these wrappers. */
int32_t EGSDisplayDeleteChar(uint8_t *display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)object;
        if (node) {
            EGSListRemove((SfAddress *)(display + 0x94),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)object = 0;
        }
    }
    return 0;
}

int32_t EGSDisplayAddSprite(uint8_t *display, uint8_t *object)
{
    *(SfAddress *)(object + 0x28) = EGSListAdd((SfAddress *)(display + 0x90),
                                              (SfAddress)(uintptr_t)object);
    return 0;
}

int32_t EGSDisplayDeleteSprite(uint8_t *display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)(object + 0x28);
        if (node) {
            EGSListRemove((SfAddress *)(display + 0x90),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)(object + 0x28) = 0;
        }
    }
    return 0;
}

int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object)
{
    *(SfAddress *)object = EGSListAdd((SfAddress *)(display + 0x98),
                                      (SfAddress)(uintptr_t)object);
    return 0;
}

int32_t EGSDisplayDeletePoly(SfAddress display, uint8_t *object)
{
    if (object) {
        SfAddress node = *(SfAddress *)object;
        if (node) {
            EGSListRemove((SfAddress *)(uintptr_t)(display + 0x98),
                          (SfListNode *)(uintptr_t)node);
            *(SfAddress *)object = 0;
        }
    }
    return 0;
}

/* Volatile stack argument reads retain the observed retail instruction order. */
void EGSDisplayBuildPoly3F(uint8_t *packet, uint32_t color, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x04000000;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t last __asm__("$3") = *(volatile uint32_t *)&xy2;
        *(uint32_t *)(packet + 12) = color | 0x20000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 20) = xy1;
        *(uint32_t *)(packet + 24) = last;
    }
}

/* Volatile stack argument reads retain the observed retail instruction order. */
void EGSDisplayBuildPoly3FT(uint8_t *packet, uint32_t color, uint32_t xy0,
                            uint32_t uv0, uint32_t xy1, uint32_t uv1,
                            uint32_t xy2, uint32_t uv2)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x07000000;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t middle_xy __asm__("$3") =
            *(volatile uint32_t *)&xy1;
        register uint32_t middle_uv __asm__("$8") =
            *(volatile uint32_t *)&uv1;
        register uint32_t last_xy __asm__("$9") =
            *(volatile uint32_t *)&xy2;
        register uint32_t last_uv __asm__("$10") =
            *(volatile uint32_t *)&uv2;
        *(uint32_t *)(packet + 12) = color | 0x24000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 20) = uv0;
        *(uint32_t *)(packet + 24) = middle_xy;
        *(uint32_t *)(packet + 28) = middle_uv;
        *(uint32_t *)(packet + 32) = last_xy;
        *(uint32_t *)(packet + 36) = last_uv;
    }
}

void EGSDisplayBuildPoly3G(uint8_t *packet, uint32_t color0, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t color1,
                           uint32_t color2)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x06000000;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t last_xy __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t middle_color __asm__("$8") =
            *(volatile uint32_t *)&color1;
        register uint32_t last_color __asm__("$9") =
            *(volatile uint32_t *)&color2;
        *(uint32_t *)(packet + 12) = color0 | 0x30000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 24) = xy1;
        *(uint32_t *)(packet + 32) = last_xy;
        *(uint32_t *)(packet + 20) = middle_color;
        *(uint32_t *)(packet + 28) = last_color;
    }
}

void EGSDisplayBuildPoly4F(uint8_t *packet, uint32_t color, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t xy3)
{
    *(uint32_t *)(packet + 8) = 0x05000000;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x28000000;
    *(uint32_t *)(packet + 16) = xy0;
    *(uint32_t *)(packet + 20) = xy1;
    {
        register uint32_t third __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t fourth __asm__("$5") = *(volatile uint32_t *)&xy3;
        *(volatile uint16_t *)(packet + 6) = 4;
        *(uint32_t *)(packet + 24) = third;
        *(uint32_t *)(packet + 28) = fourth;
    }
}

/* Volatile stack argument reads retain the observed retail instruction order. */
void EGSDisplayBuildPoly4FTrans(uint8_t *packet, uint32_t color, uint32_t xy0,
                                uint32_t xy1, uint32_t xy2, uint32_t xy3,
                                uint32_t blend_mode)
{
    register uint8_t *output __asm__("$8") = packet;
    *(uint32_t *)(output + 8) = 0x05000000;
    *(volatile uint16_t *)(output + 4) = 0;
    {
        register uint32_t third __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t fourth __asm__("$4") = *(volatile uint32_t *)&xy3;
        register uint32_t mode __asm__("$9") =
            *(volatile uint32_t *)&blend_mode;
        *(uint32_t *)(output + 12) = color | 0x28000000;
        *(uint32_t *)(output + 16) = xy0;
        *(uint32_t *)(output + 20) = xy1;
        *(uint32_t *)(output + 24) = third;
        *(uint32_t *)(output + 28) = fourth;
        if (mode < 4) {
            *(uint16_t *)(output + 6) = mode;
            output[15] |= 2;
        } else {
            *(uint16_t *)(output + 6) = 4;
        }
    }
}

/* Claude MAIN matcher round 19: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* EGSDisplayBuildPoly4FT: builds a textured POLY_FT4 packet (length 9 in the tag word, code 0x2C with the semi-transparency bit unless abr is 4) from four packed xy words, a colour and an image record: tpage through GetTPage, u/v from the image position within its page scaled by the colour mode, CLUT word and the far texture corner. Fresh C; the v-wrap as a copied y with if/else and the CLUT store before v1/tpage follow the SF1 claude/sf1-match-main round-4 form */
void EGSDisplayBuildPoly4FT(struct EGSPolyFT4 {
    int32_t next; int16_t pad; int16_t len; int32_t tag; uint32_t color;
    int32_t xy0; uint8_t u0, v0; uint16_t clut;
    int32_t xy1; uint8_t u1, v1; uint16_t tpage;
    int32_t xy2; uint8_t u2, v2; uint16_t pad2;
    int32_t xy3; uint8_t u3, v3; uint16_t pad3;
} *p, int32_t xy0, int32_t xy1, int32_t xy2, int32_t xy3, int32_t color, struct EGSImage { int32_t pad[3]; int32_t mode; int16_t x, y; uint16_t w, h; int32_t pad18; uint16_t cx, cy; } *img, int32_t abr)
{
    int32_t shift;
    int32_t mode;
    int32_t tpage;
    int32_t u, v, y, w, h, u1, v1;
    p->tag = 0x09000000;
    p->pad = 0;
    p->len = 4;
    p->color = color | 0x2C000000;
    shift = 0;
    if (abr != 4)
        ((uint8_t *)&p->color)[3] |= 2;
    p->xy0 = xy0;
    p->xy1 = xy1;
    p->xy2 = xy2;
    p->xy3 = xy3;
    mode = img->mode & 3;
    if (mode == 0)
        shift = 2;
    else if (mode == 1)
        shift = 1;
    tpage = (uint16_t)GetTPage(mode, abr, img->x, img->y);
    if (tpage < 16)
        u = (img->x - (tpage << 6)) << shift;
    else
        u = (img->x - ((tpage - 16) << 6)) << shift;
    y = img->y;
    if (y < 256)
        v = y;
    else
        v = y - 256;
    w = (img->w << shift) - 1;
    h = img->h - 1;
    p->u0 = u;
    p->v0 = v;
    p->clut = (img->cy << 6) | ((img->cx >> 4) & 0x3F);
    p->v1 = v;
    p->tpage = tpage;
    p->u2 = u;
    u1 = u + w;
    v1 = v + h;
    p->u1 = u1;
    p->v2 = v1;
    p->u3 = u1;
    p->v3 = v1;
}

void EGSDisplayBuildPoly4G(uint8_t *packet, uint32_t color0, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t xy3,
                           uint32_t color1, uint32_t color2, uint32_t color3)
{
    *(uint32_t *)(packet + 8) = 0x08000000;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color0 | 0x38000000;
    *(uint32_t *)(packet + 16) = xy0;
    *(uint32_t *)(packet + 24) = xy1;
    {
        register uint32_t third_xy __asm__("$3") = *(volatile uint32_t *)&xy2;
        register uint32_t fourth_xy __asm__("$5") = *(volatile uint32_t *)&xy3;
        register uint32_t second_color __asm__("$6") =
            *(volatile uint32_t *)&color1;
        register uint32_t third_color __asm__("$7") =
            *(volatile uint32_t *)&color2;
        register uint32_t fourth_color __asm__("$8") =
            *(volatile uint32_t *)&color3;
        *(volatile uint16_t *)(packet + 6) = 4;
        *(uint32_t *)(packet + 32) = third_xy;
        *(uint32_t *)(packet + 40) = fourth_xy;
        *(uint32_t *)(packet + 20) = second_color;
        *(uint32_t *)(packet + 28) = third_color;
        *(uint32_t *)(packet + 36) = fourth_color;
    }
}

void EGSDisplayBuildLineG(uint8_t *packet, uint32_t color0, uint32_t xy0,
                          uint32_t color1, uint32_t xy1)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x04000000;
    *(volatile uint16_t *)(packet + 4) = 0;
    {
        register uint32_t last __asm__("$3") = *(volatile uint32_t *)&xy1;
        *(uint32_t *)(packet + 12) = color0 | 0x50000000;
        *(uint32_t *)(packet + 16) = xy0;
        *(uint32_t *)(packet + 20) = last;
        *(uint32_t *)(packet + 24) = color1;
    }
}

/* Observed retail packet and linked-node offsets. */
void EGSDisplayBuildLineF(uint8_t *packet, uint32_t color, uint32_t xy0, uint32_t xy1)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x03000000;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x40000000;
    *(uint32_t *)(packet + 16) = xy0;
    *(uint32_t *)(packet + 20) = xy1;
}

void EGSDisplayBuildTile1(uint8_t *packet, uint32_t color, uint32_t xy)
{
    *(uint16_t *)(packet + 6) = 4;
    *(uint32_t *)(packet + 8) = 0x02000000;
    *(uint16_t *)(packet + 4) = 0;
    *(uint32_t *)(packet + 12) = color | 0x68000000;
    *(uint32_t *)(packet + 16) = xy;
}

int EGSDisplayAddAnim(char *camera, SfAddress *anim)
{
    unsigned int flags;
    if (*(int *)(camera + 0x14))
        return 0;
    if (anim == 0)
        return 1;
    if (anim[0])
        return 0;
    flags = *(unsigned int *)(anim[4] + 0x28);
    if (flags & 0x800000)
        return 0;
    if ((flags & 0x2400000) == 0x400000)
        ((uint8_t *)anim)[8] |= 0x10;
    anim[0] = EGSListAdd((SfAddress *)(camera + 0x8c), (uint32_t)anim);
    return 0;
}

/* EGSDisplayDeleteAnim: Removes an animation from the display: stops any of its hit animations, then unlinks it from the display animation list. */
int EGSDisplayDeleteAnim(uint8_t *display, uint8_t *anim)
{
    #define NULL ((void *)0)


    unsigned int flags;
    uint8_t *ha;
    if (*(int *)(display + 0x14) == 0) {
        if (anim == NULL)
            return 1;
        flags = *(unsigned int *)(*(uint8_t **)(anim + 0x10) + 0x28);
        if (*(void **)anim != NULL) {
            if (flags & 0x400000) {
                goto check;
                do {
                    EGSDisplayHAStop(anim, *(short *)(ha + 4));
                check:
                    ha = (uint8_t *)(uintptr_t)EGSDisplayGetHA(anim, -1);
                } while (ha != NULL);
            }
            EGSListRemove((SfAddress *)(display + 0x8c), *(SfListNode **)anim);
            *(void **)anim = NULL;
        }
    }
    return 0;
}

void EGSDisplayClear(void)
{
    SfRectangleView rect;
    uint16_t width, height;
    EGSDeviceGraphicsGetResolution(&width, &height);
    rect.y = 0;
    rect.x = 0;
    rect.width = width;
    rect.height = height * 2;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
}

int32_t EGSDisplayFindSectorWithLight(uint8_t *anim, int32_t light)
{
    extern uint16_t *EGSDisplayGetSectorLightArray(int32_t sector);
    int32_t sector = *(int32_t *)(*(uint8_t **)(anim + 0x10) + 0x20) | 0x80000000;
    uint16_t *lights;
    int32_t i;

    if ((sector >> 24) != -128)
        return 25;
    lights = EGSDisplayGetSectorLightArray(sector);
    if (lights != 0) {
        for (i = 0; i < 32; i += 2) {
            if ((lights[i] & 0x7FFF) == light)
                return 0;
            if ((int16_t)lights[i] == -1)
                return 9;
        }
    }
    return 9;
}

void EGSDisplayRunTextureAnimations(void)
{
    struct rect { short x, y, w, h; };
    struct texanim { int a; unsigned char count; unsigned char width; unsigned char height; char pad; short frame; short pad2; int last; short *dest; short *frames; unsigned char *delays; };
    extern uint8_t *gTextureAnimationList;
    extern int dTicks;
    extern void MoveImage(struct rect *, int, int);
    uint8_t *node;
    struct texanim *anim;
    struct rect r;
    int frame;
    short *pos;
    for (node = gTextureAnimationList; node; node = *(uint8_t **)(node + 8)) {
        anim = *(struct texanim **)node;
        frame = anim->frame;
        r.w = anim->width >> 1;
        r.h = anim->height;
        if (!anim->delays)
            return;
        if (dTicks < anim->last + anim->delays[frame])
            return;
        anim->last = dTicks;
        pos = &anim->frames[frame * 2];
        r.x = pos[0];
        r.y = pos[1];
        MoveImage(&r, anim->dest[0], anim->dest[1]);
        if (++anim->frame == anim->count)
            anim->frame = 0;
    }
}

/* Adapted from the SF3 project's MIT-licensed matching C. */
void a_prim(uint32_t *primitive, uint32_t *head)
{
    register uint32_t low_mask __asm__("$6") = 0x00ffffffu;
    register uint32_t high_mask __asm__("$7") = 0xff000000u;
    uint32_t previous = *head;
    uint32_t tag = *primitive;
    uint32_t next = previous & high_mask;
    register uint32_t masked_head __asm__("$5");
    register uint32_t second __asm__("$2");
    next |= tag & low_mask;
    *head = next;
    masked_head = (uintptr_t)head & low_mask;
    second = *primitive & high_mask;
    second |= masked_head;
    *primitive = second;
    __asm__ volatile ("" ::: "memory");
}

int iEGSDisplaySort(uint8_t *cam, uint8_t alternate)
{
    typedef struct Node {
        uint8_t *item;
        int32_t pad;
        struct Node *next;
    } Node;
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        char bytes[8];
    } Message;
    typedef struct {
        uint32_t length;
        uint32_t *org;
        uint32_t offset, point, tag;
    } OT;
    extern OT tables[] __asm__("gOtbl");
    extern uint8_t *gOutPacket[], *GsOUT_PACKET_P[], *packetLimit;
    extern int16_t bufferIndex, tableIndex;
    extern int32_t gPacketAreaSize, packetOverflow, counter1, counter2, page;
    extern uint8_t reserveMore;
    extern Vec upVector, lightVector[];
    extern uint8_t lightDefault[];
    extern Message lastMessage, badPacket;
    extern void OuterProduct12(Vec *, Vec *, Vec *);
    extern void GsSetFlatLight(int, void *);
    extern void sortSprite(uint8_t *, OT *, uint16_t);
    extern void sortFast(uint8_t *, OT *, uint16_t);
    extern void sortAlternate(uint8_t *, Node *, int);
    extern void InitPointSources(uint8_t *);
    extern void initLighting(uint8_t *);
    extern void sortScene(uint8_t *, Node *, int);
    extern void sortScratch(uint8_t *, Node *, int);
    extern void setPage(uint8_t *, int, int, int);
#define GET(t, p, n) (*(t *)((p) + (n)))
#define TABLE tables[tableIndex]
    int depth;
    int idx = bufferIndex;
    Node *sprites = GET(Node *, cam, 144);
    Node *chars = GET(Node *, cam, 148);
    register int shift __asm__("$6") = cam[10];
    Node *scene;
    uint8_t *limit;
    int area;
    uint8_t *end;
    uint8_t *packet;
    Node *polys;
    uint8_t *frame;
    register int one __asm__("$4");
    int more;
    __asm__ volatile("" : : "r"(shift));
    limit = gOutPacket[idx];
    scene = GET(Node *, cam, 140);
    area = gPacketAreaSize;
    limit += area;
    one = 1;
    counter1 = 0;
    counter2 = 0;
    __asm__("" : "=r"(limit) : "0"(limit), "r"(one) : "memory");
    more = reserveMore;
    depth = one << shift;
    if (more)
        limit -= 4096;
    else
        limit -= 1024;
    frame = GET(uint8_t *, cam, 156);
    end = packetLimit = limit;
    if (frame) {
        Vec axis, up = upVector;
        uint8_t *matrix = GET(uint8_t *, GET(uint8_t *, cam, 156), 12);
        axis.x = GET(int16_t, matrix, 4);
        axis.y = GET(int16_t, matrix, 10);
        axis.z = GET(int16_t, matrix, 16);
        axis.y = 0;
        OuterProduct12(&axis, &up, lightVector);
        GsSetFlatLight(0, lightDefault);
        GsSetFlatLight(1, lightVector);
        GsSetFlatLight(2, lightDefault);
    }
    for (; sprites; sprites = sprites->next) {
        uint8_t *sprite = sprites->item;
        uint8_t *packet = GsOUT_PACKET_P[0];
        if (packet + 64 > end) {
            packetOverflow = 1;
            break;
        }
        if (GET(uint32_t, sprite, 36) >= depth)
            GET(uint32_t, sprite, 36) = depth - 1;
        if (GET(uint16_t, sprite, 12) < 32) {
            if (cam[9] == 1)
                sortSprite(sprite, &TABLE, GET(uint16_t, sprite, 36));
            else {
                int slot;
                packet[3] = 1;
                slot = tableIndex;
                GET(uint32_t, packet, 4) = 0xe1000200;
                a_prim(tables[slot].org + GET(uint32_t, sprite, 36), (uint32_t *)packet);
                {
                    uint16_t layer;
                    int index;
                    layer = GET(uint16_t, sprite, 36);
                    index = tableIndex;
                    GsOUT_PACKET_P[0] = packet + 8;
                    sortFast(sprite, &tables[index], layer);
                }
            }
        }
    }
    if (!(GET(uint16_t, cam, 6) & 2) && scene) {
        if (alternate)
            sortAlternate(cam, scene, tableIndex);
        else if (!cam[9] || (GET(uint16_t, cam, 6) & 512)) {
            InitPointSources(cam);
            initLighting(cam);
        }
        sortScene(cam, scene, tableIndex);
#ifdef SF_PS1_MATCHING
        __asm__ volatile(".set noat\n\tlui $1,0x1f80\n\tsw $29,1020($1)\n\t.set at\n\t"
                         "lui $29,0x1f80\n\tori $29,$29,0x3dc\n\t"
                         "move $4,%0\n\tmove $5,%1\n\tmove $6,%2\n\tjal sortScratch\n\t"
                         "lui $29,0x1f80\n\tlw $29,1020($29)"
                         :
                         : "r"(cam), "r"(scene), "r"((uint16_t)tableIndex)
                         : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13",
                           "$14", "$15", "$24", "$25", "$31", "memory");
#else
        sortScratch(cam, scene, (uint16_t)tableIndex);
#endif
    }
    __asm__ volatile("" : : "r"(scene));
    packet = GsOUT_PACKET_P[0];
    if (chars) {
        uint32_t *head = TABLE.org;
        for (; chars; chars = chars->next) {
            uint8_t *ch = chars->item;
            if (packet > end) {
                packetOverflow = 1;
                break;
            }
            EGSMiscMemcpy(packet, ch, 4);
            {
                register unsigned value __asm__("$2");
                register uint32_t *bucket __asm__("$4");
                uint8_t *submit;
                uint8_t *out;
                out = packet;
                bucket = head;
                submit = packet;
                out[3] = 4;
                out[7] = 102;
                value = ch[14];
                GET(int16_t, out, 16) = value;
                GET(int16_t, out, 18) = ch[15];
                value = 30960;
                GET(int16_t, out, 14) = value;
                a_prim(bucket, (uint32_t *)submit);
                packet += 20;
            }
        }
        packet[3] = 1;
        GET(uint32_t, packet, 4) = (page & 0x9ff) | 0xe1000200;
        a_prim(head, (uint32_t *)packet);
        packet += 8;
    }
    for (polys = GET(Node *, cam, 152); polys; polys = polys->next) {
        uint8_t *poly = polys->item;
        int words = ({
            register int w __asm__("$3") = poly[11];
            __asm__("" : "=r"(w) : "0"(w));
            w;
        });
        int32_t color = GET(int32_t, poly, 12);
        int op = (color >> 24) & 0xfd;
        int size = words + 1;
        if (packet + 40 > end) {
            packetOverflow = 1;
            break;
        }
        if ((words == 2 && op != 104) || (words == 3 && op != 64) || (words == 6 && op != 48) ||
            (words == 4 && op != 32 && op != 80) || !op || words <= 0 || (op & 128)) {
            lastMessage = badPacket;
            continue;
        }
        EGSMiscMemcpy(packet, poly + 8, size);
        __asm__ volatile("" : : "r"(scene));
        if (GET(uint16_t, poly, 4) >= depth)
            GET(uint16_t, poly, 4) = depth - 1;
        a_prim(TABLE.org + GET(uint16_t, poly, 4), (uint32_t *)packet);
        packet += size * 4;
        if (color & 0x02000000) {
            int blend = GET(int16_t, poly, 6);
            if (blend == 4)
                continue;
            setPage(packet, 0, 1, ((blend & 3) << 5) | 256);
            a_prim(TABLE.org + GET(uint16_t, poly, 4), (uint32_t *)packet);
            packet += 8;
        }
    }
    GsOUT_PACKET_P[0] = packet;
    return 0;
#undef GET
#undef TABLE
}

/* EGSDisplayQueueInterrupt: SYPHON.MAP name (port of SF3's match). Queues (or re-arms) a display-frame callback in the
 * 12-entry gDisplayInterruptArray pool linked on gDisplayInterruptList; second == 0x7FFFFFFF re-arms every entry of the
 * callback. sf_egs_display_queue_interrupt_reset_8011ed1c is an AUTHORED name (pool-reset flag, no MAP symbol). */
void EGSDisplayQueueInterrupt(SfAddress callback, uint32_t first, uint32_t second)
{
    typedef struct {
        SfAddress callback;
        uint32_t count;
        uint32_t arg;
    } DisplayInterrupt;
    typedef struct InterruptNode {
        DisplayInterrupt *item;
        int32_t pad;
        struct InterruptNode *next;
    } InterruptNode;
    extern InterruptNode *gDisplayInterruptList;
    extern uint8_t sf_egs_display_queue_interrupt_reset_8011ed1c;
    extern DisplayInterrupt gDisplayInterruptArray[];
    uint8_t any = second == 0x7FFFFFFF;
    InterruptNode *node = gDisplayInterruptList;
    DisplayInterrupt *slot;
    int i;

    if (sf_egs_display_queue_interrupt_reset_8011ed1c) {
        for (i = 11 * sizeof(DisplayInterrupt); i >= 0; i -= sizeof(DisplayInterrupt))
            *(SfAddress *)((uint8_t *)gDisplayInterruptArray + i) = 0;
        sf_egs_display_queue_interrupt_reset_8011ed1c = 0;
    }
    for (; node != 0; node = node->next) {
        DisplayInterrupt *item = node->item;
        if (item->callback == callback && (any || item->arg == second)) {
            item->count = first;
            if (!any)
                return;
        }
    }
    if (first == 0)
        return;
    for (i = 0; i < 12; i++) {
        slot = &gDisplayInterruptArray[i];
        if (slot->callback == 0)
            break;
    }
    if (i < 12) {
        slot->callback = callback;
        slot->count = first;
        slot->arg = second;
        EGSListAdd((SfAddress *)&gDisplayInterruptList, (uint32_t)slot);
    }
}

/* EGSDisplayCheckInterruptQueue: SYPHON.MAP name (port of SF3's match). Counts down the queued display callbacks (every
 * frame when 'force' or always for arg 0xE0C00000), removing expired entries and calling the due ones unless the level
 * changed meanwhile. sf_level_serial_8012099c is an AUTHORED name (no MAP symbol). */
void EGSDisplayCheckInterruptQueue(uint8_t force)
{
    typedef struct {
        void (*callback)(int32_t);
        int32_t count;
        int32_t arg;
    } DisplayInterrupt;
    typedef struct InterruptNode {
        DisplayInterrupt *item;
        int32_t pad;
        struct InterruptNode *next;
    } InterruptNode;
    extern InterruptNode *gDisplayInterruptList;
    extern int32_t gGameTick;
    extern int32_t gSystemState_l[] __asm__("gSystemState");
    extern int32_t sf_level_serial_8012099c[];
    InterruptNode *node = gDisplayInterruptList;
    InterruptNode *next;
    DisplayInterrupt *item;
    void (*callback)(int32_t);
    int32_t serial = sf_level_serial_8012099c[0];
    int32_t count;

    if (gSystemState_l[0] == 9)
        return;
    while (node != 0) {
        item = node->item;
        next = node->next;
        count = 666;
        if (item->arg == (int32_t)0xE0C00000 || (gGameTick != 0x7FFFFFFF && force))
            count = --item->count;
        if (count < 0) {
            item->callback = 0;
            EGSListRemove((SfAddress *)&gDisplayInterruptList, (SfListNode *)node);
        } else if (count == 0) {
            callback = item->callback;
            item->callback = 0;
            EGSListRemove((SfAddress *)&gDisplayInterruptList, (SfListNode *)node);
            if (sf_level_serial_8012099c[0] == serial && callback != 0)
                callback(item->arg);
        }
        node = next;
    }
}

void EGSDisplaySetupTransformLocalToScreen(uint8_t *camera, uint8_t *matrix)
{
    struct m32 { int w[8]; };
    struct mat { short m[3][3]; int t[3]; };
    extern void GsSetProjection(int);
    extern void GsSetView2(uint8_t *);
    extern void EGSDisplaySetupGTE(struct mat *);
    struct mat *m = (struct mat *)matrix;
    *(int *)(camera + 24) = 0;
    *(struct m32 *)(camera + 28) = **(struct m32 **)camera;
    GsSetProjection(*(unsigned short *)(camera + 4));
    GsSetView2(camera + 104);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
    m->t[1] = -m->t[1];
    EGSDisplaySetupGTE(m);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
    m->t[1] = -m->t[1];
}

void EGSDisplaySetupTransformWorldToScreen(char *camera)
{
    struct matrix32 { int w[8]; };
    extern void GsSetProjection(int);
    extern void GsSetView2(char *);
    extern char gEGSIdentityMatrix[];
    extern void EGSDisplaySetupGTE(char *);
    *(int *)(camera + 0x18) = 0;
    *(struct matrix32 *)(camera + 0x1c) = **(struct matrix32 **)camera;
    GsSetProjection(*(unsigned short *)(camera + 4));
    GsSetView2(camera + 0x68);
    EGSDisplaySetupGTE(gEGSIdentityMatrix);
}

void EGSDisplaySortScreenOverlay(unsigned char *rgb, int abr, uint8_t *ot)
{
    struct tile { unsigned int tag_addr : 24; unsigned int len : 8; unsigned char r, g, b, code; short x, y, w, h; };
    struct drawmode { int tag; int code[2]; };
    extern uint8_t *GsOUT_PACKET_P;
    extern void SetDrawMode(struct drawmode *, int, int, int, int);
    struct tile t;
    struct drawmode dm;
    uint8_t *packet = GsOUT_PACKET_P;
    t.len = 3;
    t.code = 0x60;
    t.x = -208;
    t.y = -136;
    t.w = 416;
    t.h = 272;
    t.code |= 2;
    t.r = rgb[0];
    t.g = rgb[1];
    t.b = rgb[2];
    EGSMiscMemcpy(packet, &t, 4);
    a_prim(*(uint32_t **)(ot + 4), (uint32_t *)packet);
    packet += 16;
    SetDrawMode(&dm, 0, 1, GetTPage(2, abr, 0, 0) & 0xffff, 0);
    EGSMiscMemcpy(packet, &dm, 3);
    a_prim(*(uint32_t **)(ot + 4), (uint32_t *)packet);
    packet += 12;
    GsOUT_PACKET_P = packet;
}

void EGSDisplaySetScreenWashOutBrightness(uint8_t *display, uint8_t brightness)
{
    display[0x13c] = brightness;
}

void iEGSDisplaySortScreenWashOut(unsigned char *camera, int arg)
{
    extern void *memset(void *, int, int);
    extern void EGSDisplaySortScreenOverlay(unsigned char *, int, int);
    unsigned char level = camera[0x13c];
    unsigned char color[4];
    if (level) {
        memset(color, 0, 4);
        color[0] = level;
        color[1] = level;
        color[2] = level;
        EGSDisplaySortScreenOverlay(color, 1, arg);
        camera[0x13c] = 0;
    }
}

void iEGSDisplaySortScreenIRLight(int unused, int arg)
{
    struct color4 { unsigned char c[4]; };
    extern struct color4 sf_ir_light_color_8011ed20;
    extern void EGSDisplaySortScreenOverlay(struct color4 *, int, int);
    struct color4 color = sf_ir_light_color_8011ed20;
    EGSDisplaySortScreenOverlay(&color, 1, arg);
}

void EGSDisplaySortFogScrim(int32_t x, int32_t z, int32_t overlayMode,
                          int32_t depth, uint8_t *ot, uint8_t useCameraHeight)
{
    typedef struct {
        int16_t m[3][3];
        int16_t pad;
        int32_t x, y, z;
    } Matrix;
    typedef struct {
        Matrix *view;
        uint16_t projection;
        uint8_t flags;
        uint8_t padding07[17];
        int32_t viewMode;
        Matrix viewMatrix;
        uint8_t padding3c[44];
        uint8_t sdkView[32];
    } Camera;
    typedef struct {
        int32_t x, z, pad08[2], depth, abr;
        uint8_t color[4];
        uint8_t pad1c[36];
        int32_t yOffset, yScale;
    } Scrim;
    typedef struct {
        uint8_t bytes[4];
    } ScrimColor;
    extern const Matrix gEGSIdentityMatrix;
    extern Camera cameras[] __asm__("gCameraArray");
    extern const uint8_t scrimCameraFlags[];
    extern const uint16_t scrimProjection[];
    extern uint8_t scrimViewSlot[];
    extern int32_t scrimViewMode[];
    extern Matrix scrimViewMatrix[];
    extern uint8_t packetSlot[] __asm__("GsOUT_PACKET_P");
    extern uint8_t scrimPacketOut[];
    extern void GsSetProjection(uint16_t);
    extern int32_t GsSetView2(void *);
    extern void EGSDisplaySetupGTE(Matrix *);
    extern void iegsDisplay_800213C8(Scrim *, uint32_t *);
    extern void SetDrawTPage(void *, int32_t, int32_t, int32_t);
    extern void addPacket(uint32_t *, void *) __asm__("sf_scrim_add_packet");
    extern void EGSDisplaySortScreenOverlay(unsigned char *, int32_t, uint8_t *);
    struct {
        Matrix matrix;
        int32_t x, y, z, pad3c;
        uint32_t drawPage[2];
        ScrimColor overlay;
        uint8_t pad4c[4];
        ScrimColor color;
    } tmp;
    register uint8_t *packet __asm__("$16");
    uint32_t *head;
    register int32_t infrared __asm__("$22");
    register int32_t scrimX __asm__("$17") = x;
    register int32_t scrimZ __asm__("$19") = z;
    register int32_t mode __asm__("$21") = overlayMode;
    register int32_t layer __asm__("$18") = depth;
    register uint8_t *orderingTable __asm__("$20") = ot;
    register int32_t unscaledHeight __asm__("$16") = (int32_t)useCameraHeight;
    register int32_t green __asm__("$4");
    register int32_t blue __asm__("$5");
    register int32_t brightest __asm__("$3");
    register int32_t cameraFlags __asm__("$2");
    register int32_t rawY __asm__("$2");
    register int32_t height __asm__("$4");
    register int32_t cameraZ __asm__("$3");
    register Matrix *basis __asm__("$4");
    Matrix *view;
    register Camera *camera __asm__("$4");
    register Matrix *cameraMatrix __asm__("$7");
    register Matrix *cameraView __asm__("$2");

    __asm__ ("" : "=r"(orderingTable), "=r"(unscaledHeight) : "0"(orderingTable), "1"(unscaledHeight) : "memory");
    __asm__ ("" : "=r"(scrimX), "=r"(scrimZ), "=r"(mode)
                : "0"(scrimX), "1"(scrimZ), "2"(mode));
    __asm__ ("" : "=r"(layer) : "0"(layer));
    tmp.matrix = gEGSIdentityMatrix;
    cameraFlags = scrimCameraFlags[2];
    __asm__ ("" : "=r"(cameraFlags) : "0"(cameraFlags));
    infrared = cameraFlags & 0x10;
    __asm__ ("" : "=r"(infrared) : "0"(infrared));
    GsSetProjection(scrimProjection[0]);
    camera = cameras;
    __asm__ ("" : "=r"(camera) : "0"(camera));
    cameraView = camera->view;
    __asm__ ("" : "=r"(cameraView) : "0"(cameraView));
    scrimViewMode[0] = 0;
    __asm__ ("" : : : "memory");
    cameraMatrix = scrimViewMatrix;
    __asm__ ("" : "=r"(cameraMatrix) : "0"(cameraMatrix));
    {
        uint32_t *from = (uint32_t *)cameraView;
        uint32_t *to = (uint32_t *)cameraMatrix;
        register uint32_t a __asm__("$3") = from[0];
        register uint32_t b __asm__("$5") = from[1];
        register uint32_t c __asm__("$6") = from[2];
        __asm__ ("" : "=r"(a), "=r"(b), "=r"(c) : "0"(a), "1"(b), "2"(c));
        to[0] = a;
        to[1] = b;
        to[2] = c;
        __asm__ ("" : : : "memory");
        a = from[3];
        b = from[4];
        c = from[5];
        __asm__ ("" : "=r"(a), "=r"(b), "=r"(c) : "0"(a), "1"(b), "2"(c));
        to[3] = a;
        to[4] = b;
        to[5] = c;
        __asm__ ("" : : : "memory");
        a = from[6];
        b = from[7];
        __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b));
        to[6] = a;
        to[7] = b;
    }
    __asm__ ("" : "=r"(camera) : "0"(camera) : "memory");
    GsSetView2(camera->sdkView);
    view = *(Matrix **)scrimViewSlot;
    tmp.x = view->x;
    rawY = view->y;
    __asm__ ("" : "=r"(rawY) : "0"(rawY));
    *(volatile int32_t *)&tmp.y = rawY;
    __asm__ ("" : : : "memory");
    cameraZ = view->z;
    __asm__ ("" : "=r"(cameraZ) : "0"(cameraZ));
    height = -rawY;
    __asm__ ("" : "=r"(cameraZ), "=r"(height) : "0"(cameraZ), "1"(height));
    tmp.y = height;
    tmp.z = cameraZ;
    if (!unscaledHeight) {
        register Scrim *heightParams __asm__("$3") = (Scrim *)sf_fog_scrim_info_word;
        __asm__ ("" : "=r"(heightParams) : "0"(heightParams));
        rawY = (height * heightParams->yScale) / 4096;
        __asm__ ("" : "=r"(rawY) : "0"(rawY));
        *(volatile int32_t *)&tmp.y = rawY;
        __asm__ ("" : : : "memory");
        tmp.y = rawY + heightParams->yOffset;
    }
    {
        register int32_t y __asm__("$4") = *(volatile int32_t *)&tmp.y;
        register int32_t xPos __asm__("$3") = *(volatile int32_t *)&tmp.x;
        register int32_t zPos __asm__("$5") = *(volatile int32_t *)&tmp.z;
        register Scrim *current __asm__("$2") = (Scrim *)sf_fog_scrim_info_word;
        __asm__ ("" : "=r"(y), "=r"(xPos), "=r"(zPos), "=r"(current)
                    : "0"(y), "1"(xPos), "2"(zPos), "3"(current));
        tmp.matrix.y = y;
        basis = &tmp.matrix;
        __asm__ ("" : "=r"(basis) : "0"(basis));
        tmp.matrix.x = xPos;
        tmp.matrix.z = zPos;
        current->x = scrimX;
        current->z = scrimZ;
        current->depth = layer;
    }
    {
        volatile uint16_t *rotation = (volatile uint16_t *)tmp.matrix.m;
        register int32_t a __asm__("$2") = rotation[1];
        register int32_t b __asm__("$3") = rotation[5];
        __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b));
        rotation[1] = -a;
        a = rotation[3];
        rotation[5] = -b;
        b = *(volatile int32_t *)&tmp.matrix.y;
        rotation[3] = -a;
        a = rotation[7];
        tmp.matrix.y = -b;
        tmp.matrix.m[2][1] = -a;
    }
    EGSDisplaySetupGTE(basis);
    layer *= sizeof(uint32_t);
    __asm__ ("" : "=r"(layer) : "0"(layer));
    {
        register uint32_t *targetHead __asm__("$5") = *(uint32_t **)(orderingTable + 4);
        __asm__ ("" : "=r"(targetHead) : "0"(targetHead));
        head = targetHead;
    }
    iegsDisplay_800213C8((Scrim *)sf_fog_scrim_info_word, (uint32_t *)((uint8_t *)head + layer));
    packet = *(uint8_t **)packetSlot;
    SetDrawTPage(tmp.drawPage, 0, 1, GetTPage(2, 1, 0, 0) & 0xffff);
    EGSMiscMemcpy(packet, tmp.drawPage, 2);
    {
        register uint8_t *currentPacket __asm__("$5") = packet;
        register uint32_t *targetHead __asm__("$4") = *(uint32_t **)(orderingTable + 4);
        __asm__ ("" : "=r"(currentPacket), "=r"(targetHead) : "0"(currentPacket), "1"(targetHead));
        packet += 8;
        addPacket((uint32_t *)((uint8_t *)targetHead + layer), currentPacket);
    }
    *(uint8_t **)scrimPacketOut = packet;
    if (mode != 4) {
        register Scrim *params __asm__("$2");
        register int32_t red __asm__("$2");
        memset(&tmp.color, 0, 4);
        *(volatile uint8_t *)&tmp.color.bytes[0] = 0;
        params = (Scrim *)sf_fog_scrim_info_word;
        __asm__ ("" : "=r"(params) : "0"(params));
        green = params->color[1];
        blue = params->color[2];
        red = params->color[0];
        __asm__ ("" : "=r"(green), "=r"(blue), "=r"(red)
                    : "0"(green), "1"(blue), "2"(red));
        if (green < blue)
            green = blue;
        brightest = red;
        if (brightest < green)
            brightest = green;
        tmp.color.bytes[1] = brightest;
        *(volatile uint8_t *)&tmp.color.bytes[2] = 0;
        tmp.overlay = tmp.color;
        {
            uint8_t *rgb = (uint8_t *)&tmp.overlay;
            if (!infrared)
                rgb = ((Scrim *)*(volatile uint32_t *)&sf_fog_scrim_info_word)->color;
            params = (Scrim *)*(volatile uint32_t *)&sf_fog_scrim_info_word;
            __asm__ ("" : "=r"(params) : "0"(params));
            EGSDisplaySortScreenOverlay(rgb, params->abr, orderingTable);
        }
    }
}

/* Bulk sweep round 32: MAIN routines ported from the SF3 decomp with SF2 symbols and structure offsets.
 * Each is compiled with gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest
 * records any assembler flags. */

/* sf_func_80013E9C: Walks the display object table under the world-to-screen transform, skips entries by pass mode
 * and distance, sets up each animated face and draws it; single-player entries failing the view test are culled. */
uint16_t sf_func_80013E9C(uint8_t mode, int32_t arg) {
    extern uint8_t *GsOUT_PACKET_P;
    typedef struct { uint32_t flags; uint8_t p4[3]; uint8_t b7; } DotModel;
    typedef struct { DotModel *m; uint8_t type; uint8_t p5; int16_t dist; uint8_t p8[8]; int32_t arg; uint32_t *p14; int32_t p18; uint32_t flags; } DotObj;
    typedef struct { int32_t a, b, c, d; } DotPair;
    typedef struct { int32_t a, b; int32_t *p; int32_t c, d, e; int32_t rest[4]; } DotOut;
    extern uint32_t D_8011F4D8;
    extern uint32_t D_8011ECC8;
    extern DotObj D_80121340[];
    void PushMatrix(void);
    void PopMatrix(void);
    void EGSDisplaySetupTransformWorldToScreen(int32_t a);
    void iLOSSetupAnimFace(DotPair *in, DotOut *out);
    uint8_t func_80018524(DotOut *out, int32_t a, int32_t b);
    void iegsDisplay_800D59CC(DotObj *o, int32_t a);

    uint8_t *start = GsOUT_PACKET_P;
    DotPair in;
    DotOut out;
    DotObj *o;
    int32_t type;
    uint32_t i;
    int32_t f;

    out.p = &out.c;
    PushMatrix();
    EGSDisplaySetupTransformWorldToScreen(arg);
    for (i = 0; i < D_8011F4D8; i++) {
        o = &D_80121340[i];
        type = o->type;
        if (D_8011ECC8) break;
        if (type != 3 && (mode % 2)) continue;
        if ((mode == 0) & (type == 3)) continue;
        if (o->dist < 200 && !(o->flags & 0x80)) {
            f = 0;
            in.a = (int32_t)o->p14;
            in.b = o->p18;
            iLOSSetupAnimFace(&in, &out);
            if (!(o->m->b7 & 8)) out.e = 3;
            if (*o->p14 & 0x200000) f = 1;
            if (!gMultiPlayerFlag && !func_80018524(&out, arg, f)) {
                o->m->flags &= 0xFFFFFF;
                continue;
            }
        }
        iegsDisplay_800D59CC(o, o->arg);
    }
    PopMatrix();
    return (uint32_t)(GsOUT_PACKET_P - start) / 40;
}

/* EGSDisplayFogSort: SF3 guessed name. Retail-only (no prototype map entry), between
 * iEGSDisplaySortScreenIRLight and FogFlashlightOff. Runs the fog sort pass for both passes
 * and formats a debug string when enabled. Ported from the SF3 decomp; gate PASS. */
void EGSDisplayFogSort(void)
{
    extern uint8_t gCameraArray[];
    extern int32_t gFogDebugEnable;
    extern char gFogDebugText[8];
    extern char gFogDebugFormat[8];
    extern void iEGSDisplayFogSortPass(int pass, uint8_t *camera);
    extern int sprintf(char *, const char *, ...);

    iEGSDisplayFogSortPass(1, gCameraArray);
    if (!(*(uint16_t *)(gCameraArray + 6) & 0x10)) {
        iEGSDisplayFogSortPass(0, gCameraArray);
    }
    if (gFogDebugEnable) {
        sprintf(gFogDebugText, gFogDebugFormat);
    }
}

void FogFlashlightOff(void)
{
    extern char gFogFlashlight[];
    extern void EGSDisplayFlashlightOff(void *light);
    EGSDisplayFlashlightOff(gFogFlashlight);
}

/* EGSDisplaySort (SF2 0x8001413C, 3332 bytes; SYPHON.MAP name, prototype 0x80013F7C, 3556 B): per-frame display sort.
 * Clears the error/packet flags, runs the interrupt queue, builds the flashlight list (gFLArray at 0x801212F0), resets the
 * Gabe view once, then walks the cameras from last to first: monitor anim lists, sort buffer, flashlight view matrices,
 * OT clear / projection / view / fog / ambient, iEGSDisplaySort + screen wash-out / IR light passes; then the fog scrim
 * (with its random fog flashlight), the scratchpad-stack call to 0x800140A0, load meter, buffer swap, the IR image
 * re-link pass, the movie path and the frame-rate VSync wait. Fresh C with SF1's matched EGSDisplaySort (UnfilteredSyphon
 * egsdisp.c, used with the author's permission) as orientation.
 * ORIGINAL INLINE ASM: the scratchpad stack switch around the 0x800140A0 call (SF_SCRATCHPAD_ENTER/LEAVE), as in the
 * other scratchpad callers listed in INLINE-ASM-FUNCTIONS.txt.
 * FORCED MATCH (2 constructs, marked FORCED below and listed in forced_match): a duplicate-alias local 'lv' for the image
 * record and one empty asm barrier before the image loop. Natural form: 3328 bytes (one delay-slot word filled). */

/* EGSDisplaySort: per-frame display sort */
typedef struct EsMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } EsMat; typedef struct EsVec { int32_t x, y, z, pad; } EsVec; typedef struct EsNode { void *data; void *prev; struct EsNode *next; } EsNode; typedef struct EsFrame { EsMat matrix; } EsFrame; typedef struct EsFl { uint8_t pad00[4]; uint32_t headFlag; EsFrame *frame; uint8_t pad0c[16]; int32_t color; EsMat ws; } EsFl; typedef struct EsFLEntry { int32_t x, y, z; uint32_t angle; } EsFLEntry; typedef struct EsCoord { int32_t flg; EsMat coord; } EsCoord; typedef struct EsView { EsMat view; EsCoord *super; } EsView; typedef struct EsMon { uint8_t pad00[6]; uint16_t projection; } EsMon; typedef struct EsCam { EsFrame *frame; uint16_t projection; uint16_t flags; uint8_t pad08; uint8_t index; uint8_t pad0a[10]; int32_t id; EsCoord coord; uint8_t pad3c[44]; uint8_t view[36]; void *anims; uint8_t pad90[12]; uint8_t *refAnim; EsMon *monitor; uint8_t pada4[60]; uint8_t ambient[3]; uint8_t pade3[245]; uint8_t *packetStart; uint8_t *packetEnd; } EsCam; typedef struct EsOT { int32_t length; uint32_t *org; uint8_t pad08[12]; } EsOT; typedef struct EsImage { uint8_t pad00[4]; uint8_t *start; uint8_t *end; uint8_t pad0c[4]; uint8_t *mark; uint8_t pad14[44]; int32_t enabled; } EsImage; typedef struct EsScrim { uint8_t pad00[20]; int32_t w14; uint8_t pad18[4]; int32_t w1c, w20, w24, w28, w2c, w30, w34, w38; } EsScrim; extern EsCam esCams[] __asm__("gCameraArray"); extern EsOT esOtbl[] __asm__("gOtbl"); extern EsImage gImages[]; extern int32_t gImagePtr; extern uint32_t *D_8010C390[]; extern uint8_t *esOutPacket[] __asm__("D_8011F4A0"); extern int16_t D_8011EC8A, D_8011EC8C, D_8011EC8E; extern int32_t gGameTick; extern int32_t D_8011F4D8; extern uint8_t D_8011F4CC; extern int32_t D_8011ECC8; extern uint8_t D_8011F4B0; extern int32_t D_8011ECF0; extern int32_t D_8011EDF0, D_8011EDF4; extern uint16_t esSysInfo __asm__("gSysInfo"); extern int32_t esState __asm__("gSystemState"); extern EsNode *gFlashlightList; extern int32_t D_8011F4E4; extern int16_t D_8011F4EC; extern EsFLEntry D_801212F0[]; extern void *gTextureAnimationList; extern int32_t D_8011ED2C; extern EsMat D_8013CC30, D_8013CC50; extern EsView D_8011FB84; extern EsCoord D_80120850; extern EsMat D_801208C0; extern uint16_t esCameraID __asm__("gCameraID"); extern int16_t gCurrentCamera; extern void *D_8012098C; extern int32_t gFlashEffect, gTerrainFog, gFogFlag; extern uint8_t D_801209E4[]; extern uint8_t *GsOUT_PACKET_P; extern int32_t gPacketAreaSize; extern uint8_t sf_fog_scrim_registered_byte; extern EsScrim *esScrimInfo __asm__("sf_fog_scrim_info_word"); extern uint8_t D_8011EC88; extern uint32_t gFogFlashlight[]; extern int16_t D_8011ECC4; extern int16_t gMaxPackets; extern int16_t D_8011ECB0; extern int32_t D_8011ED30; extern int32_t dTicks; extern void EGSDisplayCheckInterruptQueue(uint8_t run); extern void esSetWorkBase(uint8_t *p) __asm__("func_800F044C"); extern int32_t ratan2(int32_t, int32_t); extern void EGSDisplayRunTextureAnimations(void); extern void esInitCoord(void *parent, EsCoord *coord) __asm__("GsInitCoordinate2"); extern void esListFlush(void **list) __asm__("EGSListFlush"); extern void *CreateMonitorAnimList(EsMon *monitor); extern void GsSetView2(void *view); extern void GsClearOt(int32_t, int32_t, EsOT *ot); extern void GsSetProjection(int32_t h); extern void GsSetLightMode(int32_t mode); extern void GsSetFogParam(void *fog); extern void EGSDisplaySetGTEAmbient(int32_t r, int32_t g, int32_t b); extern void iEGSDisplaySort(EsCam *camera, uint8_t run, int32_t tick); extern void iEGSDisplaySortScreenWashOut(EsCam *camera, EsOT *ot); extern void iEGSDisplaySortScreenIRLight(EsCam *camera, EsOT *ot); extern void func_80013B8C(int32_t a, int32_t b, int32_t c, int32_t d, EsOT *ot, int32_t flag); extern void esFlInit(uint32_t *light) __asm__("EGSDisplayFlashlightInit"); extern void esFlFrame(uint32_t *light, EsFrame *frame, int32_t z) __asm__("EGSDisplayFlashlightFrame"); extern void esFlParams(uint32_t *light, int32_t a, int32_t b, int32_t c) __asm__("EGSDisplayFlashlightParams"); extern void EGSDisplayFlashlightOn(uint32_t *light); extern void FogFlashlightOff(void); extern void esQueue(void (*fn)(void), int32_t a, int32_t b) __asm__("EGSDisplayQueueInterrupt"); extern void func_800140A0(void); extern int32_t VSync(int32_t mode); extern void esAddPrim(uint32_t *ot, uint8_t *p) __asm__("AddPrim"); static inline int32_t EsPos(int32_t v) { int32_t r; if (v > 0) r = v; else r = 0; return r; } int32_t EGSDisplaySort(uint8_t run, int32_t tick)
{
    /* FORCED: duplicate_alias_local lv (copy of img) and one empty asm barrier before the IR image loop; natural form 3328 B */

    EsVec fd;
    EsMat m;
    EsVec f1, c1, c2;
    uint8_t movie;
    EsNode *node;
    EsFl *fl;
    EsCam *camera;
    EsImage *img;
    int32_t i, j, n, angle, left;
    uint8_t *p;
    uint8_t *mark;
    uint32_t depth;
    int16_t t;

    gGameTick = tick;
    D_8011F4D8 = 0;
    D_8011F4CC = 0;
    D_8011ECC8 = 0;
    D_8011F4B0 = run;
    movie = esCams[0].flags & 2;
    D_8011ECF0 = esSysInfo == 2 || esSysInfo == 3;
    D_8011EDF0 = D_8011EDF4;
    if (!movie) {
        EGSDisplayCheckInterruptQueue(run);
        movie = esCams[0].flags & 2;
    }
    esSetWorkBase(esOutPacket[D_8011EC8C]);
    if (!movie) {
        node = gFlashlightList;
        D_8011F4E4 = 0;
        D_8011F4EC = -1;
        for (; node != 0; node = node->next) {
            EsFLEntry *e;
            EsMat *mt;

            fl = node->data;
            { EsMat *mt = &fl->frame->matrix; fd.x = mt->m[0][2]; fd.y = mt->m[1][2]; fd.z = mt->m[2][2]; }
            fd.y = -fd.y;
            if (fl->headFlag & 1) {
                fd.x = -fd.x;
                fd.y = -fd.y;
                fd.z = -fd.z;
                D_8011F4EC = D_8011F4E4;
            }
            angle = ratan2(fd.z, fd.x);
            e = D_801212F0;
            n = D_8011F4E4;
            e += n;
            mt = &fl->frame->matrix;
            e->x = mt->t[0];
            e->y = mt->t[1];
            D_8011F4E4 = n + 1;
            e->z = mt->t[2];
            e->y = -e->y;
            {
                int32_t a = angle & 0xFFFF;

                D_801212F0[n].angle = (fl->color == 0xFF) ? a | 0x80000000 : angle & 0xFFFF;
            }
        }
        if (gTextureAnimationList != 0 && run)
            EGSDisplayRunTextureAnimations();
        if (D_8011ED2C) {
            D_8011FB84.view = D_8013CC30;
            D_8011ED2C = 0;
            esInitCoord(0, &D_80120850);
            D_8011FB84.super = &D_80120850;
        }
    }
    for (i = esCameraID - 1; i >= 0; i--) {
        camera = &esCams[i];
        if (camera->id > 0) {
            if (camera->monitor && (camera->flags & 1)) {
                esListFlush(&camera->anims);
                if (esState == 0 || esState == 9)
                    camera->anims = CreateMonitorAnimList(camera->monitor);
            } else if (camera->flags & 0x200) {
                camera->anims = D_8012098C;
            }
        }
        camera->packetStart = 0;
        D_8011EC8E = D_8011EC8C + camera->index * 2;
        if (esOtbl[D_8011EC8E].length == 0)
            continue;
        gCurrentCamera = i;
        if (!movie && gFlashlightList != 0) {
            for (node = gFlashlightList; node != 0; node = node->next) {
                EsFl *fl = node->data;

                m = fl->frame->matrix;
                if (fl->headFlag & 1) {
                    f1.x = m.m[0][0];
                    f1.y = m.m[1][0];
                    f1.z = m.m[2][0];
                    c1.x = m.m[0][1];
                    c1.y = m.m[1][1];
                    c1.z = m.m[2][1];
                    c2.x = m.m[0][2];
                    c2.y = m.m[1][2];
                    c2.z = m.m[2][2];
                    f1.x = -f1.x;
                    f1.y = -f1.y;
                    f1.z = -f1.z;
                    c2.x = -c2.x;
                    c2.y = -c2.y;
                    c2.z = -c2.z;
                    m.m[0][0] = f1.x;
                    m.m[1][0] = f1.y;
                    m.m[2][0] = f1.z;
                    m.m[0][1] = c1.x;
                    m.m[1][1] = c1.y;
                    m.m[2][1] = c1.z;
                    m.m[0][2] = c2.x;
                    m.m[1][2] = c2.y;
                    m.m[2][2] = c2.z;
                }
                D_80120850.flg = 0;
                D_80120850.coord = m;
                GsSetView2(&D_8011FB84);
                fl->ws = D_8013CC50;
            }
        }
        if (!movie || (camera->flags & 4)) {
            if (camera->flags & 1)
                GsClearOt(0, 0, &esOtbl[D_8011EC8E]);
            if (camera->id >= 0) {
                GsSetProjection(camera->monitor ? camera->monitor->projection : camera->projection);
                camera->coord.flg = 0;
                camera->coord.coord = camera->frame->matrix;
                GsSetView2(camera->view);
                if (gFlashlightList != 0 || gFlashEffect > 0 || (camera->flags & 0x10))
                    D_801208C0 = D_8013CC50;
                gFogFlag = gTerrainFog;
                GsSetLightMode(1);
                GsSetFogParam(D_801209E4);
            }
            EGSDisplaySetGTEAmbient(camera->ambient[0] * 16, camera->ambient[1] * 16, camera->ambient[2] * 16);
            if (camera->flags & 1) {
                camera->packetStart = GsOUT_PACKET_P;
                iEGSDisplaySort(camera, run, tick);
                iEGSDisplaySortScreenWashOut(camera, &esOtbl[D_8011EC8E]);
                if (camera->flags & 0x10)
                    iEGSDisplaySortScreenIRLight(camera, &esOtbl[D_8011EC8E]);
                camera->packetEnd = GsOUT_PACKET_P - 4;
            }
        }
    }
    left = esOutPacket[D_8011EC8C] + gPacketAreaSize - GsOUT_PACKET_P;
    if (!movie && esState == 0 && left > 5200 && sf_fog_scrim_registered_byte) {
        uint8_t ir = esCams[0].flags & 0x10;
        int32_t a;

        if (!ir || (a = esScrimInfo->w28) == 0)
            a = esScrimInfo->w24;
        func_80013B8C(esScrimInfo->w1c, a, esScrimInfo->w14,
                      EsPos(esScrimInfo->w34), &esOtbl[D_8011EC8E], 0);
        if (esScrimInfo->w2c && D_8011EC88) {
            D_8011EC88 = 0;
            a = (ir && esScrimInfo->w30) ? esScrimInfo->w30 : esScrimInfo->w2c;
            func_80013B8C(esScrimInfo->w20, a, 4,
                          EsPos(esScrimInfo->w38), &esOtbl[D_8011EC8E], 1);
            esFlInit(gFogFlashlight);
            esFlFrame(gFogFlashlight, esCams[0].frame, 0);
            esFlParams(gFogFlashlight, rand() % 30 + 60, 31, 31);
            EGSDisplayFlashlightOn(gFogFlashlight);
            esQueue(FogFlashlightOff, rand() % 2 + 2, 0);
        }
    }
    if (gGameTick != 0x7FFFFFFF) {
        SF_SCRATCHPAD_ENTER();
        func_800140A0();
        SF_SCRATCHPAD_LEAVE();
    }
    D_8011ECC4 = (GsOUT_PACKET_P - esOutPacket[D_8011EC8C]) / 40;
    t = D_8011EC8A;
    D_8011EC8A = D_8011EC8C;
    D_8011EC8C = t;
    if (!movie) {
        if (esOtbl[0].length != 0) {
            VSync(1);
            DrawSync(0);
            if (esCams[0].flags & 0x10) {
                for (i = 1; i < 4; i++) {
                    j = (gImagePtr + i) % 5;
                    img = &gImages[j];
                    p = img->start;
                    if (img->enabled && p != 0 && p != img->end) {
                        EsImage *lv; /* FORCED: duplicate_alias_local - second name for img (retail keeps a copy in s7; without it 'movie' is not spilled) */
                        mark = img->mark;
                        if ((int32_t)p < (int32_t)img->end) { __asm__ volatile(""); /* FORCED: empty_asm_barrier - keeps reorg from filling the loop-entry delay slot (retail nop) */ lv = img; do {
                            int32_t d;

                            if (p == mark)
                                mark = lv->mark;
                            d = ((int32_t *)p)[5] - i * 8;
                            depth = 4;
                            if ((int32_t)depth < d)
                                depth = d;
                            ((uint32_t **)p)[1] = D_8010C390[i - 1];
                            if (depth < 0x1FFD)
                                esAddPrim(esOtbl[D_8011EC8A].org + (depth >> 2), p);
                            p += 24;
                        } while ((int32_t)p < (int32_t)img->end); }
                    }
                }
            }
        }
    }
    if (movie) {
        if (esCams[0].refAnim) {
            *(int32_t *)(esCams[0].refAnim + 40) = 0;
            esCams[0].refAnim[10] &= ~2;
        }
        DrawSync(0);
        VSync(0);
        EGSDeviceRender();
        return 1;
    }
    if (!D_8011F4B0 || (uint32_t)(gGameTick - 1) < 11) {
        VSync(2);
    } else {
        while (VSync(-1) < D_8011ED30 + (run ? D_8011ECB0 : 2)) {
        }
    }
    D_8011ED30 = VSync(-1);
    if (D_8011ECC4 <= gMaxPackets)
        EGSDeviceRender();
    else
        DrawSync(0);
    dTicks++;
    return 0;
}

/* EGSDisplayFlush: SYPHON.MAP name (port of SF3's match). Waits for drawing, resets and clears both display buffers and
 * clears every ordering table of the standard length (11). */
void EGSDisplayFlush(void)
{
    typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT;
    extern GsOT gOtbl_v[2] __asm__("gOtbl");
    extern int ResetGraph(int mode);
    extern void GsSwapDispBuff(void);
    extern void GsClearOt(unsigned short offset, unsigned short point, GsOT *ot);
    int i;

    DrawSync(0);
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    for (i = 0; i < 2; i++) {
        if (gOtbl_v[i].length == 11)
            GsClearOt(0, 0, &gOtbl_v[i]);
    }
    DrawSync(0);
}

int32_t EGSDisplayDraw(void)
{
    typedef struct {
        int16_t x, y, width, height;
    } DrawRect;
    typedef struct {
        int16_t x, y;
    } DrawPair;
    typedef struct {
        uint32_t shift;
        uint32_t *tags;
        uint8_t pad[12];
    } DrawOrder;
    typedef struct {
        uint8_t pad0[6];
        uint16_t flags;
        uint8_t layer, buffer;
        uint16_t pad1;
        DrawRect *volatile rect;
        uint8_t color[3];
        uint8_t pad2[141];
        int32_t clear;
        uint8_t pad3[316];
    } DrawCamera;
    typedef struct {
        uint32_t tag;
        DrawRect rect;
        uint8_t color[3];
        uint8_t pad;
    } DrawFill;
    typedef struct {
        uint32_t words[3];
    } DrawPacket;
    extern int32_t gGameTick, drawDisplayState;
    extern volatile uint16_t drawCameraCount, drawVideoBuffer;
    extern uint8_t drawDirectSwap;
    extern uint8_t drawBackgroundR, drawBackgroundG, drawBackgroundB;
    extern DrawRect drawOrigin;
    extern DrawCamera drawCameras[];
    extern DrawOrder drawOrders[];
    extern DrawPair drawCenters[];
    extern DrawPacket drawAreaPackets[], drawOffsetPackets[];
    extern void ResetGraph(int32_t);
    extern void GsSwapDispBuff(void);
    extern void EGSDeviceProtectedCall(void (*)(void), int32_t, void (*)(void), int32_t);
    extern void PlayerExitSniperMode(void);
    extern void SetDispMask(int32_t);
    extern int32_t MoviePlayNextFrame(void);
    extern void GsDrawOt(DrawOrder *);
    extern void GetDispEnv(void *);
    extern void SetDrawArea(DrawPacket *, DrawRect *);
    extern void SetDrawOffset(DrawPacket *, DrawPair *);
    extern void clearDrawRect(DrawRect *, int32_t, int32_t, int32_t) __asm__("ClearImage");
    extern void GsSortBoxFill(DrawFill *, DrawOrder *, uint16_t);
    struct {
        uint16_t width, height;
        uint32_t pad_04;
        volatile DrawRect display;
        uint8_t pad_10[16];
        DrawRect clearRect;
        volatile DrawFill fill;
        uint8_t pad_38[16];
        volatile DrawRect *volatile clearPtr;
        uint8_t pad_4c[32];
    } frame;
    register int32_t cameraIndex __asm__("$21");
    register int32_t layer __asm__("$23");
    register DrawCamera *camera __asm__("$18");
    register DrawOrder *order __asm__("$19");
    register DrawPair *center __asm__("$20");
    uint8_t cleared;

#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define ORDER_LOADS() __asm__("" : : : "memory")
#define LOAD_COUNT(value) __asm__ volatile ("lhu\t%0,%1" : "=r"(value) : "m"(drawCameraCount))
    ResetGraph(1);
    {
        register uint32_t direct __asm__("$2") = drawDirectSwap;
        register int32_t timeout __asm__("$5");
        register int32_t argument __asm__("$7");
        KEEP(direct);
        timeout = 3;
        if (!direct) {
            KEEP(direct);
            argument = 0;
            EGSDeviceProtectedCall(GsSwapDispBuff, timeout, PlayerExitSniperMode, argument);
        } else {
            GsSwapDispBuff();
            ORDER_LOADS();
        }
    }
    EGSDeviceGraphicsGetResolution(&frame.width, &frame.height);
    SetDispMask(gGameTick >= 8);
    __asm__("" : : "m"(frame));
    if (drawCameras[0].flags & 2) {
        register uintptr_t fastOffset __asm__("$16");
        register DrawOrder *fastOrders __asm__("$17");
        int32_t status = MoviePlayNextFrame();
        if (status)
            return status;
        {
            register int32_t count __asm__("$2");
            LOAD_COUNT(count);
            cameraIndex = 0;
            if (count <= 0)
                goto done;
        }
        {
            register int32_t count __asm__("$2");
            register int32_t again __asm__("$2");
            fastOrders = drawOrders;
            KEEP(fastOrders);
            fastOffset = 0;
            do {
                register int32_t viewIndex __asm__("$3");
                DrawCamera *fastCamera = (DrawCamera *)((uint8_t *)drawCameras + fastOffset);
                if (fastCamera->flags & 4) {
                    register int32_t swapBuffer __asm__("$2");
                    viewIndex = 2 * cameraIndex;
                    KEEP(viewIndex);
                    swapBuffer = drawVideoBuffer;
                    KEEP(swapBuffer);
                    {
                        register uint32_t byteOffset __asm__("$4") = (int16_t)(swapBuffer + viewIndex) * 20;
                        KEEP(byteOffset);
                        GsDrawOt((DrawOrder *)(byteOffset + (uintptr_t)fastOrders));
                    }
                }
                count = drawCameraCount;
                __asm__("addiu\t%0,%0,1" : "=r"(cameraIndex) : "0"(cameraIndex), "r"(count));
                again = cameraIndex < count;
                __asm__("" : "=r"(again), "=r"(fastOffset) : "0"(again), "1"(fastOffset));
                fastOffset += sizeof(*camera);
            } while (again);
        }
        __asm__("" : : : "$2");
        return 0;
    }

    cleared = 0;
    KEEP(cleared);
    GetDispEnv((void *)&frame.display);
    layer = 0;
    __asm__("" : "=r"(layer) : "0"(layer));
    {
        register volatile DrawRect *clearPtr __asm__("$8") = &frame.clearRect;
        KEEP(clearPtr);
        frame.clearPtr = clearPtr;
    }
    do {
        register int32_t offset __asm__("$22");
        register int32_t count __asm__("$2");
        register int32_t again __asm__("$2");
        LOAD_COUNT(count);
        cameraIndex = 0;
        if (count <= 0)
            continue;
        offset = 0;
        do {
            register int32_t buffer __asm__("$6");
            register int32_t swapBuffer __asm__("$2");
            register int32_t viewIndex __asm__("$3");
            register int32_t bufferIndex __asm__("$2");
            register int32_t centerOffset __asm__("$4");
            register DrawRect *rect __asm__("$4");
            register DrawPacket *area __asm__("$16");
            register DrawPacket *drawOffset __asm__("$17");
            register int32_t packetOffset __asm__("$17");
            register uint8_t *base __asm__("$2");

            KEEP(offset);
            base = (uint8_t *)drawCameras;
            KEEP(base);
            __asm__("addu\t%0,%1,%2" : "=r"(camera) : "r"(offset), "r"(base));
            KEEP(camera);
            viewIndex = camera->buffer;
            KEEP(viewIndex);
            swapBuffer = drawVideoBuffer;
            __asm__("" : "=r"(viewIndex), "=r"(swapBuffer) : "0"(viewIndex), "1"(swapBuffer));
            swapBuffer += viewIndex * 2;
            buffer = swapBuffer;
            __asm__("" : "=r"(buffer), "=r"(swapBuffer) : "0"(buffer), "1"(swapBuffer));
            bufferIndex = (int16_t)swapBuffer;
            KEEP(bufferIndex);
            centerOffset = bufferIndex * 4;
            KEEP(centerOffset);
            bufferIndex = (centerOffset + bufferIndex) * 4;
            KEEP(bufferIndex);
            {
                register uint8_t *orders __asm__("$3") = (uint8_t *)drawOrders;
                KEEP(orders);
                __asm__("addu\t%0,%1,%2" : "=r"(order) : "r"(bufferIndex), "r"(orders));
            }
            KEEP(order);
            base = (uint8_t *)drawCenters;
            KEEP(base);
            __asm__("addu\t%0,%1,%2" : "=r"(center) : "r"(centerOffset), "r"(base));
            KEEP(center);
            rect = camera->rect;
            if (!order->shift || camera->layer != layer || !rect->width || !rect->height)
                goto nextCamera;
            {
                register int32_t displayY __asm__("$2");
                __asm__("lh\t%0,%1" : "=r"(displayY) : "m"(frame.display.y));
                if (displayY)
                    goto topHalf;
            }
            {
                register int32_t y __asm__("$2");
                register int32_t copyY __asm__("$3");
                ORDER_LOADS();
                y = rect->y;
                KEEP(y);
                copyY = y;
                __asm__("" : "=r"(y), "=r"(copyY) : "0"(y), "1"(copyY));
                if (y < 240) {
                    y = copyY + 240;
                    rect->y = y;
                }
                goto normalized;
            }
topHalf:
            {
                register int32_t y __asm__("$2");
                register int32_t copyY __asm__("$3");
                ORDER_LOADS();
                y = rect->y;
                KEEP(y);
                copyY = y;
                __asm__("" : "=r"(y), "=r"(copyY) : "0"(y), "1"(copyY));
                if (y >= 240) {
                    y = copyY - 240;
                    rect->y = y;
                }
            }
normalized:
            if (!(camera->flags & 1))
                goto nextCamera;
            ORDER_LOADS();
            area = drawAreaPackets;
            KEEP(area);
            center->x = rect->x + (rect->width >> 1);
            {
                register uint32_t height __asm__("$2") = (uint16_t)rect->height;
                register uint32_t yCenter __asm__("$3") = (uint16_t)rect->y;
                __asm__("" : "=r"(height), "=r"(yCenter) : "0"(height), "1"(yCenter));
                yCenter += (int16_t)height >> 1;
                KEEP(yCenter);
                swapBuffer = (int16_t)buffer;
                KEEP(swapBuffer);
                packetOffset = swapBuffer * 12;
                KEEP(packetOffset);
                __asm__("addu\t%0,%1,%0" : "=r"(area) : "r"(packetOffset), "0"(area));
                KEEP(area);
                center->y = yCenter;
            }
            KEEP(area);
            SetDrawArea(area, camera->rect);
            {
                register int32_t wordSize __asm__("$8");
                register uintptr_t tagOffset __asm__("$4");
                register uint32_t *tags __asm__("$2");
                register DrawPacket *commands __asm__("$5") = area;
                __asm__("li\t%0,4" : "=r"(wordSize) : "r"(commands));
                tagOffset = order->shift;
                tags = order->tags;
                __asm__("" : "=r"(tagOffset), "=r"(tags) : "0"(tagOffset), "1"(tags));
                tagOffset = (wordSize << tagOffset) - sizeof(uint32_t);
                KEEP(tagOffset);
                AddPrim((uint32_t *)((uintptr_t)tags + tagOffset), commands->words);
            }
            drawOffset = (DrawPacket *)(packetOffset + (uint8_t *)drawOffsetPackets);
            KEEP(drawOffset);
            SetDrawOffset(drawOffset, center);
            {
                register int32_t wordSize __asm__("$8");
                register uintptr_t tagOffset __asm__("$4");
                register uint32_t *tags __asm__("$2");
                register DrawPacket *commands __asm__("$5") = drawOffset;
                __asm__("li\t%0,4" : "=r"(wordSize) : "r"(commands));
                tagOffset = order->shift;
                tags = order->tags;
                __asm__("" : "=r"(tagOffset), "=r"(tags) : "0"(tagOffset), "1"(tags));
                tagOffset = (wordSize << tagOffset) - sizeof(uint32_t);
                KEEP(tagOffset);
                AddPrim((uint32_t *)((uintptr_t)tags + tagOffset), commands->words);
            }

            if (!cleared) {
                frame.clearRect = *camera->rect;
                if (frame.clearRect.height != 240) {
                    frame.clearRect.height = 240;
                    frame.clearRect.y = frame.clearRect.y >= 240 ? 240 : 0;
                }
                if (frame.clearRect.width != 384) {
                    frame.clearRect.width = 384;
                    frame.clearRect.x = 0;
                }
                if ((camera->flags & 16) && drawDisplayState == 2)
                {
                    register uint32_t r __asm__("$5") = drawBackgroundR;
                    register uint32_t g __asm__("$6") = drawBackgroundG;
                    register uint32_t b __asm__("$7") = drawBackgroundB;
                    __asm__("" : "=r"(r), "=r"(g), "=r"(b) : "0"(r), "1"(g), "2"(b));
                    clearDrawRect((DrawRect *)frame.clearPtr, r, g, b);
                }
                else
                    clearDrawRect((DrawRect *)&frame.clearRect, camera->color[0], camera->color[1], camera->color[2]);
                cleared = 1;
                __asm__("" : "=r"(cleared) : "0"(cleared));
            } else if (camera->flags & 8) {
                frame.fill.tag = 0;
                frame.fill.rect.x = camera->rect->x - drawOrigin.x;
                rect = camera->rect;
                if (rect->y >= 240)
                    rect->y -= 240;
                frame.fill.rect.y = camera->rect->y - drawOrigin.y;
                frame.fill.rect.width = camera->rect->width;
                frame.fill.rect.height = camera->rect->height;
                frame.fill.color[0] = camera->color[0];
                frame.fill.color[1] = camera->color[1];
                frame.fill.color[2] = camera->color[2];
                GsSortBoxFill((DrawFill *)&frame.fill, order, (uint16_t)((1 << order->shift) - 2));
            } else if (camera->clear) {
                register uint32_t r __asm__("$5") = 0;
                KEEP(r);
                clearDrawRect(camera->rect, r, 0, 0);
            }
            GsDrawOt(order);
nextCamera:
            count = drawCameraCount;
            __asm__("addiu\t%0,%0,1" : "=r"(cameraIndex) : "0"(cameraIndex), "r"(count));
            again = cameraIndex < count;
            __asm__("" : "=r"(again), "=r"(offset) : "0"(again), "1"(offset));
            offset += sizeof(*camera);
        } while (again);
    } while (++layer < 5);
done:
    ORDER_LOADS();
#undef ORDER_LOADS
#undef LOAD_COUNT
#undef KEEP
    return 0;
}

uint32_t EGSDisplayProjectionAngleToDistance(int angle, int *distance)
{
    uint16_t width, height;
    int32_t tangent;
    uint32_t error;
    if (angle >= 2048)
        return 1;
    EGSDeviceGraphicsGetResolution(&width, &height);
    if ((error = EGSMath_ValueTan(angle / 2, &tangent)) != 0)
        return error;
    *distance = EGSMathFIXDiv((short)width / 2, tangent);
    return 0;
}

int EGSCameraSetProjectionAngle(char *camera, int angle)
{
    extern int EGSDisplayProjectionAngleToDistance(int, int *);
    int distance;
    int error;
    if ((error = EGSDisplayProjectionAngleToDistance(angle, &distance)) != 0)
        return error;
    *(short *)(camera + 4) = distance;
    return 0;
}

/* EGSDisplayMovieMalloc: SYPHON.MAP name (port of SF3 main-a's match). Moves the packet area (gOutPacket[0]/[1],
 * gPacketAreaSize) behind the movie buffer and saves the old settings; sf_* saved-copy globals and the message are
 * AUTHORED names (no MAP symbol). The sf3_* macro names inside are local aliases only. */
int32_t EGSDisplayMovieMalloc(uint8_t *buffer, int32_t size)
{
    extern int32_t gPacketAreaSize;
    extern uint8_t *gOutPacket[2];
    extern uint8_t *sf_egs_display_movie_malloc_saved_base_8011ed34;
    extern uint8_t *sf_egs_display_movie_malloc_saved_current_8011ed38;
    extern int32_t sf_egs_display_movie_malloc_saved_size_8011ed3c;
    extern char sf_egs_display_movie_malloc_message_8010882c[];
#define sf3_packet_area_word0 gPacketAreaSize
#define sf3_packet_area_base gOutPacket[0]
#define sf3_packet_area_current gOutPacket[1]
#define sf3_packet_area_saved_base sf_egs_display_movie_malloc_saved_base_8011ed34
#define sf3_packet_area_saved_current sf_egs_display_movie_malloc_saved_current_8011ed38
#define sf3_packet_area_saved_word0 sf_egs_display_movie_malloc_saved_size_8011ed3c
#define sf3_movie_malloc_message sf_egs_display_movie_malloc_message_8010882c
    extern int printf(const char *fmt, ...);
    uint8_t *start = (uint8_t *)(((uint32_t)(buffer + size) + 7) & ~7);
    uint8_t *end = sf3_packet_area_current + sf3_packet_area_word0 + 16376;
    uint32_t half = (uint32_t)(end - start - 8) >> 1;
    uint8_t *oldBase;
    uint8_t *oldCurrent;
    int32_t oldWord0;

    if (buffer == 0) {
        if (sf3_packet_area_saved_word0 == 0) {
            return 0;
        }
        sf3_packet_area_word0 = sf3_packet_area_saved_word0;
        sf3_packet_area_saved_word0 = 0;
        sf3_packet_area_base = sf3_packet_area_saved_base;
        sf3_packet_area_current = sf3_packet_area_saved_current;
        return 1;
    }
    if (end < start) {
        printf(sf3_movie_malloc_message);
    }
    oldBase = sf3_packet_area_base;
    oldWord0 = sf3_packet_area_word0;
    oldCurrent = sf3_packet_area_current;
    sf3_packet_area_word0 = half;
    sf3_packet_area_base = start;
    sf3_packet_area_current = (uint8_t *)((uint32_t)(start + half + 3) & ~3);
    sf3_packet_area_saved_base = oldBase;
    sf3_packet_area_saved_current = oldCurrent;
    sf3_packet_area_saved_word0 = oldWord0;
    return half;
#undef sf3_packet_area_word0
#undef sf3_packet_area_base
#undef sf3_packet_area_current
#undef sf3_packet_area_saved_base
#undef sf3_packet_area_saved_current
#undef sf3_packet_area_saved_word0
#undef sf3_movie_malloc_message
}

int32_t EGSDisplayCameraMalloc(uint8_t *camera, int32_t packet_size)
{
    typedef struct { uint32_t length; SfAddress org; uint32_t offset, point; SfAddress tag; } GsOT;
    extern GsOT gOtblList[] __asm__("gOtbl");
    extern void GsClearOt(uint16_t offset, uint16_t point, GsOT *ot);
    extern uint8_t gINTRFACEHog[];
    extern uint8_t *gOutPacket[2];
    extern int32_t gPacketAreaSize;
    extern int32_t gPacketAreaSafeSize;
    extern uint8_t *gInitHeap;
    int32_t ot = camera[9] * 2;
    int32_t bits = camera[10];
    int32_t size = 0;
    int32_t i;

    if (gOtblList[ot].length)
        return 0;
    if (packet_size < 0) {
        int32_t limit = bits;
        int32_t max = 5;
        if (limit > max)
            limit = max;
        bits = limit;
    }
    for (i = ot; i < ot + 2; i++) {
        gOtblList[i].length = bits;
        size = 4 << bits;
        gOtblList[i].org = EGSMemMalloc(size);
        GsClearOt(0, 0, &gOtblList[i]);
    }
    if (packet_size > 0) {
        int32_t bytes = packet_size << 6;
        gOutPacket[1] = gINTRFACEHog;
        gOutPacket[0] = gINTRFACEHog + bytes;
        gPacketAreaSize = bytes;
        gPacketAreaSafeSize = bytes;
        gInitHeap = gOutPacket[0] + bytes;
    }
    return size * 2;
}

/* EGSDisplayMalloc: SYPHON.MAP name. Allocates the display memory: the sort info ((gHMDVertTriplets + 4) * 36 bytes),
 * each camera's ordering tables (EGSDisplayCameraMalloc, 480-byte cameras; the HMD ordering table before the last one
 * unless flagged), then splits what is left of size (less 2 KB) into the two packet buffers. Returns the packet count
 * (bytes per buffer / 40), also stored in gMaxPackets. */
int32_t EGSDisplayMalloc(int32_t size, uint8_t flag)
{
    extern int16_t gHMDVertTriplets_s __asm__("gHMDVertTriplets");
    extern uint8_t *gInitHeap;
    extern SfAddress gSortInfo;
    extern int32_t gPacketAreaSize;
    extern int32_t gPacketAreaSafeSize;
    extern int32_t gPacketAreaMallocSize;
    extern uint8_t *gOutPacket[2];
    extern int16_t gMaxPackets;
    extern int32_t HMDInitOT(void);
    int32_t used;
    int32_t half;
    int32_t count;
    int i;

    gInitHeap = 0;
    used = (gHMDVertTriplets_s + 4) * 36;
    gSortInfo = EGSMemMalloc(used);
    for (i = 0; i < gCameraID; i++) {
        if (!flag && i == gCameraID - 1)
            used += HMDInitOT();
        used += EGSDisplayCameraMalloc(gCameraArray + i * 480, -(flag != 0));
    }
    half = (size - used - 2048) >> 1;
    gPacketAreaSize = half & ~7;
    gPacketAreaSafeSize = half & ~7;
    gPacketAreaMallocSize = 0;
    count = half / 40;
    gOutPacket[1] = (uint8_t *)EGSMemMalloc(-gPacketAreaSize);
    gOutPacket[0] = (uint8_t *)EGSMemMalloc(-gPacketAreaSize);
    gMaxPackets = count;
    return count;
}

/* EGSDisplayPacketAreaMalloc: SYPHON.MAP name (port of SF3's match). Takes half of an 8-byte-rounded block from the end of
 * each packet buffer (gPacketAreaSize / gPacketAreaSafeSize shrink, gPacketAreaMallocSize records the half), moves the
 * current buffer pointer (gOutPacket[1]) and returns the zeroed block behind it. */
void *EGSDisplayPacketAreaMalloc(int32_t size)
{
    extern int32_t gPacketAreaSize;
    extern int32_t gPacketAreaSafeSize;
    extern int32_t gPacketAreaMallocSize;
    extern uint8_t *gOutPacket[2];
    int32_t half;
    int32_t *p;
    int32_t *q;
    int32_t i;

    DrawSync(0);
    size = (size + 8) & ~7;
    half = size >> 1;
    gPacketAreaMallocSize = half;
    gPacketAreaSize -= half;
    gPacketAreaSafeSize -= half;
    gOutPacket[1] = gOutPacket[0] + gPacketAreaSize;
    p = (int32_t *)(gOutPacket[1] + gPacketAreaSize);
    q = p;
    for (i = 0; i < size >> 2; i++)
        *q++ = 0;
    return p;
}

void EGSDisplayPacketAreaFree(void)
{
    uint32_t size = sf2_packet_area_reserved;

    if (size) {
        sf2_packet_area_reserved = 0;
        sf2_packet_area_word0 += size;
        sf2_packet_area_word1 += size;
        sf2_packet_area_current =
            sf2_packet_area_base + sf2_packet_area_word0;
        DrawSync(0);
    }
}

#include <stdint.h>
int32_t EGSCameraCreateRetail(const SfFrame *relative, const uint32_t *offset, uint32_t field,
                              uint32_t owner, uint16_t options, uint8_t mode,
                              uint32_t unused, void **output)
{
    typedef struct { uint32_t words[8]; } CameraParameters;
    extern const CameraParameters cameraDefaultParameters;
    extern int32_t EGSFrameCreate(void **frame, int32_t index);
    extern void cameraInitializeTransform(int32_t mode, void *target);
    uint32_t position[4];
    register const SfFrame *relativeFrame __asm__("$22") = relative;
    register const uint32_t *incomingOffset __asm__("$5") = offset;
    register uint32_t incomingField __asm__("$6") = field;
    register uint32_t incomingOwner __asm__("$7") = owner;
    register const uint32_t *delta __asm__("$18");
    register uint32_t fieldValue __asm__("$19");
    register uint32_t ownerValue __asm__("$20");
    register uint32_t optionValue __asm__("$21");
    register uint32_t modeValue __asm__("$23");
    void **result;
    register int32_t index __asm__("$16");
    register uint8_t *camera __asm__("$17");
    register uint32_t oldId __asm__("$3");
    register uint32_t nextId __asm__("$2");
    register int32_t signedId __asm__("$5");
    register int32_t byteOffset __asm__("$2");
    register uint8_t *cameraBase __asm__("$3");
    register int32_t success __asm__("$2");
    int32_t error;
    uint8_t *transform;

    (void)unused;
    __asm__ ("" : "=r"(relativeFrame) : "0"(relativeFrame));
    result = *(void **volatile *)&output;
    __asm__ ("" : "=r"(result) : "0"(result));
    optionValue = options;
    __asm__ ("" : "=r"(optionValue) : "0"(optionValue));
    oldId = gCameraID;
    __asm__ ("" : "=r"(oldId) : "0"(oldId), "r"(optionValue));
    modeValue = mode;
    __asm__ ("" : "=r"(modeValue) : "0"(modeValue), "r"(oldId));
    __asm__ ("" : "=r"(incomingOffset), "=r"(incomingOwner), "=r"(incomingField)
                : "0"(incomingOffset), "1"(incomingOwner), "2"(incomingField), "r"(modeValue));
    delta = incomingOffset;
    __asm__ ("" : "=r"(delta) : "0"(delta));
    ownerValue = incomingOwner;
    __asm__ ("" : "=r"(ownerValue) : "0"(ownerValue));
    fieldValue = incomingField;
    __asm__ ("" : "=r"(fieldValue) : "0"(fieldValue));
    __asm__ volatile ("" : "=r"(oldId) : "0"(oldId), "r"(delta), "r"(ownerValue), "r"(fieldValue));
    nextId = oldId + 1;
    index = oldId;
    __asm__ ("" : "=r"(nextId), "=r"(index) : "0"(nextId), "1"(index));
    gCameraID = nextId;
    __asm__ ("" : "=r"(index) : "0"(index) : "memory");
    byteOffset = (uint32_t)index << 16;
    __asm__ ("" : "=r"(byteOffset) : "0"(byteOffset));
    signedId = byteOffset >> 16;
    __asm__ ("" : "=r"(signedId) : "0"(signedId));
    byteOffset = signedId * 480;
    __asm__ ("" : "=r"(byteOffset) : "0"(byteOffset));
    cameraBase = (uint8_t *)gCameraArray;
    __asm__ ("" : "=r"(cameraBase), "=r"(byteOffset) : "0"(cameraBase), "1"(byteOffset));
    camera = (uint8_t *)((uint32_t)byteOffset + (uintptr_t)cameraBase);
    __asm__ ("" : "=r"(camera) : "0"(camera));
    error = EGSFrameCreate((void **)camera, signedId);
    if (error != 0)
        return error;

    *(uint32_t *)(camera + 0x14) = (uint32_t)-1;
    *(uint16_t *)(camera + 4) = fieldValue;
    camera[8] = optionValue;
    *(uint32_t *)(camera + 0xc) = ownerValue;
    camera[9] = index;
    camera[0xa] = modeValue;
    *(uint16_t *)(camera + 6) = 0;
    *(uint32_t *)(camera + 0x8c) = 0;
    *(uint32_t *)(camera + 0x90) = 0;
    *(uint32_t *)(camera + 0x94) = 0;
    *(uint32_t *)(camera + 0x98) = 0;
    *(uint32_t *)(camera + 0x9c) = 0;
    *(uint32_t *)(camera + 0xa0) = 0;
    camera[0x12] = 0;
    camera[0x11] = 0;
    camera[0x10] = 0;
    camera[0xf0] = 0;
    camera[0xe0] = 128;
    camera[0xe1] = 128;
    camera[0xe2] = 128;
    *(CameraParameters *)(camera + 0x68) = cameraDefaultParameters;
    transform = camera + 0x18;
    cameraInitializeTransform(0, transform);
    {
        register const SfFrame *baseFrame __asm__("$5") = relativeFrame;
        register SfFrame *cameraFrame __asm__("$4") = *(SfFrame **)camera;
        __asm__ ("" : "=r"(baseFrame), "=r"(cameraFrame) : "0"(baseFrame), "1"(cameraFrame));
        *(uint8_t **)(camera + 0x88) = transform;
        EGSFrameGetPosition(cameraFrame, baseFrame, position);
    }
    {
        register uint32_t component __asm__("$2");
        register uint32_t adjustment __asm__("$3");
        register const SfFrame *baseFrame __asm__("$5");
        component = position[0];
        adjustment = delta[0];
        __asm__ ("" : "=r"(component), "=r"(adjustment) : "0"(component), "1"(adjustment) : "memory");
        position[0] = component + adjustment;
        __asm__ ("" : : : "memory");
        component = position[1];
        adjustment = delta[1];
        __asm__ ("" : "=r"(component), "=r"(adjustment) : "0"(component), "1"(adjustment) : "memory");
        position[1] = component + adjustment;
        __asm__ ("" : : : "memory");
        component = position[2];
        adjustment = delta[2];
        __asm__ ("" : "=r"(component), "=r"(adjustment)
                    : "0"(component), "1"(adjustment) : "memory");
        baseFrame = relativeFrame;
        __asm__ ("" : "=r"(baseFrame) : "0"(baseFrame));
        position[2] = component + adjustment;
        EGSFrameSetPosition(*(SfFrame **)camera, baseFrame, position);
    }
    {
        register uint32_t maskedMode __asm__("$3") = modeValue & 0xff;
        __asm__ ("" : "=r"(maskedMode) : "0"(maskedMode));
        *result = camera;
        if (maskedMode == 11)
            *(uint32_t *)(camera + 0xf4) = EGSMemMalloc(7200);
        else
            *(uint32_t *)(camera + 0xf4) = 0;
    }
    {
        register int32_t sentinel __asm__("$3");
        __asm__ volatile ("" : : : "memory");
        success = 0;
        __asm__ volatile ("" : "=r"(success) : "0"(success));
        sentinel = -1;
        __asm__ volatile ("" : "=r"(sentinel) : "0"(sentinel));
        *(uint16_t *)(camera + 0x1a0) = sentinel;
    }
    *(uint32_t *)(camera + 0x1a4) = 0;
    *(uint16_t *)(camera + 0x1bc) = 0;
    *(uint32_t *)(camera + 0x1d0) = 0;
    camera[0x13c] = 0;
    *(uint32_t *)(camera + 0x1d4) = 0;
    return success;
}

/* EGSDisplayTransformWorldPointToScreen: SYPHON.MAP name. Transforms a world point into the camera's (+0 frame) view
 * space and projects it: x' = (x/z) * focal, y' = ((y/z) * 4h / 3w) * focal (focal: camera +4, 12-bit fixed point).
 * Returns 7 when the resolution is unknown or the point is at depth 0, else 1. */
int32_t EGSDisplayTransformWorldPointToScreen(int32_t *world, void *camera_, int32_t *out)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfMat;
    typedef struct { void *frame; uint16_t focal; } SfProjCam;
    extern uint32_t GetResolution_l(int16_t *w, int16_t *h) __asm__("EGSDeviceGraphicsGetResolution");
    extern int32_t GetMatrix_l(void *frame, void *relative, SfMat *m) __asm__("EGSFrameGetMatrix");
    extern int ReverseTransform_l(int32_t *point, SfMat *m, int32_t *out) __asm__("EGSGeometry_ReverseTransformPoint");
#define camera ((SfProjCam *)camera_)
    SfMat m;
    int16_t w;
    int16_t h;
    int32_t v;

    GetResolution_l(&w, &h);
    GetMatrix_l(camera->frame, 0, &m);
    ReverseTransform_l(world, &m, out);
    if (w == 0 || out[2] == 0)
        return 7;
    out[0] = EGSMathFIXMul(*&v = EGSMathFIXDiv(out[0], out[2]), camera->focal);
    v = EGSMathFIXDiv(out[1], out[2]);
    v = v * (h << 2) / (w * 3);
    out[1] = EGSMathFIXMul(v, camera->focal);
    return 1;
#undef camera
}

/* Partial views of retail fields; these are not original structure layouts. */
void EGSCameraSetReferenceAnim(uint8_t *camera, const uint32_t *animation)
{
    uint32_t initial_frame;
    *(uint32_t *)(camera + 0x134) = 1;
    *(uint32_t *)(camera + 0x9c) = (uint32_t)(uintptr_t)animation;
    *(uint32_t *)(camera + 0x138) = (uint32_t)(uintptr_t)(camera + 0xf8);
    *(uint32_t *)(camera + 0x104) = 0;
    initial_frame = animation[6];
    *(uint32_t *)(camera + 0xf8) = (uint32_t)(uintptr_t)animation;
    *(uint32_t *)(camera + 0xfc) = initial_frame;
}

int32_t EGSDisplayFogOn(uint8_t *display)
{
    display[240] = 1;
    return 0;
}

/* Adapted from SF1 reconstructed C; all offsets are bounded retail observations. */
int32_t EGSDisplaySetFogColor(uint8_t *state, const uint8_t *color)
{
    uint8_t value;
    value = color[0];
    state[16] = value;
    state[236] = value;
    value = color[1];
    state[17] = value;
    state[237] = value;
    value = color[2];
    state[18] = value;
    state[238] = value;
    return 0;
}

extern uint32_t sf_terrain_fog_word;
void EGSDisplaySetTerrainFog(uint32_t first, uint32_t second)
{
    sf_terrain_fog_word = (second << 16) + (uint32_t)(int32_t)(int16_t)first;
}
