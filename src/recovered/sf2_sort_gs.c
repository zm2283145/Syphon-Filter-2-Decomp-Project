#include "sf/recovered.h"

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
