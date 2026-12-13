#include "sf/recovered.h"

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
