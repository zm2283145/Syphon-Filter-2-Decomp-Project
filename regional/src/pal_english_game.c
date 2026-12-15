/* English PAL game routines derived from the US owners named in the
 * regional manifests. Each function is compiled separately. */
#include "sf/recovered.h"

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
        VSync(0);
    } else if (gGameTick == 0x7fffffff) {
        while (VSync(-1) < D_8011ED30 + (run ? D_8011ECB0 : 2)) {
        }
    } else {
        extern void palWaitCounter(uint8_t);
        palWaitCounter(run);
    }
    D_8011ED30 = VSync(-1);
    if (D_8011ECC4 <= gMaxPackets)
        EGSDeviceRender();
    else
        DrawSync(0);
    dTicks++;
    return 0;
}

int EGSDeviceGraphicsInit(int width, int height, unsigned int mode)
{
    extern void GsInitGraph(int, int, int, int, int);
    extern void GsDefDispBuff(int, int, int, int);
    extern void GsInit3D(void);
    extern short palDisplayRect[];
    extern short gScreenWidth;
    extern short gScreenHeight;
    extern unsigned int mColorMode;
    extern void EGSDeviceGraphicsClearScreen(int);
    if (width > 0 && height > 0 && mode < 2) {
        GsInitGraph(width & 0xffff, height & 0xffff, 4, 1, mode == 1);
        GsDefDispBuff(0, 0, 0, height & 0xffff);
        palDisplayRect[1] = 24;
        palDisplayRect[3] = height - 2;
        GsInit3D();
        gScreenWidth = width;
        gScreenHeight = height;
        mColorMode = mode;
        EGSDeviceGraphicsClearScreen(0);
        return 0;
    }
    return 1;
}

typedef struct SfMlPad { uint8_t status; uint8_t pad01[3]; uint8_t buttons[4]; } SfMlPad; typedef struct SfMlAnim { uint8_t pad00[10]; uint8_t flags; uint8_t pad0b[29]; void *faceList; } SfMlAnim; typedef struct SfMlGobj { uint8_t pad00[8]; SfMlAnim *anim; } SfMlGobj; typedef struct SfMlPlayer { SfMlGobj *gobj; uint8_t pad04[1368]; } SfMlPlayer; typedef struct SfMlXY { int16_t x, y; } SfMlXY; typedef struct SfMlIface { uint8_t pad00[32]; int32_t active; } SfMlIface; extern int32_t D_8011F630; extern uint8_t sf_sys_demo_flag_8011F684; extern uint8_t sf_main_cheat_available_8011f654; extern uint8_t movieOpenFlag; extern int8_t gCurrentDisc; extern int32_t gSaveTimer; extern SfMlPlayer sfMlPlayers[2] __asm__("gPlayerInfo"); extern SfMlIface *gInterface, *D_80114708; extern int32_t D_80168888; extern char D_8011EE80[4]; extern int32_t InitGlobal_80114710[]; extern uint8_t *D_8011F69C; extern uint8_t D_8014A150[]; extern int16_t gSysInfo; extern char *D_8010C874[]; extern uint8_t D_80169BC0[]; extern SfMlXY gScreenOffset; extern SfMlXY POSITION; extern int32_t D_8011EE7C; extern void SysInit(uint8_t mode); extern void EGSDeviceControllerRead(SfMlPad **pad, int32_t port); extern void EGSDeviceControllerPoll(void); extern void JoystickProcess(SfMlGobj *gobj); extern void SwapStart(int32_t, int32_t); extern void sf_func_8002A7E0(void); extern int32_t MovementAddGobj(SfMlGobj *gobj); extern int32_t MovementRemoveGobj(SfMlGobj *gobj); extern void GameSysEOL(int32_t); extern void sf_func_80153E24(void); extern void menu_08980(void); extern int32_t TextReplaceString(int32_t id, char *text); extern void TextRemoveString(int32_t id); extern void EGSDisplayMalloc(int32_t, int32_t); extern int32_t SysLoadData(const char *name, uint8_t **buf, int32_t size); extern void TextUpdate(void); extern void PlasmaRun(uint8_t *); extern void TextSetStringIntensity(int32_t id, uint8_t r, uint8_t g, uint8_t b); extern void InterfaceAnimate(int32_t); extern void SwapExec(void); extern void EGSDisplaySort(int32_t draw, uint32_t tick); extern int32_t mlState __asm__("gSystemState"); extern uint32_t mlTick __asm__("gSystemTick"); extern uint8_t MlMovieStatus(void) __asm__("SysGetMovieStatus"); extern uint8_t MlIsPaused(void) __asm__("SysIsPaused"); void MainLoop(void)
{
#ifdef SF_PS1_MATCHING
#define ML_DEBUG_BREAK() __asm__ volatile("break 0")
#else
#define ML_DEBUG_BREAK() ((void)0)
#endif
#define ML_BIT_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
#define ML_ABS(v) ({ int32_t v_ = (v); if (v_ < 0) { v_ = -v_; } v_; })
    SfMlPad *pad;
    SfMlPad *pad1;
    SfMlPad *pad2;
    uint8_t mode;
    int32_t state;

    extern int32_t VSync(int32_t);
    extern int32_t palVBlankCount;

    mlTick = 0;
    D_8011F630 = 0;
    sf_sys_demo_flag_8011F684 = 0;
    for (;;) {
        if (mlState == 2) {
            if (gSysHaltState == 2) {
                mSystemStateDepth = 1;
                gSysHaltState = 4;
            } else {
                SysStatePop();
            }
        }
        mode = gSysHaltState;
        if (mode == 5) {
            gSysHaltState = 0;
            SysStatePush(4);
        } else {
            gSysHaltState = 0;
            SysInit(mode);
        }
        while (gSysHaltState == 0) {
            mlTick++;
            if (sf_main_cheat_available_8011f654) {
                uint8_t *buttons;
                EGSDeviceControllerRead(&pad, 0);
                buttons = pad->buttons;
                if (ML_BIT_TEST(buttons, 2) && ML_BIT_TEST(buttons, 0) &&
                    ML_BIT_TEST(buttons, 3) && ML_BIT_TEST(buttons, 1))
                    ML_DEBUG_BREAK();
            }
            EGSDeviceControllerPoll();
            switch (mlState) {
            case 3:
                if (!movieOpenFlag)
                    SysStopMovie();
                else
                    JoystickProcess(sfMlPlayers[0].gobj);
                break;
            case 0:
            case 5:
                if (gCurrentDisc < 0) {
                    SwapStart(gSysInfo >= 8 && gSysInfo != 21 && gSysInfo < 23, 1);
                } else {
                    sf_func_8002A7E0();
                    gSaveTimer++;
                    MovementAddGobj(sfMlPlayers[0].gobj);
                    if (gMultiPlayerFlag)
                        MovementAddGobj(sfMlPlayers[1].gobj);
                }
                break;
            case 11:
            case 12:
                if (!MlMovieStatus()) {
                    state = mlState;
                    SysStatePop();
                    if (state == 11)
                        GameSysEOL(0);
                    else
                        SysHalt(4);
                }
                break;
            case 4:
                if (sfMlPlayers[0].gobj) {
                    memset(sfMlPlayers, 0, sizeof(sfMlPlayers));
                    if (gInterface)
                        gInterface->active = 0;
                    if (D_80114708)
                        D_80114708->active = 0;
                    D_80114708 = 0;
                }
                sf_func_80153E24();
                break;
            case 7:
                sf3_player_no_fall_flag = 1;
                menu_08980();
                state = mlState;
                if (state != 7) {
                    mlState = 0;
                    StreamSynchronous();
                    mlState = state;
                    EGSDisplayQueueInterrupt((SfAddress)PlayerClearNoFallFlag, 5, 0);
                    SysPauseXA(0);
                } else {
                    CheckStreamRequests(0);
                }
                break;
            case 8: {
                EGSDeviceControllerRead(&pad1, 0);
                EGSDeviceControllerRead(&pad2, 4);
                state = 0;
                if (pad1->status != 0xFF && (!gMultiPlayerFlag || pad2->status != 0xFF)) {
                    if (ML_BIT_TEST(pad1->buttons, 6) || (gMultiPlayerFlag && ML_BIT_TEST(pad2->buttons, 6)))
                        state = 1;
                }
                if (state || sf_sys_demo_flag_8011F684) {
                    TextRemoveString(TextReplaceString(D_80168888, D_8011EE80));
                    TextRemoveWindowNow(InitGlobal_80114710[0]);
                    InterfaceForceOff(0, 1);
                    D_80168888 = -1;
                    InitGlobal_80114710[0] = -1;
                    EGSDisplayMalloc(EGSMemAvail(), 0);
                    D_8011F69C = 0;
                    if (sf_sys_demo_flag_8011F684) {
                        char name[32];

                        D_8011F69C = D_8014A150;
                        sprintf(name, "\\COMMON\\%s.DEM;1", D_8010C874[gSysInfo]);
                        if (!SysLoadData(name, &D_8011F69C, 4096))
                            sf_sys_demo_flag_8011F684 = 0;
                    }
                    SysStatePop();
                    mlTick = 0;
                } else {
                    TextUpdate();
                    PlasmaRun(D_80169BC0);
                }
                if (!(mlTick & 0xF) && D_80168888 != -1) {
                    uint32_t blink = (mlTick & 0x10) >> 4;
                    TextSetStringIntensity(D_80168888, blink * 200, blink * 200, blink * 255);
                }
                break;
            }
            case 9:
                MovementRemoveGobj(sfMlPlayers[0].gobj);
                if (gMultiPlayerFlag)
                    MovementRemoveGobj(sfMlPlayers[1].gobj);
                CheckStreamRequests(0);
                InterfaceAnimate(0);
                TextUpdate();
                SysStallCheck();
                break;
            case 10: {
                SfMlPad *p;
                EGSDeviceControllerRead(&p, 0);
                if (p->status != 0xFF && *(uint16_t *)p->buttons) {
                    TextRemoveWindowNow(InitGlobal_80114710[0]);
                    InitGlobal_80114710[0] = -1;
                    SysStatePop();
                } else {
                    TextUpdate();
                }
                break;
            }
            case 13:
                InterfaceAnimate(0);
                TextUpdate();
                SwapExec();
                break;
            }
            {
                uint16_t x, y, w, h;
                y = gScreenOffset.y;
                x = gScreenOffset.x;
                if (ML_ABS((int16_t)gScreenOffset.x) > 16 || ML_ABS((int16_t)y) > 16) {
                    x = y = 0;
                    gScreenOffset.y = 0;
                    gScreenOffset.x = 0;
                }
                EGSDeviceGraphicsGetResolution(&w, &h);
                POSITION.x = x + ((int16_t)w >> 1);
                POSITION.y = y + ((int16_t)h >> 1);
            }
            if (D_8011EE7C == mlState) {
                uint8_t paused = MlIsPaused();
                EGSDisplaySort(paused == 0, paused ? 0x7FFFFFFF : gExeTick);
            } else {
                EGSDisplayNoSort();
                if (mlState != 6)
                    D_8011EE7C = mlState;
                else
                    SysStatePop();
                if (sfMlPlayers[0].gobj && sfMlPlayers[0].gobj->anim) {
                    sfMlPlayers[0].gobj->anim->faceList = 0;
                    sfMlPlayers[0].gobj->anim->flags &= ~2;
                }
                if (sfMlPlayers[1].gobj && sfMlPlayers[1].gobj->anim) {
                    sfMlPlayers[1].gobj->anim->faceList = 0;
                    sfMlPlayers[1].gobj->anim->flags &= ~2;
                }
            }
            palVBlankCount = VSync(1);
        }
        SysReallyHalt();
    }
}

void iSubtitle(uint8_t *text, uint32_t frames)
{
    extern int32_t ssSubtitleString;
    extern uint8_t ssSubtitlePacket[];
    void SubtitleStart(void);
    void SubtitleContinue(void);
    int32_t TextAddString(int32_t window, char *text, uint32_t frames, uint32_t flags);
    uint32_t TextIsStringShowing(uint32_t id);
    void TextShowStringNow(uint32_t id);
    void TextSetStringIntensity(uint32_t id, uint8_t red, uint8_t green, uint8_t blue);
    char line[100];
    char *out;
    int32_t delay;
    int32_t i;
    uint8_t c;
    uint8_t end;
    int32_t window;

    out = line;
    delay = 0;
    if (frames) {
        EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0);
        EGSDisplayQueueInterrupt((SfAddress)SubtitleStart, 0, 0);
    }
    for (i = 0; i < 100; i++, text++, out++) {
        c = *text;
        if (c == 0) {
            goto terminate;
        }
        if (c == '/') {
            for (;;) {
                text++;
                c = *text;
                if (c >= '0' && c <= '9') {
                    delay = (c - '0') + delay * 10;
                    continue;
                }
                end = c;
                if (end == 0) {
                    break;
                }
                if (end == '/') {
                    break;
                }
            }
            EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0x7fffffff);
            if (delay != 0 && delay < 666) {
                EGSDisplayQueueInterrupt(line[0] ? (SfAddress)SubtitleContinue : (SfAddress)SubtitleStart,
                                         delay, end ? (uint32_t)text : 0);
            }
terminate:
            *out = 0;
            break;
        }
        *out = c;
    }
    window = TextAddWindow(-100, 42, 200, 32);
    if (TextIsStringShowing(ssSubtitleString))
        TextRemoveWindowNow(window);
    if (line[0]) {
        TextSetWindowJustification(window, 0);
        TextSetWindowBackground(window, ssSubtitlePacket);
        EGSDisplayBuildPoly4FTrans(ssSubtitlePacket, 0x281814, 0, 0, 0, 0, 2);
        ssSubtitleString = TextAddString(window, line, frames ? frames : 120, 0);
        TextSetStringIntensity(ssSubtitleString, 255, 255, 0);
        TextShowStringNow(ssSubtitleString);
    } else {
        ssSubtitleString = -1;
    }
}

void iDrawInstructions(int32_t which, int32_t detail)
{
    extern int32_t MenuGlobal_8014B0D8[];
    extern int32_t MenuGlobal_8014B0DC;
    extern int32_t MenuGlobal_8014AC38;
    extern uint8_t *MenuGlobal_80114920;
    extern char *D_8014B5CC[];
    extern char D_801423F0[];
    extern int32_t TextAddString(int32_t window, char *text, int32_t index, void *font);
    extern void TextStringMakeNoise(int32_t string, int32_t noise);
    extern int32_t TextStringLength(int32_t string, int32_t mode);
    extern void TextMoveString(int32_t string, int32_t x, int32_t y);
    int32_t *last = MenuGlobal_8014B0D8;
    char text[40];
    int32_t string;
    void *font;
    char *name;

    if (*last == which && MenuGlobal_8014B0DC == detail)
        return;
    *last = which;
    MenuGlobal_8014B0DC = detail;
    if (MenuGlobal_8014AC38 != -1) {
        register int32_t none __asm__("$3") = 10;
        if (which == none)
            TextRemoveWindow(MenuGlobal_8014AC38);
        else
            TextRemoveWindowNow(MenuGlobal_8014AC38);
    }
    if (which == 10)
        return;
    name = D_8014B5CC[which];
    if (detail != 10)
        sprintf(text, D_801423F0, name, D_8014B5CC[detail]);
    else
        strcpy(text, name);
    font = MenuGlobal_80114920 + 0x5768;
    TextSetWindowJustification(MenuGlobal_8014AC38, 0);
    TextSetWindowColor(MenuGlobal_8014AC38, 130, 160, 200);
    string = TextAddString(MenuGlobal_8014AC38, text, -1, font);
    TextStringMakeNoise(string, 1);
    TextStringLength(string, 1);
    if (which == 9)
        TextMoveString(string, 0x60, 0x58);
    else {
        extern int32_t TextStringRect(uint32_t, void *);
        int16_t *rect = (int16_t *)TextStringRect(string, 0);
        if (rect[3] > 12)
            TextMoveString(string, rect[0] + rect[2] / 2, rect[1] - 8);
    }
}

void menu_04AC4(void)
{
    typedef struct {
        int32_t type;
        const void *label;
        uint32_t action;
    } Entry;
    extern volatile uint32_t cheatFlags __asm__("gCheatInfo");
    extern uint8_t hardDifficulty __asm__("gDifficultyHard");
    extern Entry entries[] __asm__("menuItems_8014B1F8");
    extern int32_t entryCount __asm__("D_8014AF1C");
    extern const char title0[], title1[], title2[], title3[], title4[];
    extern const char group0[], group1[], group2[];
    extern const char *description0[], *description1[], *description2[];
    extern const void *rowValue0, *rowValue1, *rowValue2;
    extern const void *hardValue0, *hardValue1;
    extern char groupText0[], groupText1[], groupText2[];
    extern char *append(char *, const char *) __asm__("strcat");
    extern uint32_t length(const char *) __asm__("strlen");
    uint32_t flags = cheatFlags;
    register uint32_t groupFlags __asm__("$2");
    Entry *next = entries;
    char *text, *group2Base;

#define APPEND_ENTRY(typeValue, labelValue) \
    do { next->type = (typeValue); next->label = (labelValue); ++next; } while (0)
#define APPEND_DESCRIPTION(flagValue, descriptionValue) \
    do { if (cheatFlags & (flagValue)) append(text, (descriptionValue)); } while (0)

    if (flags & 1) {
        next->type = 0;
        ++next;
        entries[0].label = title0;
    }
    if (flags & 2)
        APPEND_ENTRY(0, title1);
    if (cheatFlags & 4)
        APPEND_ENTRY(3, title2);
    if (cheatFlags & 8)
        APPEND_ENTRY(0, title3);
    if (cheatFlags & 16)
        APPEND_ENTRY(0, title4);

    /* Each group starts with a fresh flag load and a separately bound output pointer. */
    groupFlags = cheatFlags;
    __asm__ ("" : "=r"(groupFlags) : "0"(groupFlags));
    text = groupText0;
    __asm__ ("" : "=r"(text) : "0"(text));
    text[0] = '\0';
    if (groupFlags & 0x20)
        append(text, description0[0]);
    APPEND_DESCRIPTION(0x40, description0[1]);
    APPEND_DESCRIPTION(0x80, description0[2]);
    if (text[0]) {
        APPEND_ENTRY(0, group0);
        next->type = 1;
        groupText0[length(text) - 2] = '\0';
        next->label = &rowValue0;
        ++next;
    }

    groupFlags = cheatFlags;
    __asm__ ("" : "=r"(groupFlags) : "0"(groupFlags));
    text = groupText1;
    __asm__ ("" : "=r"(text) : "0"(text));
    text[0] = '\0';
    if (groupFlags & 0x200)
        append(text, description1[0]);
    APPEND_DESCRIPTION(0x1000, description1[1]);
    APPEND_DESCRIPTION(0x100, description1[2]);
    APPEND_DESCRIPTION(0x400, description1[3]);
    APPEND_DESCRIPTION(0x8000, description1[4]);
    APPEND_DESCRIPTION(0x20000, description1[5]);
    APPEND_DESCRIPTION(0x2000, description1[7]);
    APPEND_DESCRIPTION(0x4000, description1[8]);
    APPEND_DESCRIPTION(0x10000, description1[9]);
    APPEND_DESCRIPTION(0x800, description1[6]);
    group2Base = groupText1;
    __asm__ ("" : "=r"(group2Base) : "0"(group2Base));
    if (group2Base[0]) {
        APPEND_ENTRY(0, group1);
        next->type = 1;
        groupText1[length(group2Base) - 2] = '\0';
        next->label = &rowValue1;
        ++next;
    }

    text = groupText2;
    __asm__ ("" : "=r"(text) : "0"(text));
    text[0] = '\0';
    groupFlags = cheatFlags;
    __asm__ ("" : "=r"(groupFlags) : "0"(groupFlags));
    if (groupFlags & 0x40000)
        append(text, description2[0]);
    APPEND_DESCRIPTION(0x80000, description2[1]);
    APPEND_DESCRIPTION(0x100000, description2[2]);
    APPEND_DESCRIPTION(0x200000, description2[3]);
    if (text[0]) {
        APPEND_ENTRY(0, group2);
        next->type = 1;
        groupText2[length(text) - 2] = '\0';
        next->label = &rowValue2;
        ++next;
    }
    if (hardDifficulty) {
        const void *label = &hardValue0;
        __asm__ ("" : "=r"(label) : "0"(label));
        APPEND_ENTRY(0, label);
        label = &hardValue1;
        __asm__ ("" : "=r"(label) : "0"(label));
        APPEND_ENTRY(0, label);
    }

    entryCount = next - entries;
#undef APPEND_DESCRIPTION
#undef APPEND_ENTRY
}

void iSetupTally(void)
{
    typedef struct {
        uint8_t pad_00[12];
        int32_t round_ticks;
        int32_t pad_10;
        int32_t round_wins, round_deaths, round_kills;
        int32_t pad_20[2];
        int32_t matches, best_ticks, wins, deaths, kills;
        int32_t pad_3c[2];
    } SfTallyPlayer;
    typedef struct {
        uint32_t flags;
        char *text;
        uint32_t pad_08;
    } SfTallyLabel;
    extern uint8_t *mData;
    extern uint8_t tallyArena;
    extern char **tallyArenaNames;
    extern const char titleMpHogName[], tallyTimeFormat[], tallyRoundFormat[], tallyTotalFormat[];
    extern uint32_t tallyElapsedTicks;
    extern char tallyArenaText[], tallyElapsedText[], tallyShortLabels[][4];
    extern char *tallyHeaderText[2];
    extern char *tallyStatsHeading[];
    extern SfTallyLabel tallyLabels[];
    extern SfTallyPlayer tallyPlayers[2];
    extern void iTallySpriteLoader(uint32_t);
    extern int32_t TextAddString(int32_t, char *, int32_t, int32_t);
    char buffer[40];
    extern int32_t strlen(const char *);
    extern char tallyLineBreak[], tallyNoBreak[];
    int32_t window, index, elapsed, seconds, length;
    register char *heading __asm__("$6");
    register SfTallyPlayer *base __asm__("$22");
    SfTallyLabel *label = tallyLabels;
    SfTallyPlayer *player, *opponent;
    char (*shortLabel)[4];

    InterfaceSetMode(0, 9);
    EGSFileOpen(titleMpHogName, (SfAddress *)(mData + 0x1acc0));
    EGSFileReadHogDirectory(*(SfFileSlot **)(mData + 0x1acc0),
                            (SfHogSectorHeaderView *)(mData + 0x1a4c0));
    OpenHogForStreaming(titleMpHogName, (SfHogSectorHeaderView *)(mData + 0x1a4c0));
    iTallySpriteLoader((uint32_t)-1);

    strcpy(tallyArenaText, tallyArenaNames[tallyArena]);
    length = strlen(tallyArenaText);
    for (index = 0; index < length; index++) {
        if (tallyArenaText[index] == '\n')
            break;
    }
    elapsed = tallyElapsedTicks / 20;
    label->flags = 0;
    (label++)->text = (char *)tallyHeaderText;
    sprintf(tallyElapsedText, tallyTimeFormat, elapsed / 60, elapsed % 60,
            index >= length ? tallyLineBreak : tallyNoBreak);
    label->flags = 0;
    (label++)->text = (char *)(tallyHeaderText + 1);
    index = 117;
    shortLabel = tallyShortLabels;
    do {
        label->text = *shortLabel++;
        index++;
        label->flags = 0;
        label++;
    } while (index < 122);

    window = TextAddWindow(-73, -31, 146, 99);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 0);
    *(int32_t *)(mData + 0x8004) = window;
    window = TextAddWindow(-168, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 1);
    *(int32_t *)(mData + 0x8008) = window;
    window = TextAddWindow(-114, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, -1);
    *(int32_t *)(mData + 0x800c) = window;
    window = TextAddWindow(72, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, 1);
    *(int32_t *)(mData + 0x8010) = window;
    window = TextAddWindow(126, 1, 43, 170);
    TextSetWindowColor(window, 110, 130, 200);
    TextSetWindowJustification(window, -1);
    base = tallyPlayers;
    *(int32_t *)(mData + 0x8014) = window;

    for (index = 0, player = base; index < 2; index++, player++) {
        int32_t offset;
        /* Keep the current record as the induction pointer. */
        __asm__("" : "=r"(player) : "0"(player));
        player->wins += player->round_wins;
        player->kills += player->round_kills;
        player->deaths += player->round_deaths;

        opponent = (SfTallyPlayer *)((1 - index) * sizeof(*base) + (uintptr_t)base);
        if (opponent->round_ticks > 0 &&
            (opponent->round_ticks < opponent->best_ticks || opponent->best_ticks == 0))
            opponent->best_ticks = opponent->round_ticks;

        seconds = opponent->round_ticks / 20;
        heading = tallyStatsHeading[0];
        sprintf(buffer, tallyRoundFormat, heading, player->round_wins,
                player->round_kills, player->round_deaths, seconds / 60, seconds % 60);
        offset = index * 8;
        TextAddString(*(int32_t *)(mData + offset + 0x8008), buffer, -1, 0);

        seconds = opponent->best_ticks / 20;
        heading = tallyStatsHeading[1];
        sprintf(buffer, tallyTotalFormat, heading, player->wins,
                player->kills, player->deaths, seconds / 60, seconds % 60, player->matches);
        TextAddString(*(int32_t *)(mData + offset + 0x800c), buffer, -1, 0);
    }
}
