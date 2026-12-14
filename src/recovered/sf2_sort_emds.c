#include "sf/recovered.h"
/* SortEMDs: save camera lighting, sort the visible sectors, then restore the
 * point sources. FORCED: local typed aliases and the constraints noted below. */
typedef struct SeMat { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SeMat; typedef struct SeFrame { SeMat matrix; } SeFrame; typedef struct SeSect { int16_t h0; int16_t id; } SeSect; typedef struct SeModel { uint8_t pad00[32]; SeSect *sect; SeSect *sectAlt; uint32_t flags; } SeModel; typedef struct SeCam SeCam; typedef struct SeAnim { uint8_t pad00[8]; uint8_t flags8; uint8_t pad09; uint8_t flags10; uint8_t flags11; SeFrame *frame; SeModel *model; uint8_t pad14[4]; SeCam *camera; } SeAnim; typedef struct SeMon { int32_t active; } SeMon; struct SeCam { SeFrame *frame; uint16_t projection; uint16_t flags; uint8_t pad08; uint8_t index; uint8_t pad0a[146]; SeMon *monitor; uint8_t pada0[157]; uint8_t visible[103]; SeAnim *gabe; }; typedef struct SeNode { void *data; void *prev; struct SeNode *next; } SeNode; typedef struct SeFl { uint8_t pad00[4]; uint32_t flags; uint8_t pad08[56]; uint8_t bits[4]; } SeFl; typedef struct SeOT { int32_t length; uint32_t *org; uint8_t pad08[12]; } SeOT; typedef struct SeVec { int32_t x, y, z, pad; } SeVec; typedef struct SeScratch { uint8_t pad000[1020]; int32_t cameraKey; } SeScratch; extern SeOT seOtbl[] __asm__("gOtbl"); extern int32_t gObjectFog, gTerrainFog, gFogFlag, D_8011EC7C, gFlashEffect, gPointSourceCount, gTerrSectorCount, D_8011EDB4; extern uint8_t *D_8011ECBC; extern uint8_t gGabeInCamera, D_8011EDB1; extern int16_t seSysInfo __asm__("gSysInfo"); extern SeNode *gFlashlightList; extern SeFrame gEGSIdentityMatrix; extern SeFrame *D_801205DC, *D_80120608; typedef struct SePos { uint16_t x, y, z; } SePos; extern SePos D_801205E8, D_80120614; extern int32_t iFogEnd(int32_t fog); extern SeAnim *seGetPointSector(SeCam *camera, SeVec *point) __asm__("EGSDisplayGetPointSector"); extern void EGSDisplaySetupGTE(SeFrame *frame); extern void SortDamage(int32_t sortBuffer); extern void seSetup(SeFrame *frame) __asm__("iegsDisplay_8001D98C"); extern int32_t EGSDisplayOnScreen(int32_t a, int32_t b); extern void seGetPosition(SeFrame *frame, SeFrame *relative, SeVec *pos) __asm__("EGSFrameGetPosition"); extern uint8_t EGSDisplaySectorOnScreen(SeModel *model); extern void seSortSector(SeSect *sect, uint32_t flags, uint32_t *ot, SeAnim *anim) __asm__("func_8001DA48"); extern void EGSDisplayRunAnimatedLights(uint32_t light); static inline int32_t SeBitTest(uint32_t *bits, int32_t index) { uint32_t tag = (uint32_t)bits & 3; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } { int32_t word = index >> 5; uint32_t mask = 1u << (index & 0x1f); return bits[word] & mask; } }  void SortEMDs(SeCam *camera, SeNode *anims, int32_t sortBuffer)
{
    uint32_t lights[31];
    SeVec pt;
    SeVec pos;
    uint8_t first;
    int32_t objFog, objFogEnd, terrFogEnd, nLights;
    uint32_t *org;
    int32_t camSec, gabeSec, lod;
    uint16_t px, py, pz, qx, qy, qz;
    int32_t nSrc, maxDist;
    int32_t proj;
    SeFrame *frame;
    SeAnim *anim;
    SeNode *node;
    SeModel *model;
    SeAnim *sec;
    SeSect *sect;
    int32_t id;
    uint32_t flags;
    int32_t tilt, i;
    uint8_t ident, fogSet, onScreen;

    first = 1;
    objFogEnd = 0;
    nLights = 0;
    objFog = gObjectFog;
    frame = camera->frame;
    org = seOtbl[sortBuffer].org;
    if (camera->gabe)
        gabeSec = camera->gabe->model->flags & 0x20000;
    else
        gabeSec = 0;
    px = D_801205E8.x;
    maxDist = 2400;
    /* FORCED: keep the projection load between the distance spill and py. */
    proj = camera->projection;
    __asm__("" : "=r"(proj) : "0"(proj));
    py = D_801205E8.y;
    pz = D_801205E8.z;
    qx = D_80120614.x;
    qy = D_80120614.y;
    qz = D_80120614.z;
    nSrc = gPointSourceCount;
    if (proj > 42u)
        maxDist = 1600;
    for (tilt = 0; tilt < gTerrSectorCount; tilt++)
        camera->visible[tilt] = 0;
    D_8011ECBC = camera->visible;
    terrFogEnd = iFogEnd(gTerrainFog);
    terrFogEnd = (terrFogEnd >> 2) + terrFogEnd;
    D_8011EC7C = terrFogEnd;
    if (objFog)
        objFogEnd = iFogEnd(objFog);
    ((SeScratch *)0x1F800000)->cameraKey = (uint32_t)frame->matrix.t[0] + ((uint32_t)frame->matrix.t[2] << 16);
    {
        SeFrame *f = camera->frame;

        pt.x = f->matrix.t[0];
        pt.y = f->matrix.t[1];
        pt.z = f->matrix.t[2];
        pt.y = -pt.y;
    }
    sec = seGetPointSector(camera, &pt);
    if (sec)
        camSec = sec->model->flags & 0x20000;
    else
        camSec = 666;
    if (camera->index || (camera->monitor && !camera->monitor->active) || (camera->flags & 0x10))
        gGabeInCamera = 0;
    else
        gGabeInCamera = 1;
    {
        SeFrame *f = camera->frame;

        pt.x = f->matrix.m[0][2];
        pt.y = f->matrix.m[1][2];
        pt.z = f->matrix.m[2][2];
        pt.y = -pt.y;
    }
    tilt = abs(pt.y);
    if (seSysInfo == 0) {
        if (tilt < 1101) {
            if (tilt > 900)
                lod = 700;
            else
                lod = 384;
        } else
            lod = 1024;
    } else {
        if (tilt < 1401) {
            if (tilt < 1101) {
                if (tilt > 900)
                    lod = 384;
                else
                    lod = 256;
            } else
                lod = 512;
        } else
            lod = 1024;
    }
    if (camera->index == 0) {
        D_8011EDB4++;
        if (gFlashEffect > 0)
            gFlashEffect--;
    }
    for (; anims != 0; anims = anims->next) {
        /* FORCED: the duplicate cursor input keeps the list traversal in its retail register. */
        __asm__("" : : "r"(anims), "r"(anims));
        anim = anims->data;
        model = anim->model;
        fogSet = 0;
        if (!(model->flags & 0x1000000) || (anim->flags8 & 8))
            continue;
        flags = lod;
        D_8011EDB1 = 0;
        ident = anim->frame == &gEGSIdentityMatrix;
        if (!ident || gFlashlightList || first || gFlashEffect > 0) {
            if (first) {
                EGSDisplaySetupGTE(&gEGSIdentityMatrix);
                SortDamage(sortBuffer);
                first = 0;
            }
            seSetup(anim->frame);
            if (gFlashlightList)
                flags |= 0x80000000;
            if (gFlashEffect > 0)
                flags |= 0x40000000;
        }
        if (camera->flags & 0x10)
            flags = 0x200000C8;
        if (model->flags & 0x200000) {
            fogSet = 1;
            gFogFlag = 16383;
            D_8011EC7C = 8192;
        }
        if (!ident) {
            flags = (flags & 0xFFFF0000) | ((flags & 0xFFFF) << 1);
            if (model->flags & 0x40000) {
                seOtbl[sortBuffer].org = org + 64;
                D_8011EDB1 = 64;
            }
            if (objFog) {
                fogSet = 1;
                gFogFlag = objFog;
                D_8011EC7C = objFogEnd;
            }
            if (!(anim->flags10 & 0x20) && !EGSDisplayOnScreen(8000, 200))
                continue;
            if (anim->flags10 & 0x40) {
                seOtbl[sortBuffer].org = org + 18;
                D_8011EDB1 = 18;
            }
            if (anim->flags11 & 0x40) {
                seGetPosition(D_801205DC, anim->frame, &pos);
                D_801205E8.x = pos.x;
                D_801205E8.y = -pos.y;
                D_801205E8.z = pos.z;
                seGetPosition(D_80120608, anim->frame, &pos);
                gPointSourceCount = 2;
                D_80120614.x = pos.x;
                D_80120614.y = -pos.y;
                D_80120614.z = pos.z;
            }
        } else if ((model->flags & 0x40000) || (camSec == gabeSec && camSec != 666 && camSec != (model->flags & 0x20000))) {
            seOtbl[sortBuffer].org = org + 18;
            D_8011EDB1 = 18;
        }
        seSetup(anim->frame);
        if (nLights < 31)
            lights[nLights++] = (uint32_t)model->sect;
        onScreen = EGSDisplaySectorOnScreen(model);
        if (anim->flags10 & 4)
            sect = model->sectAlt;
        else
            sect = model->sect;
        id = model->sect->id;
        if (ident && gFlashlightList) {
            SeNode *n;

            for (n = gFlashlightList; n != 0; n = n->next) {
                SeFl *fl = n->data;

                fl->flags &= ~4;
                if ((fl->flags & 2) && !SeBitTest((uint32_t *)fl->bits, id))
                    fl->flags |= 4;
            }
        }
        if (!(sect->id == 240 && anim->camera != camera) && (ident || onScreen))
            seSortSector(sect, flags, (onScreen || maxDist < tilt) ? seOtbl[sortBuffer].org : 0, anim);
        seOtbl[sortBuffer].org = org;
        if (fogSet) {
            D_8011EC7C = terrFogEnd;
            gFogFlag = gTerrainFog;
        }
        if (!ident) {
            seSetup(&gEGSIdentityMatrix);
            if (anim->flags11 & 0x40) {
                D_801205E8.x = px;
                D_801205E8.y = py;
                D_801205E8.z = pz;
                D_80120614.x = qx;
                D_80120614.y = qy;
                D_80120614.z = qz;
                gPointSourceCount = nSrc;
            }
        }
    }
    if (camera->index == 0 && (D_8011EDB4 & 1)) {
        for (i = 0; i < nLights; i++)
            EGSDisplayRunAnimatedLights(lights[i]);
    }
    /* FORCED: retain the original temporary-register allocation. */
    __asm__ volatile("" : : : "$13", "$14", "$15");
}
