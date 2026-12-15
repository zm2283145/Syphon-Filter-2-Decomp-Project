/* English PAL variants. The regional verifier compiles each definition separately.
 * Owners and compilation flags come from the matching US manifests.
 * Both English revisions use 255-line buffers with a 127-line midpoint.
 * iInterfaceDoScope is revision 1 only. Its larger local string buffer is
 * inferred from the extra 48 bytes in the frame around the sprintf call.
 */
#include "sf/recovered.h"

int main(void)
{
    typedef struct { char s[5]; } SfMpName;
    typedef struct {
        SfMpName name;
        uint8_t pad05[3];
        uint32_t flags0 : 8;
        uint32_t flags8 : 1;
        uint32_t options : 3;
        uint32_t flags12 : 4;
        uint32_t value : 8;
        uint32_t flags24 : 8;
        uint8_t rest[56];
    } SfMpPlayer;
    typedef struct {
        SfMpPlayer player[2];
        uint8_t a;
        uint8_t b;
        uint8_t pad[2];
        uint8_t flags;
        uint8_t pad2[3];
    } SfMpGameInfo;
    extern SfMpGameInfo gMpGameInfo;
    extern char sf_main_default_player_name_8011ee74[5] __attribute__((aligned(4)));
    extern uint8_t sf_main_cheat_available_8011f654[];
    extern int8_t gCurrentDisc_a[] __asm__("gCurrentDisc");
    extern int ResetCallback(void);
    extern void EGSDeviceSetVideoType(int32_t type);
    extern void MainLoop(void);
    SfMpPlayer *p;
    int32_t *def;
    int i;

    sf_main_cheat_available_8011f654[0] = 0;
    EGSMiscMemset((uint32_t *)&gMpGameInfo, 0, sizeof(gMpGameInfo));
    gMpGameInfo.a = 12;
    gMpGameInfo.b = 10;
    gMpGameInfo.flags |= 1;
    gMpGameInfo.flags &= ~2;
    for (i = 0, def = (int32_t *)sf_main_default_player_name_8011ee74; i < 2; i++) {
        p = &gMpGameInfo.player[i];
        __builtin_memcpy(p, def, 5);
        p->flags0 = 0;
        p->options = 7;
        p->value = 100;
    }
    ResetCallback();
    EGSDeviceSetVideoType(1);
    gCurrentDisc_a[0] = -1;
    MainLoop();
    return 0;
}

void SysInit(uint8_t mode)
{
    typedef struct SfSysInitEntry { int16_t type; uint8_t pad_02[26]; } SfSysInitEntry;
    typedef struct SfSysInitQueue { int32_t count; SfSysInitEntry entries[100]; } SfSysInitQueue;
    typedef struct SfSysInitTimer { uint8_t pad_00[16]; int32_t active; } SfSysInitTimer;
    typedef struct SfSysInitAnim { uint8_t pad_00[32]; SfSysInitTimer *timer; uint8_t pad_24[4]; uint32_t flags; } SfSysInitAnim;
    typedef struct SfSysInitModel { uint8_t pad_00[16]; SfSysInitAnim *anim; } SfSysInitModel;
    typedef struct SfSysInitGobj { uint8_t pad_00[8]; SfSysInitModel *model; } SfSysInitGobj;
    extern SfSysInitQueue sfSysInitQueue __asm__("sysMsgQueue");
    extern int32_t sfSysInitTick[] __asm__("gSystemTick");
    extern int32_t sfSysInitObjCount __asm__("gLevelGameObjCount");
    extern SfSysInitGobj **sfSysInitGobjs __asm__("gGobjArray");
    extern int32_t sfSysInitEOLLock __asm__("mSaveEOLLock");
    extern uint8_t sfSysInitDisc __asm__("gCurrentDisc");
    extern uint8_t sfSysInitLevelReady __asm__("gLevelReady");
    extern uint8_t sfSysInitPlayerInfo[] __asm__("gPlayerInfo");
    extern uint32_t *sfSysInitHogFile __asm__("gLoadHogFile");
    extern uint32_t sfSysInitHogEntry __asm__("D_8011F538");
    extern uint8_t sfSysInitHogBase[] __asm__("D_801B92A8");
    extern int32_t sfSysInitStateDepth __asm__("mSystemStateDepth");
    extern int32_t sfSysInitDemoWin __asm__("mDemoWin");
    extern char *sfSysInitKeyFiles[] __asm__("gCdKeyFile");
    extern char sfSysInitMovieName[] __asm__("sf_sys_movie_overlay_name_8010904c");
    extern char sfSysInitOverlayName[] __asm__("sf2_change_overlay_name");
    extern uint8_t sfSysInitOverlayDest[] __asm__("sf2_change_overlay_destination");
    extern void sfSysInitBreakDraw(void) __asm__("func_800F86B0");
    extern void sfSysInitEntry(uint8_t mode) __asm__("func_8015D0CC");
    int32_t file[2];
    int32_t i;
    int32_t n;
    int32_t offset;

    sfSysInitTick[0] = 0;
    sfSysInitHogFile = 0;
    EGSDebugInit(0);
    EGSMemInit(0x801FF000);
    EGSDebugInit(0);
    if (mode == 3) {
        for (n = 0; n < sfSysInitObjCount; n++) {
            SfSysInitGobj *gobj = sfSysInitGobjs[n];
            SfSysInitAnim *anim = 0;

            if (gobj != 0) {
                if (gobj->model != 0) {
                    anim = gobj->model->anim;
                }
                if (anim != 0 && (anim->flags & 0x400000)) {
                    anim->timer->active = 0;
                }
            }
        }
    }
    EGSHMDSetAnimationFinishedCallback(0);
    if (mode == 1) {
        sfSysInitEOLLock = 0;
        EGSDeviceGraphicsInit(384, 255, 0);
        EGSDisplayInit();
        EGSDeviceCdInit();
        sfSysInitHogFile = &sfSysInitHogEntry;
        sfSysInitHogEntry = (uint32_t)sfSysInitHogBase;
        if (sfSysInitStateDepth != mode) {
            sfSysInitStateDepth = mode;
        }
        SysLoadTextureCacheOverlay(sfSysInitMovieName, 0);
        EGSDeviceCounterInitSystemClock();
        EGSDeviceControllerInit();
        for (i = 0; i < 2; i++) {
            if (EGSFileOpen(sfSysInitKeyFiles[i], file) == 0) {
                sfSysInitDisc = i;
                EGSFileClose(file);
                break;
            }
        }
    } else {
        EGSDisplayInit();
        EGSDeviceRender();
        EGSDeviceRender();
        PauseTerrainStream();
        UnpauseTerrainStream();
        sfSysInitBreakDraw();
    }
    SysLoadOverlay(sfSysInitOverlayName, sfSysInitOverlayDest, 0);
    SYSRelocInit();
    SYSCasInit();
    SYSCameraInit();
    SYSMovementInit();
    SYSGameInit();
    InitFunction_0F6EC();
    SysJoystickInit();
    if (mode != 3) {
        memset(sfSysInitPlayerInfo, 0, 0xAB8);
    }
    for (offset = 99 * 28; offset >= 0; offset -= 28) {
        *(int16_t *)((uint8_t *)sfSysInitQueue.entries + offset) = 0;
    }
    sfSysInitQueue.count = 0;
    GameSysTableHook();
    sfSysInitLevelReady = 0;
    sfSysInitEntry(mode);
    if (mode != 1) {
        TerrainUpdateActivation(1);
    } else {
        SysStatePush(4);
    }
    sfSysInitDemoWin = -1;
}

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
    EGSDeviceGraphicsSetResolution(384, 255);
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
                if (y < 255) {
                    y = copyY + 255;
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
                if (y >= 255) {
                    y = copyY - 255;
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
                if (frame.clearRect.height != 255) {
                    frame.clearRect.height = 255;
                    frame.clearRect.y = frame.clearRect.y >= 255 ? 255 : 0;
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
                if (rect->y >= 255)
                    rect->y -= 255;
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
    t.h = 287;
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

void InterfaceSetClientRegion(uint8_t *iface, int16_t *rect)
{
    int32_t off, lo, hi;
    uint8_t *spr;

    *(int16_t **)(*(uint8_t **)(iface + 28) + 12) = rect;
    spr = *(uint8_t **)(iface + 28);
    *(uint16_t *)(spr + 6) |= 1;

    off = 0;
    if (rect[0] < 13) {
        off = off + rect[0] - 12;
        lo = 12;
    } else {
        lo = rect[0];
    }
    hi = rect[0] + rect[2];
    if (hi >= 372) {
        off = off + (hi - 372);
        hi = 372;
    }
    off += lo + hi;
    off /= 2;
    *(int32_t *)(iface + 12) = lo - off + 10;
    *(int32_t *)(iface + 20) = hi - off - 10;
    *(int32_t *)(iface + 4) = off - 192;

    {
        int32_t y;
        off = 0;
        if (rect[1] >= 255)
            y = rect[1] - 255;
        else
            y = rect[1];
        if (y < 11) {
            off = off + (y - 10);
            lo = 10;
        } else {
            lo = y;
        }
        hi = y + rect[3];
        if (hi >= 245) {
            off = off + (hi - 245);
            hi = 245;
        }
        off += lo + hi;
        off /= 2;
        *(int32_t *)(iface + 16) = lo - off + 8;
        *(int32_t *)(iface + 24) = hi - off - 8;
        *(int32_t *)(iface + 8) = off - 127;
    }
}

void ParticleDisplayPolyFlat4(uint8_t *group)
{
    typedef struct { int32_t x; int32_t y; int32_t z; int32_t pad; } SfPfVec;
    typedef struct { int16_t m[3][3]; int32_t t[3]; } SfPfMatrix;
    typedef struct { uint32_t tag; int16_t x; int16_t y; uint8_t pad08[12]; uint8_t r; uint8_t g; uint8_t b; uint8_t pad17[5]; int16_t w; int16_t h; uint8_t pad20[4]; int32_t depth; } SfPfSprite;
    typedef struct SfPfParticle { uint8_t pad00[12]; struct SfPfParticle *next; uint8_t pad10[22]; int16_t age; uint8_t pad28[1]; uint8_t cam; uint8_t pad2a[6]; SfPfSprite sprite; uint8_t pad58[12]; int16_t life; } SfPfParticle;
    typedef struct { uint8_t pad00[4]; uint32_t mode; uint8_t pad08[2]; uint8_t size; uint8_t pad0b; } SfPfDef;
    typedef struct { int16_t *matrix; uint8_t pad04[2]; uint8_t flags; } SfPfCamera;
    extern SfPfCamera *sfPfCamera __asm__("camera");
    extern SfPfDef sfPfDefs[] __asm__("D_80114C98");
    extern uint8_t sfPfP2Flag __asm__("player2UpdateFlag");
    extern uint8_t *sfPfCam2 __asm__("camera2Particle");
    extern int16_t sfPfPosition[] __asm__("POSITION");
    extern int16_t sfPfCos[] __asm__("cosTable");
    extern void ParticleTransformWorldToScreen(void *world, SfPfVec *screen);
    extern void particleDeletePoly(SfPfParticle *p, int32_t mode);
    extern void particleAddPoly(SfPfParticle *p, int32_t mode);
    extern void ParticleFree(uint8_t *group, SfPfParticle *p, SfPfParticle *prev);
    extern void EGSDisplayFogSprite(SfPfSprite *sprite, int32_t z);
    extern void particleUpdateSpriteCamera2(SfPfParticle *p);
    auto inline int16_t originX(void) { return sfPfPosition[0] - 0xC0; }
    auto inline int16_t originY(void) { return sfPfPosition[1] - 127; }
    auto inline int16_t screenY(int32_t y) { y = -y; return y - originY(); }
    SfPfVec screen;
    SfPfVec pos;
    SfPfVec up;
    SfPfMatrix m;
    SfPfParticle *p;
    SfPfParticle *prev;
    SfPfSprite *sprite;
    SfPfDef *def;
    int16_t *mat;
    int32_t height;
    uint8_t infrared;
    int32_t added;
    register int32_t scale __asm__("$19");
    int32_t size;
    int32_t fog;
    int32_t depth;
    uint32_t idx;
    int32_t bias;
    int32_t sum;
    uint32_t mode;
    register int32_t top __asm__("$2");

    p = *(SfPfParticle **)group;
    idx = group[0x32];
    height = group[0x2B];
    mat = sfPfCamera->matrix;
    infrared = sfPfCamera->flags & 0x10;
    m.m[0][0] = mat[0];
    m.m[0][1] = -mat[1];
    m.m[0][2] = mat[2];
    m.m[1][0] = -mat[3];
    m.m[1][1] = mat[4];
    m.m[1][2] = -mat[5];
    m.m[2][0] = mat[6];
    m.m[2][1] = -mat[7];
    m.m[2][2] = mat[8];
    prev = 0;
    added = 0;
    up.x = m.m[0][1];
    up.y = m.m[1][1];
    up.z = m.m[2][1];
    pos.x = *(int16_t *)(group + 0xC) + ((up.x * height) >> 8);
    pos.y = *(int16_t *)(group + 0xE) + ((up.y * height) >> 8);
    pos.z = *(int16_t *)(group + 0x10) + ((up.z * height) >> 8);
    def = &sfPfDefs[idx];
    ParticleTransformWorldToScreen(&pos, &screen);
    scale = 0;
    if (screen.z > 0 && ((uint32_t)(screen.x + 0xFF) < 0x1FF || (*(uint32_t *)(group + 8) & 0x80000))) {
        scale = screen.y;
        pos.x = *(int16_t *)(group + 0xC);
        pos.y = *(int16_t *)(group + 0xE);
        pos.z = *(int16_t *)(group + 0x10);
        ParticleTransformWorldToScreen(&pos, &screen);
        if (screen.y >= scale) {
            scale = 0;
        } else {
            top = scale - screen.y;
            scale = top << 6;
            if (scale > 0x7FFF)
                scale = 0x7FFF;
        }
    }
    if (group[0x2D] == 0) {
        if (scale != 0) {
            added = 1;
            group[0x2D] = 1;
        }
    } else if (scale == 0 && !gMultiPlayerFlag) {
        for (p = *(SfPfParticle **)group; p != 0; p = p->next)
            particleDeletePoly(p, 1);
        group[0x2D] = 0;
        return;
    }
    for (; p != 0; p = p->next) {
        sprite = &p->sprite;
        if (sfPfP2Flag)
            sprite = (SfPfSprite *)(sfPfCam2 + p->cam * 96 + 4);
        sprite->tag |= 0x80000000;
        if (scale != 0) {
            ParticleTransformWorldToScreen(p, &screen);
            if (screen.z < 0x1F) {
                if (*(int16_t *)(group + 0x28) < 0 && !(*(uint32_t *)(group + 8) & 0x1000000)) {
                    ParticleFree(group, p, prev);
                    goto next;
                }
            } else {
                size = (scale * def->size) >> 4;
                sprite->x = screen.x - originX();
                sprite->y = screenY(screen.y);
                mode = def->mode & 3;
                fog = 0;
                if (mode == 2)
                    size = ((size * -sfPfCos[((((p->life - p->age) << 11) / p->life + 0x400) >> 7) & 0x1F]) >> 12) + (scale >> 2);
                else if (mode == 0)
                    size = size * (p->life - p->age) / p->life + (scale >> 1);
                else if (mode == 1)
                    size = size * (p->age + 1) / p->life;
                sprite->w = size;
                sprite->h = size;
                if (screen.z < 0x200)
                    fog = 16 - (screen.z >> 5);
                depth = ((screen.z >> 2) - (screen.z >> 4) + (bias = *(int8_t *)(group + 0x2E) - 16)) + fog;
                if (depth < 0)
                    depth = 0;
                sprite->depth = depth;
                sprite->tag &= 0x7FFFFFFF;
                if (infrared) {
                    sum = sprite->r + sprite->g + sprite->b;
                    sprite->r = 0;
                    sprite->b = 0;
                    sprite->g = sum >> 2;
                }
                if (*(uint32_t *)(group + 8) & 0x400000)
                    EGSDisplayFogSprite(sprite, screen.z);
            }
        }
        prev = p;
    next:
        if (gMultiPlayerFlag && !sfPfP2Flag)
            particleUpdateSpriteCamera2(p);
    }
    if (added && !gMultiPlayerFlag) {
        for (p = *(SfPfParticle **)group; p != 0; p = p->next)
            particleAddPoly(p, 1);
    }
}

/* All menu border, grid and line arrays moved forward by 0xC20. */
int32_t iAnimateMenu(uint8_t *iface, uint8_t show)
{
#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define XY(x, y) ((uint16_t)(x) | ((uint32_t)(y) << 16))
#define ADD(p) EGSDisplayAddPoly((uint8_t *)gTextCamera, (p))
#define ACTIVE(p) WORD((p), 0)
#define ENABLE(n) do { if (!ACTIVE(base + (n))) ADD(base + (n)); } while (0)
#define DISABLE(n) do { if (ACTIVE(base + (n))) EGSDisplayDeletePoly(gTextCamera, base + (n)); } while (0)
    extern int iModifyAnimateFactor(uint8_t, int32_t *);
    extern void InterfaceSetupBorder(int32_t, const uint8_t *, uint8_t *, uint8_t *, const uint8_t *);
    extern void InterfaceSetupGrid(uint8_t *, int, int, int, int, int, int, int, int);
    extern void InterfaceAnimateGrid(int, int, int, uint32_t *);
    extern void InterfaceAnimateBorder(int, int, uint32_t *, uint32_t *);
    extern void iInterfaceUpdateRadar(uint8_t *);
    extern uint8_t *MenuGlobal_80114920;
    extern const uint8_t D_8010A4D0[];
    uint8_t *base = iface + 3164;
    uint8_t *menu, *line;
    int32_t i, step, phase, old_count, count;

    if (!MenuGlobal_80114920)
        return show;
    if (WORD(iface, 64) < 0) {
        uint8_t active = WORD(iface, 96) == 7;
        for (i = 0; i < 6; i++) {
            if (WORD(base + i * 24, 108))
                return active;
        }
    }
    step = WORD(iface, 64);
    if (!(uint8_t)iModifyAnimateFactor(show, &WORD(iface, 64)))
        return 0;
    old_count = step > 0 ? step * 2 : 0;
    step = WORD(iface, 64);
    phase = step * 30 / 12;
    count = step * 2;
    menu = MenuGlobal_80114920;
    if (step <= 0) {
        if (show) {
            InterfaceSetupBorder(30, D_8010A4D0, menu + 22776, menu + 24216, menu + 0x1e578);
            WORD(menu, 22792) = XY(40, -80);
            WORD(menu, 22808) = XY(44, -86);
            InterfaceSetupGrid(menu + 25656, 16, 18, -161, 40, -99, 92, 11, 9);
            InterfaceSetupGrid(menu + 26472, 10, 8, 39, 160, -89, -3, 5, 8);
            EGSDisplayBuildLineF(base + 108, 0xf060f0, 0x04000400, 0x04000400);
            for (i = 1; i < 36; i++)
                EGSDisplayBuildLineF(base + (108 + i * 24), 0xb4645a, 0x04000400, 0x04000400);
            ENABLE(108);
            return 1;
        }
        if (step < 0)
            return 0;
    }
    if (WORD(iface, 2316))
        iInterfaceUpdateRadar(iface);
    InterfaceAnimateBorder(step, 30, (uint32_t *)(menu + 22776), (uint32_t *)(menu + 24216));
    InterfaceAnimateGrid(step, 16, 18, (uint32_t *)(menu + 25656));
    InterfaceAnimateGrid(step, 10, 8, (uint32_t *)(menu + 26472));
    line = menu + 24888;
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    line = menu + 25008;
    if (ACTIVE(line))
        EGSDisplayDeletePoly(gTextCamera, line);
    if (show) {
        /* Each new phase also extends the lines started in the earlier phases. */
        switch (phase) {
        case 26: case 27: case 28: case 29: case 30:
            ENABLE(132);
            WORD(base, 148) = XY(115, 3);
            WORD(base, 152) = XY(115 + (phase - 26) * -56 / 4, 3);
            /* fall through */
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            ENABLE(180);
            WORD(base, 196) = XY(-54, 97);
            WORD(base, 200) = XY(-54 + (phase - 10) * -115 / 20, 97);
            /* fall through */
        case 8: case 9:
            ENABLE(204);
            WORD(base, 220) = XY(-169, 89);
            WORD(base, 224) = XY(-169, 89 + (phase - 8) * 8 / 22);
            /* fall through */
        case 6: case 7:
            ENABLE(228);
            WORD(base, 244) = XY(-169, 50);
            WORD(base, 248) = XY(-169, 50 + (phase - 6) * -81 / 24);
        }
        ENABLE(156);
        WORD(base, 172) = XY(35, -95);
        WORD(base, 176) = XY(35 + phase * 78 / 30, -95);
        line = menu + 26904;
        for (i = old_count; i < count; i++)
            ADD(line + i * 24);
        if (i < 12) {
            WORD(base, 124) = WORD(line + i * 24, 16);
            WORD(base, 128) = WORD(line + i * 24, 20);
        } else {
            EGSDisplayDeletePoly(gTextCamera, base + 108);
        }
    } else {
        switch (phase) {
        case 26: case 27: case 28: case 29: case 30:
            i = (phase - 25) * -56 / 5;
            WORD(base, 148) = XY(115, 3);
            WORD(base, 152) = XY(115 + i, 3);
            /* fall through */
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            i = (phase - 9) * -115 / 21;
            WORD(base, 196) = XY(-54, 97);
            WORD(base, 200) = XY(-54 + i, 97);
            /* fall through */
        case 8: case 9:
            i = (phase - 8) * 8 / 22;
            WORD(base, 220) = XY(-169, 89);
            WORD(base, 224) = XY(-169, 89 + i);
            /* fall through */
        case 6: case 7:
            i = (phase - 5) * -81 / 25;
            WORD(base, 244) = XY(-169, 50);
            WORD(base, 248) = XY(-169, 50 + i);
            break;
        default:
            DISABLE(132);
            DISABLE(180);
            DISABLE(204);
            DISABLE(228);
        }
        if (step <= 0) {
            DISABLE(156);
        } else {
            i = phase * 78 / 30;
            WORD(base, 172) = XY(35, -95);
            WORD(base, 176) = XY(35 + i, -95);
        }
        {
            uint8_t *lines = menu + 26904;
            for (i = count; i < old_count; i++)
                EGSDisplayDeletePoly(gTextCamera, lines + i * 24);
        }
        DISABLE(108);
    }
    return 1;
#undef DISABLE
#undef ENABLE
#undef ACTIVE
#undef ADD
#undef XY
#undef WORD
}

void CheckStreamRequests(int32_t mode)
{
    typedef struct {
        uint32_t first;
        int16_t second;
    } ErrorText;
    typedef struct {
        uint32_t first;
        int16_t second;
        int8_t last;
    } LongErrorText;
    extern uint32_t VSync(int32_t);
    extern void SwapStart(int32_t, int32_t);
    extern void SysStopXA(void);
    /* The stop-read command is zero-extended in the full O32 argument slot. */
    extern int32_t cdControlWord(uint32_t, const void *) __asm__("CdControlF");
    extern int8_t streamDisc;
    extern uint8_t streamSuppressErrors[];
    extern uint32_t streamSyncDeadline;
    extern uint32_t streamStartSector;
    extern int32_t streamPauseTicks, streamPreviousState;
    extern const char streamPauseFormat[8];
    extern const ErrorText streamBadPosition, streamBadSync;
    extern const LongErrorText streamStartError;
    extern uint32_t streamCdPosition;
    register int32_t state __asm__("$16");
    register int32_t active __asm__("$18");
    register int32_t requestMode __asm__("$21");
    register uint8_t *error __asm__("$19");
    register uint8_t *sameError __asm__("$20");
    uint8_t cdLocation[4];
    SfStreamRequestView *request;
    register int32_t previous __asm__("$2");

#define SYSTEM_STATE() \
    ({ int32_t n_; __asm__ volatile ("lw %0,gSystemState" : "=r"(n_) : : "memory"); n_; })
#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
    __asm__ ("lw %0,gSystemState" : "=r"(state));
    BIND1(state);
    previous = streamPreviousState;
    BIND1(previous);
    requestMode = mode;
    active = 1;
    __asm__ ("" : "=r"(requestMode), "=r"(active) : "0"(requestMode), "1"(active));
    if (state != previous) {
        register int32_t next __asm__("$2");
        CdControlF(9, 0);
        if (state == 0)
            FlushStreamReqList(&gStreamReqListPause);
        gCurrentStreamReq = 0;
        /* gTerrainStreamPause is at 0x5b0 relative to the English PAL GP. */
        __asm__ volatile ("sb $0,0x5b0($gp)" : : : "memory");
        __asm__ volatile ("lw %0,gSystemState\n\tnop" : "=r"(next) : : "memory");
        BIND1(next);
        streamPreviousState = next;
    }

#define CURRENT_REQUEST ((SfStreamRequestView *)(uintptr_t)((SfListNode *)(uintptr_t)gCurrentStreamReq)->value)
#define SELECT_QUEUE (SYSTEM_STATE() == 0 ? &gStreamReqListRun : &gStreamReqListPause)
#define COPY_ERROR(destination, source) \
    do { register int32_t lo_ __asm__("$2") = (source).first; \
         register int32_t hi_ __asm__("$3") = (source).second; \
         __asm__ ("" : "=r"(lo_), "=r"(hi_) : "0"(lo_), "1"(hi_)); \
         *(uint32_t *)(destination) = lo_; \
         __asm__ volatile ("sh %1,%0" : "=m"(*(uint16_t *)((destination) + 4)) : "r"(hi_)); } while (0)
    if (gCurrentStreamReq && !CURRENT_REQUEST) {
clear:
        gCurrentStreamReq = 0;
        return;
    }
    {
        int32_t paused;
        __asm__ volatile ("lbu %0,0x5b0($gp)" : "=r"(paused) : : "memory");
        if (!paused)
            goto unpaused;
        if (SYSTEM_STATE() == 0) {
            if (!gStreamReqListRun)
                return;
            __asm__ volatile ("" : : : "memory");
        } else if (!gStreamReqListPause)
            return;
        if (streamSuppressErrors[0])
            return;
        sprintf((char *)cdError, streamPauseFormat, (streamPauseTicks >> 3) + 1);
        if (++streamPauseTicks == 61) {
            SysStopXA();
            streamPauseTicks = 0;
        }
        return;
    }
swap:
    SwapStart(streamDisc, 1);
    goto clear;
past_end:
    COPY_ERROR(sameError, streamBadPosition);
    SysStopXA();
    goto clear;
start_watchdog:
    {
        register int32_t lo __asm__("$2");
        register int32_t hi __asm__("$3");
        register int32_t last __asm__("$4");
        register uint32_t deadline __asm__("$2") = VSync(-1) + 120;
        BIND1(deadline);
        streamSyncDeadline = deadline;
        __asm__ volatile ("" : : : "memory");
        lo = streamStartError.first;
        hi = streamStartError.second;
        last = streamStartError.last;
        __asm__ ("" : "=r"(lo), "=r"(hi), "=r"(last)
                  : "0"(lo), "1"(hi), "2"(last));
        *(uint32_t *)error = lo;
        *(uint16_t *)(error + 4) = hi;
        __asm__ volatile ("sb %1,%0" : "=m"(error[6]) : "r"(last));
    }
    return;

unpaused:
    streamPauseTicks = 0;
    if (!(uint8_t)active)
        return;
    error = cdError;
    sameError = error;
    do {
        if (gCurrentStreamReq) {
            register int32_t readStatus __asm__("$17") = CdReadSync(1, cdResult);
            register uint32_t position __asm__("$2");
            register uint32_t flags __asm__("$3");
            position = CdPosToInt(CdLastPos());
            flags = cdResult[0];
            __asm__ ("" : "=r"(position), "=r"(flags), "=r"(readStatus)
                      : "0"(position), "1"(flags), "2"(readStatus));
            streamCdPosition = position;
            __asm__ volatile ("" : : : "memory");
            if (flags & 16)
                goto swap;
            request = CURRENT_REQUEST;
            if (!request)
                goto clear;
            if (readStatus == 0) {
                register uint32_t sector __asm__("$3");
                register uint32_t cdPosition __asm__("$2");
                register int32_t stopRead __asm__("$4") = 9;
                __asm__ ("" : "=r"(stopRead) : "0"(stopRead) : "$17");
                sameError[0] = 0;
                cdControlWord(stopRead, 0);
                sector = request->sector;
                BIND1(sector);
                cdPosition = streamCdPosition;
                BIND1(cdPosition);
                if (cdPosition < sector)
                    goto past_end;
                if (sector == streamStartSector) {
                    if (request->dispatch)
                        ((void (*)(SfStreamRequestView *))(uintptr_t)request->dispatch)(request);
                    goto dispatch_complete;
                } else {
                    register int32_t clearedMarker __asm__("$2") = -1;
                    register SfAddress *removalQueue __asm__("$4") = &gStreamReqListPause;
                    register int32_t currentState __asm__("$3");
                    BIND1(clearedMarker);
                    BIND1(removalQueue);
                    request->kind = 0;
                    currentState = SYSTEM_STATE();
                    BIND1(currentState);
                    request->marker_1c = clearedMarker;
                    if (!currentState)
                        removalQueue = &gStreamReqListRun;
                    EGSListRemove(removalQueue, (SfListNode *)(uintptr_t)gCurrentStreamReq);
                    goto clear;
                }
dispatch_complete:
                {
                    EGSListRemove(SELECT_QUEUE, (SfListNode *)(uintptr_t)gCurrentStreamReq);
                    gCurrentStreamReq = 0;
                    request->marker_1c = -1;
                    request->kind = 0;
                }
            } else {
                if (readStatus < 0)
                    goto clear;
                if (request->kind)
                    continue;
                return;
            }
            if (gCurrentStreamReq && !CURRENT_REQUEST->kind)
                return;
        }
        if (SYSTEM_STATE() == 0) {
            if (gStreamReqListRun)
                goto start_next;
            return;
        } else if (!gStreamReqListPause)
            return;
start_next:
        if ((uint8_t)requestMode)
            return;
        {
            register int32_t syncStatus __asm__("$3") = CdSync(1, cdResult);
            BIND1(syncStatus);
            error[0] = 0;
            if (syncStatus == 0) {
                if (!streamSyncDeadline)
                    goto start_watchdog;
                if (VSync(-1) < streamSyncDeadline)
                    return;
                syncStatus = 5;
                BIND1(syncStatus);
            }
            if (syncStatus == 5) {
                COPY_ERROR(cdError, streamBadSync);
                CdControlF(9, 0);
            }
        }
        streamSyncDeadline = 0;
        if (!gCurrentStreamReq) {
            register SfAddress head __asm__("$2");
            if (SYSTEM_STATE() == 0)
                head = gStreamReqListRun;
            else
                head = gStreamReqListPause;
            __asm__ volatile ("nop" : : "r"(head));
            gCurrentStreamReq = head;
        }
        request = CURRENT_REQUEST;
        CdIntToPos(request->sector, cdLocation);
        CdControl(2, (const SfCdLocation *)cdLocation, 0);
        CdRead(request->sectors, (void *)(uintptr_t)request->destination, 128);
        {
            register uint32_t sector __asm__("$2") = request->sector;
            __asm__ volatile ("nop" : : "r"(sector));
            streamStartSector = sector;
        }
        if (!request->kind)
            active = 0;
    } while ((uint8_t)active);

#undef COPY_ERROR
#undef SELECT_QUEUE
#undef CURRENT_REQUEST
#undef BIND1
#undef SYSTEM_STATE
}

void iInterfaceDoScope(uint8_t *input)
{
    typedef struct {
        uint8_t pad000[524];
        uint32_t buttons;
        uint8_t pad210[8];
        int16_t objectIndex;
    } Player;
    typedef struct {
        uint8_t pad000[340];
        int32_t text;
        uint8_t hint;
    } Scope;
    extern uint8_t **objects __asm__("gGobjArray");
    extern uint8_t multiplayer __asm__("gMultiPlayerFlag");
    extern const char *scopeMessages[];
    extern int32_t scopeWindows[];
    extern int32_t sprintf(char *, const char *, ...);
    extern int32_t TextIsStringShowing(int32_t);
    extern int32_t TextReplaceString(int32_t, const char *);
    extern int32_t TextAddString(int32_t, const char *, int32_t, void *);
    extern void TextChangeStringDuration(int32_t, int32_t);
    extern int32_t iModifyTargetAnimateFactor(uint8_t *, int32_t);
    extern int32_t rsin(int32_t);
    extern int32_t rcos(int32_t);
    register uint8_t *hud __asm__("$16") = input;
    register Scope *scope __asm__("$17");
    register uint32_t buttons __asm__("$18");
    register int32_t direction __asm__("$19");
    register Player *player __asm__("$5");
    register uint8_t *object __asm__("$2");
    int32_t index;
    const char *message;
    char label[64];
    register int32_t factor __asm__("$18");

#define WORD_AT(base, off) (*(uint32_t *)((base) + (off)))
#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
#define BIND2(a, b) __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b))
/* The next projection starts while the prior corners are being packed. */
#define START_PRODUCT(a, b) \
    __asm__ volatile ("mult %0,%1" : : "r"(a), "r"(b) : "memory")
#define FINISH_PRODUCT(value) \
    __asm__ volatile ("mflo %0" : "=r"(value) : : "memory")
#define STEP_NONE() ((void)0)
#define WRITE_CORNER(base, off, value) (WORD_AT(base, off) = (value))
#define HOLD_CORNER(base, off, value) do { deferredCorner = (value); BIND1(deferredCorner); } while (0)
#define CORNERS(base, off, xCoord, yCoord, beginEarly, beginNext, finalCorner) do { \
        register int32_t px __asm__("$8") = (xCoord);         \
        register int32_t py __asm__("$7") = (yCoord);         \
        register uint32_t left __asm__("$3");                \
        register uint32_t right __asm__("$2");               \
        register uint32_t top __asm__("$5");                 \
        register uint32_t bottom __asm__("$4");              \
        register uint32_t topLeft __asm__("$2");             \
        register uint32_t topRight __asm__("$5");            \
        register uint32_t bottomRight __asm__("$2");         \
        beginEarly();                                        \
        left = (uint16_t)px;                                 \
        BIND1(left);                                         \
        top = (uint32_t)py << 16;                            \
        BIND1(top);                                          \
        topLeft = left | top;                                \
        BIND1(topLeft);                                      \
        beginNext();                                         \
        bottom = -py;                                        \
        BIND1(bottom);                                       \
        bottom <<= 16;                                       \
        left |= bottom;                                      \
        BIND1(left);                                         \
        WORD_AT((base), (off)) = topLeft;                    \
        right = (uint16_t)-px;                               \
        BIND1(right);                                        \
        topRight = right | top;                              \
        bottomRight = right | bottom;                        \
        BIND2(topRight, bottomRight);                       \
        WORD_AT((base), (off) + 24) = left;                   \
        WORD_AT((base), (off) + 48) = topRight;               \
        finalCorner((base), (off) + 72, bottomRight);         \
    } while (0)
/* The final corner is stored on both sides of the signed rounding branch. */
#define BIAS_AND_STORE(product, word)                        \
    __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\tsw %2,%1\n\t" \
                      "addiu %0,%0,4095\n1:\n\t.set\treorder" \
                      : "=r"(product), "=m"(word)           \
                      : "r"(deferredCorner), "0"(product) : "memory")
#define BIAS_AND_COPY(product, source)                       \
    __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\tmove %1,%3\n\t" \
                      "addiu %0,%0,4095\n1:\n\t.set\treorder" \
                      : "=r"(product), "=r"(heightCopy)     \
                      : "0"(product), "r"(source))
#define PROJECT(yLeft, yRight, prepare, arg) do {             \
        register int32_t xProduct __asm__("$6");              \
        register int32_t yProduct __asm__("$2");              \
        FINISH_PRODUCT(xProduct);                             \
        prepare(xProduct, arg);                               \
        START_PRODUCT(yLeft, yRight);                         \
        FINISH_PRODUCT(yProduct);                             \
        x = xProduct >> 12;                                   \
        if (yProduct < 0)                                     \
            yProduct += 4095;                                 \
        y = yProduct >> 12;                                   \
        BIND2(x, y);                                          \
    } while (0)

    __asm__ ("" : "=r"(hud) : "0"(hud));
    message = 0;
    __asm__ ("" : "=r"(message) : "0"(message) : "$17");
    player = *(Player **)(hud + 32);
    index = player->objectIndex;
    buttons = player->buttons;
    object = objects[index];
    __asm__ ("" : "=r"(hud), "=r"(object), "=r"(buttons)
                : "0"(hud), "1"(object), "2"(buttons));
    scope = (Scope *)(hud + 2600);
    if (index >= 0 && (object[38] == 2 || multiplayer)) {
        if (buttons & 1) {
            if (hud[2944] != 1) {
                hud[2944] = 1;
                message = scopeMessages[1];
            }
        } else if (buttons & 0x8000) {
            if (hud[2944] != 5) {
                hud[2944] = 5;
                message = scopeMessages[5];
            }
        } else if (buttons & 0x104) {
            if (hud[2944] != 3) {
                hud[2944] = 3;
                message = scopeMessages[4];
            }
        } else if (buttons & 0x6000) {
            if (hud[2944] != 2) {
                hud[2944] = 2;
                message = scopeMessages[2];
            }
        } else if (hud[2944] != 4) {
            hud[2944] = 4;
            message = scopeMessages[3];
        }
        direction = 1;
    } else {
        direction = -1;
    }

    __asm__ ("" : "=r"(scope) : "0"(scope));
    if (message) {
        sprintf(label, scopeMessages[0], message);
        if (TextIsStringShowing(scope->text))
            scope->text = TextReplaceString(scope->text, label);
        else
            scope->text = TextAddString(scopeWindows[WORD_AT(hud, 0)], label, 20, 0);
    } else if (TextIsStringShowing(scope->text)) {
        if (buttons)
            TextChangeStringDuration(scope->text, 20);
    } else {
        scope->text = -1;
        scope->hint = 0;
    }

    factor = WORD_AT(hud, 84);
    __asm__ ("" : "=r"(factor), "=r"(direction) : "0"(factor), "1"(direction));
    if (factor != iModifyTargetAnimateFactor(hud, direction)) {
        factor = WORD_AT(hud, 84);
        __asm__ ("" : "=r"(factor) : "0"(factor));
        if (factor >= 0) {
            register int32_t sine __asm__("$17") = rsin(512);
            register int32_t cosine __asm__("$9") = rcos(512);
            register int32_t angle __asm__("$19");
            register int32_t width __asm__("$4") = 7;
            register int32_t height __asm__("$10");
            register int32_t x __asm__("$8"), y __asm__("$7");
            register int32_t outerX __asm__("$8"), outerY __asm__("$7");
            register int32_t step __asm__("$8");
            register int32_t mode __asm__("$2");
            register int32_t divisor __asm__("$7");
            register int32_t numerator __asm__("$2");
            register uint8_t *corners __asm__("$20");
            register int32_t widthScale __asm__("$2"), heightScale __asm__("$3");
            register int32_t scaleTen __asm__("$7"), outerBase __asm__("$4");
            register int32_t widthCopy __asm__("$3"), heightCopy __asm__("$10");
            register uint32_t deferredCorner __asm__("$2");

            __asm__ ("" : "=r"(sine), "=r"(cosine), "=r"(width)
                        : "0"(sine), "1"(cosine), "2"(width));
            START_PRODUCT(cosine, width);
            angle = 512;
            corners = hud + 3272;
            BIND2(angle, corners);
            {
                register int32_t xProduct __asm__("$2");
                register int32_t yProduct __asm__("$3");
                FINISH_PRODUCT(xProduct);
                __asm__ volatile (".set\tnoreorder\n\tbgez %0,1f\n\taddiu %1,$0,6\n\t"
                                  "addiu %0,%0,4095\n1:\n\t.set\treorder"
                                  : "=r"(xProduct), "=r"(height) : "0"(xProduct));
                START_PRODUCT(sine, height);
                FINISH_PRODUCT(yProduct);
                x = xProduct >> 12;
                if (yProduct < 0)
                    yProduct += 4095;
                y = yProduct >> 12;
                BIND2(x, y);
            }
#define STEP_INNER() START_PRODUCT(sine, width)
            CORNERS(hud, 3288, x, y, STEP_NONE, STEP_INNER, HOLD_CORNER);
#undef STEP_INNER
            PROJECT(cosine, height, BIAS_AND_STORE, WORD_AT(hud, 3360));
            {
                register uint32_t left __asm__("$6") = (uint16_t)x;
                register uint32_t right __asm__("$5") = -x;
                register uint32_t top __asm__("$3"), bottom __asm__("$4");
                register uint32_t topLeft __asm__("$2");
                BIND2(left, right);
                __asm__ ("addiu %0,$0,4" : "=r"(mode));
                step = mode - factor;
                BIND1(step);
                top = (uint32_t)y << 16;
                bottom = -y;
                BIND2(top, bottom);
                __asm__ ("addiu %0,$0,4" : "=r"(divisor));
                topLeft = left | top;
                BIND1(topLeft);
                bottom <<= 16;
                left |= bottom;
                BIND1(left);
                right &= 65535;
                BIND1(right);
                top = right | top;
                right |= bottom;
                BIND2(top, right);
                WORD_AT(hud, 3384) = topLeft;
                WORD_AT(hud, 3408) = left;
                WORD_AT(hud, 3432) = top;
                WORD_AT(hud, 3456) = right;
                if (step < 4) {
                    numerator = (uint32_t)step << 9;
                    BIND1(numerator);
                    angle = numerator / divisor;
                }
            }
            sine = rsin(angle);
            cosine = rcos(angle);
            __asm__ ("" : "=r"(sine), "=r"(cosine) : "0"(sine), "1"(cosine));
            widthScale = factor << 3;
            BIND1(widthScale);
            if (widthScale < 0)
                widthScale += 3;
            scaleTen = 10;
            BIND1(scaleTen);
            START_PRODUCT(factor, scaleTen);
            widthScale >>= 2;
            outerBase = 20;
            BIND1(outerBase);
            FINISH_PRODUCT(heightScale);
            outerX = outerBase - widthScale;
            if (heightScale < 0)
                heightScale += 3;
            START_PRODUCT(cosine, outerX);
            widthScale = heightScale >> 2;
            BIND1(widthScale);
            outerY = outerBase - widthScale;
            __asm__ volatile ("move %0,%1" : "=r"(widthCopy) : "r"(outerX), "r"(outerY));
            PROJECT(sine, outerY, BIAS_AND_COPY, outerY);
#define STEP_OUTER() \
    __asm__ volatile ("mult %1,%2" : "=r"(px) : "r"(sine), "r"(widthCopy), "0"(px) : "memory")
            CORNERS(hud, 3292, x, y, STEP_OUTER, STEP_NONE, HOLD_CORNER);
#undef STEP_OUTER
            PROJECT(cosine, heightCopy, BIAS_AND_STORE, WORD_AT(hud, 3364));
            CORNERS(corners, 116, x, y, STEP_NONE, STEP_NONE, WRITE_CORNER);
        }
    }
#undef CORNERS
#undef PROJECT
#undef BIAS_AND_COPY
#undef BIAS_AND_STORE
#undef HOLD_CORNER
#undef WRITE_CORNER
#undef STEP_NONE
#undef FINISH_PRODUCT
#undef START_PRODUCT
#undef BIND2
#undef BIND1
#undef WORD_AT
}

void iPreinitializeMap(void)
{
    typedef struct {
        int32_t count;
        const uint32_t *markers;
        void (*position)(const int32_t *, int16_t *);
        int32_t (*selectMap)(void);
    } MenuMap;
    typedef struct {
        uint8_t pad_00[8];
        int16_t x, y;
        uint8_t pad_0c[32];
    } MapSprite;
    typedef struct {
        uint32_t link;
        int16_t priority;
        uint8_t pad_06[10];
        uint32_t points[4];
    } MapQuad;
    typedef struct {
        int32_t word[4];
    } MapPosition;
    extern int32_t mapTextLines[];
    extern int16_t mapLevel;
    extern const MenuMap mapTable[];
    extern uint8_t *mapPacketBase;
    extern uint32_t mapFlags, mapStreamingFlags, playerMapLocation;
    extern uint8_t *mapPlayer[];
    extern char mapPictureFormat[];
    extern int8_t mapPointerOffsets[][6];
    extern void menu_05598(int32_t);
    extern void loadMapPicture(int32_t) __asm__("MenuFunction_05500");
    extern void flushMapStream(int32_t) __asm__("FlushAllStreamRequests");
    extern uint32_t sf_func_801425F0(int32_t);
    extern void iDrawInstructions(int32_t, int32_t);
    extern void InterfacePlaceQuad(uint8_t *, uint8_t *, uint32_t, int32_t, int32_t);
    extern void TextSetStringIntensity(int32_t, int32_t, int32_t, int32_t);
    struct {
        char name[16];
        int16_t center[2];
        uint32_t pad_14;
        MapPosition position;
        int32_t pointer[6];
        uint8_t pad_40[8];
    } scratch;
    register uint8_t *camera __asm__("$21") = (uint8_t *)gTextCamera;
    register uint8_t *base __asm__("$19");
    register const MenuMap *map __asm__("$20");
    register int32_t i __asm__("$17");
    register int32_t selected __asm__("$16");
    register MapQuad *pointer __asm__("$18");
    register int32_t angle __asm__("$2");
    const int8_t *offsets;
    register int32_t *positionArg __asm__("$4");
    register int32_t drawArgument __asm__("$4");
    register int32_t instructionMode __asm__("$4");
    register int32_t pointerCount __asm__("$5");

    {
        register int32_t *line __asm__("$16");
        __asm__("" : "=r"(camera) : "0"(camera));
        i = 0;
        __asm__("" : "=r"(i) : "0"(i));
        line = mapTextLines;
        do {
            register int32_t lineId __asm__("$4") = *line;
            register int32_t red __asm__("$5");
            register int32_t green __asm__("$6");
            register int32_t blue __asm__("$7");
            red = 0;
            green = 0;
            blue = 0;
            __asm__("" : "=r"(lineId), "=r"(red), "=r"(green), "=r"(blue)
                    : "0"(lineId), "1"(red), "2"(green), "3"(blue));
            line++;
            i++;
            TextSetStringIntensity(lineId, red, green, blue);
        } while ((uint32_t)i < 6);
    }
    {
        register int32_t a __asm__("$4") = 0;
        register int32_t b __asm__("$5") = 0;
        InterfaceSetMode(a, b);
    }
    {
        register int32_t level __asm__("$2") = mapLevel;
        register const MenuMap *table __asm__("$3");
        register int32_t offset __asm__("$2");
        __asm__("" : "=r"(level) : "0"(level));
        table = mapTable;
        __asm__("" : "=r"(level), "=r"(table) : "0"(level), "1"(table));
        offset = level * sizeof(*map);
        map = (const MenuMap *)(offset + (uintptr_t)table);
    }
    if (map->position) {
        if (map->selectMap)
            selected = map->selectMap();
        else
            selected = 1;
    } else {
        selected = 0;
    }

    base = mapPacketBase;
    drawArgument = -1;
    if (mapFlags & 0x80)
        goto draw_loaded_map;
    {
        register uint32_t spriteOffset __asm__("$2") = 0x1dbbc;
        register MapSprite *sprite __asm__("$3");
        __asm__("" : "=r"(spriteOffset) : "0"(spriteOffset));
        i = 0;
        __asm__("" : "=r"(i) : "0"(i));
        sprite = (MapSprite *)(base + spriteOffset);
        __asm__("" : "=r"(sprite), "=r"(i) : "0"(sprite), "1"(i));
        do {
            sprite->y = 0;
            sprite->x = 0;
            sprite++;
        } while (++i < 2);
        flushMapStream(drawArgument);
        sprintf(scratch.name, mapPictureFormat, selected);
        {
            register int32_t result __asm__("$2") =
                StreamHogBlock(scratch.name, (SfAddress)(uintptr_t)(base + 0x6bbc),
                               0x17000, 0, (SfAddress)(uintptr_t)menu_05598);
            drawArgument = 0;
            if (result)
                goto draw_loaded_map;
            mapStreamingFlags |= 0x80;
            positionArg = scratch.position.word;
            goto draw_pointer;
        }
    }
draw_loaded_map:
    loadMapPicture(drawArgument);
    positionArg = scratch.position.word;

draw_pointer:
    {
        register uint8_t *player __asm__("$16");
        register MapPosition *position __asm__("$2");
        register void (*transform)(const int32_t *, int16_t *) __asm__("$3");
        register uint32_t mask __asm__("$4");
        register volatile uint32_t *playerLocation __asm__("$5");
        register int32_t x __asm__("$7"), y __asm__("$6");
        register int32_t first __asm__("$6"), second __asm__("$7");
        register int32_t third __asm__("$8"), fourth __asm__("$9");
        __asm__("" : "=r"(positionArg) : "0"(positionArg), "m"(scratch.pad_40[7]));
        player = mapPlayer[0];
        position = *(MapPosition *volatile *)(player + 12);
        transform = ((const volatile MenuMap *)map)->position;
        __asm__("" : "=r"(position), "=r"(transform) : "0"(position), "1"(transform), "r"(player));
        first = position->word[0];
        second = position->word[1];
        third = position->word[2];
        fourth = position->word[3];
        __asm__("" : "=r"(first), "=r"(second), "=r"(third), "=r"(fourth)
                : "0"(first), "1"(second), "2"(third), "3"(fourth));
        scratch.position.word[0] = first;
        scratch.position.word[1] = second;
        scratch.position.word[2] = third;
        scratch.position.word[3] = fourth;
        __asm__("" : : "m"(scratch.position) : "$5");
        transform(positionArg, scratch.center);
        mask = ~0x00c00000u;
        playerLocation = &playerMapLocation;
        __asm__("" : "=r"(mask), "=r"(playerLocation) : "0"(mask), "1"(playerLocation));
        {
            register uint32_t location __asm__("$2") = *playerLocation;
            x = scratch.center[0];
            __asm__("" : "=r"(location), "=r"(x) : "0"(location), "1"(x));
            location &= mask;
            *(uint32_t *)playerLocation = location;
            if (x > 0) {
                __asm__("" : "=r"(location) : "0"(location));
                *playerLocation = (location & mask) | 0x00800000;
            }
        }
        y = scratch.center[1];
        if (y < 0) {
            register uint32_t location __asm__("$2") = *playerLocation;
            register uint32_t flags __asm__("$3");
            register uint32_t encoded __asm__("$2");
            __asm__("" : "=r"(location) : "0"(location));
            flags = location & mask;
            __asm__("" : "=r"(flags) : "0"(flags));
            encoded = location << 8;
            __asm__("" : "=r"(encoded) : "0"(encoded));
            encoded >>= 30;
            *playerLocation = flags | ((encoded | 1) << 22);
        }
        {
            register uint32_t location __asm__("$3") = *playerLocation;
            register uint32_t verticalMask __asm__("$4") = ~0x003fc000u;
            register uint32_t field __asm__("$2");
            __asm__("" : "=r"(location), "=r"(verticalMask) : "0"(location), "1"(verticalMask));
            location &= ~0x00003ff0u;
            __asm__("" : "=r"(location) : "0"(location));
            field = (x & 1023) << 4;
            location |= field;
            location &= verticalMask;
            __asm__("" : "=r"(location) : "0"(location));
            field = (y & 255) << 14;
            location |= field;
            *playerLocation = location;
        }
        {
            uint8_t *frame = *(uint8_t **)(*(uint8_t **)(player + 8) + 12);
            register int32_t horizontal __asm__("$5") = *(int16_t *)(frame + 4);
            register int32_t vertical __asm__("$4");
            __asm__("" : "=r"(horizontal) : "0"(horizontal));
            scratch.position.word[0] = horizontal;
            vertical = -*(int16_t *)(frame + 16);
            __asm__("" : "=r"(vertical) : "0"(vertical));
            scratch.position.word[1] = vertical;
            angle = ratan2(vertical, horizontal);
            __asm__("" : "=r"(angle) : "0"(angle));
            angle += 256;
        }
    }
    pointerCount = 0;
    if (angle < 0) {
        angle += 4096;
        if (angle < 0)
            angle += 511;
    }
    {
        register const int8_t (*table)[6] __asm__("$4");
        register int32_t index __asm__("$2");
        register int32_t tableOffset __asm__("$3");
        __asm__("" : "=r"(angle) : "0"(angle));
        index = angle >> 9;
        __asm__("" : "=r"(index) : "0"(index));
        table = mapPointerOffsets;
        __asm__("" : "=r"(table) : "0"(table));
        tableOffset = index * sizeof(*table);
        tableOffset += (uintptr_t)table;
        offsets = (const int8_t *)(uintptr_t)tableOffset;
    }
    {
        typedef struct { uint8_t pad[40]; int32_t xy; } PointerField;
        register const int8_t *offset __asm__("$3") = offsets;
        register uint8_t *xy __asm__("$4") = (uint8_t *)&scratch;
        __asm__("" : "=r"(offset), "=r"(xy), "=r"(pointerCount)
                : "0"(offset), "1"(xy), "2"(pointerCount));
        do {
            ((PointerField *)xy)->xy = *offset++;
            xy += 4;
        } while (++pointerCount < 6);
    }

    {
        register uint32_t quadOffset __asm__("$2") = 0x1ded4;
        __asm__("" : "=r"(quadOffset) : "0"(quadOffset));
        pointer = (MapQuad *)(base + quadOffset);
    }
    EGSDisplayBuildPoly4F((uint8_t *)pointer, 0x005cffff, 0, 0, 0, 0);
    EGSDisplayBuildPoly4F((uint8_t *)(pointer + 1), 0, 0, 0, 0, 0);
    ((MapQuad *)(base + 0x1ded4))->priority = 1;
    ((MapQuad *)(base + 0x1def4))->priority = 2;
    {
        register uint8_t *view __asm__("$17") = (uint8_t *)&scratch;
        register MapQuad *quad __asm__("$16");
        __asm__("" : "=r"(view) : "0"(view));
        quad = pointer;
        __asm__("" : "=r"(view), "=r"(quad) : "0"(view), "1"(quad));
        do {
            typedef struct { uint8_t pad[40]; int32_t xy; } PointerField;
            register int32_t j __asm__("$6") = 0;
            register uint8_t *field __asm__("$5") = view;
#define MAP_XY(x, y) (((uint32_t)(x) & 0xffff) | ((uint32_t)(y) << 16))
            quad->points[0] = MAP_XY(scratch.center[0] + scratch.pointer[2],
                                    scratch.center[1] + scratch.pointer[3]);
            quad->points[1] = MAP_XY(scratch.center[0] + scratch.pointer[0],
                                    scratch.center[1] + scratch.pointer[1]);
            quad->points[2] = MAP_XY((uint16_t)scratch.center[0], (uint16_t)scratch.center[1]);
            quad->points[3] = MAP_XY(scratch.center[0] + scratch.pointer[4],
                                    scratch.center[1] + scratch.pointer[5]);
            __asm__("" : "=r"(field), "=r"(j) : "0"(field), "1"(j));
            do {
                register int32_t val __asm__("$2") = ((PointerField *)field)->xy;
                __asm__("" : "=r"(val) : "0"(val));
                if (val > 0)
                    ((PointerField *)field)->xy = val + 1;
                else if (val < 0)
                    ((PointerField *)field)->xy = val - 1;
                field += 4;
            } while (++j < 6);
            if (!quad->link)
                EGSDisplayAddPoly(camera, (uint8_t *)quad);
        } while ((int32_t)(uintptr_t)++quad < (int32_t)(uintptr_t)(pointer + 2));
    }

    {
        register int32_t group __asm__("$22");
        register uint32_t lineOffset __asm__("$18");
        i = 0;
        __asm__("" : "=r"(i) : "0"(i));
        group = 3;
        __asm__("" : "=r"(group) : "0"(group));
        lineOffset = 0x6b88;
        __asm__("" : "=r"(group), "=r"(lineOffset) : "0"(group), "1"(lineOffset));
        do {
            register uint8_t *line __asm__("$16") = base + lineOffset;
            EGSDisplayBuildLineF(line, 0x00f0b4b4, 0x04000400, 0x04000400);
            EGSDisplayAddPoly(camera, line);
            *(int16_t *)(line + 4) = group;
            lineOffset += 24;
        } while (++i < 2);
    }

    {
        register uint32_t visible __asm__("$23");
        register uint32_t visibilityResult __asm__("$2");
        register int32_t outline __asm__("$22");
        register int32_t count __asm__("$16") = map->count;
        instructionMode = 9;
        if (count <= 0)
            goto draw_instructions;
        i = 0;
        visibilityResult = sf_func_801425F0(instructionMode);
        __asm__("" : "=r"(count) : "0"(count), "r"(visibilityResult));
        visible = visibilityResult;
        if (count > 0) {
            outline = 2;
            __asm__("" : "=r"(outline), "=r"(visible), "=r"(i)
                    : "0"(outline), "1"(visible), "2"(i));
            do {
                register const uint32_t *markers __asm__("$2") = map->markers;
                register uint32_t markerOffset __asm__("$3");
                register uint32_t marker __asm__("$16"), packed __asm__("$16");
                register uint32_t quadIndex __asm__("$2");
                register uint32_t quadBase __asm__("$3");
                MapQuad *quad;
                __asm__("" : "=r"(markers) : "0"(markers));
                markerOffset = i * 4;
                marker = *(const uint32_t *)((const uint8_t *)markers + markerOffset);
                if (!(((int32_t)visible >> (marker & 15)) & 1))
                    goto next_marker;
                quadBase = 0x1df14;
                __asm__("" : "=r"(quadBase) : "0"(quadBase));
                quadIndex = (i << 6) + quadBase;
                quad = (MapQuad *)(base + quadIndex);
                EGSDisplayBuildPoly4F((uint8_t *)quad, 0x00c08000, 0, 0, 0, 0);
                EGSDisplayBuildPoly4F((uint8_t *)(quad + 1), 0, 0, 0, 0, 0);
                quad[1].priority = outline;
                if ((marker & 0x003ffff0) == 0x001509c0)
                    goto default_pos;
                {
                    register int32_t x __asm__("$3"), y __asm__("$2");
                    x = (int32_t)(marker << 18) >> 22;
                    x &= 65535;
                    __asm__("" : "=r"(x) : "0"(x));
                    y = (int32_t)(marker << 10) >> 24;
                    y = (uint32_t)y << 16;
                    packed = (uint32_t)x | (uint32_t)y;
                }
                goto draw_marker;
default_pos:
                packed = 0x04000400;
draw_marker:
                InterfacePlaceQuad((uint8_t *)quad, camera, packed, 1, 1);
                InterfacePlaceQuad((uint8_t *)(quad + 1), camera, packed, 2, outline);
next_marker:
                i++;
            } while (i < map->count);
        }
        __asm__ volatile("" : : "r"(visible));
        instructionMode = 9;
    }
#undef MAP_XY
draw_instructions:
    __asm__("" : "=r"(instructionMode) : "0"(instructionMode));
    iDrawInstructions(instructionMode, 10);
}

void iFlashMapMarkers(void)
{
    struct MapList { int32_t count; uint32_t *items; int32_t pad[2]; };
    extern struct MapList MenuMapLists_80142280[];
    extern uint8_t *MenuGlobal_80114920;
    extern int16_t MenuShort_8012B02C;
    extern int32_t mCurItem;
    extern volatile uint32_t MapMarkerTick_8011F668;
    extern void MenuCallee_80057A98(uint8_t *, int32_t, uint32_t, int32_t, int32_t);
    struct {
        uint32_t colorA;
        uint32_t colorB;
        uint32_t unused[2];
        uint32_t color;
        uint32_t padding;
    } scratch;
    uint8_t *quad = MenuGlobal_80114920 + 0x1ded4;
    uint32_t *entry;

#define BLEND_MAP_COLOR(sine) do { \
    register int32_t weight __asm__("$7") = ((sine) + 0x1000) >> 5; \
    register int32_t scale __asm__("$2") = 0x100; \
    register int32_t other __asm__("$9"); \
    register uint8_t *colorPtr __asm__("$2"); \
    register uint8_t *out __asm__("$3"); \
    register const uint8_t *right __asm__("$6"); \
    register const uint8_t *left __asm__("$5"); \
    register uint8_t *end __asm__("$8"); \
    __asm__ ("" : "=r"(scale) : "0"(scale)); \
    other = scale - weight; \
    __asm__ ("" : "=r"(weight), "=r"(other) : "0"(weight), "1"(other)); \
    colorPtr = (uint8_t *)&scratch.color; \
    __asm__ ("" : "=r"(colorPtr) : "0"(colorPtr)); \
    out = colorPtr; \
    __asm__ ("" : "=r"(out) : "0"(out)); \
    right = (const uint8_t *)&scratch.colorB; \
    left = (const uint8_t *)&scratch.colorA; \
    end = (uint8_t *)&scratch.color + 3; \
    __asm__ ("" : "=r"(out), "=r"(right), "=r"(left), "=r"(end) \
                : "0"(out), "1"(right), "2"(left), "3"(end)); \
    *((volatile uint8_t *)&scratch.color + 3) = 0; \
    do { \
        register int32_t channel __asm__("$2") = *(const volatile uint8_t *)left; \
        register int32_t product __asm__("$4"); \
        register int32_t otherProduct __asm__("$11"); \
        register int32_t blended __asm__("$2"); \
        __asm__ ("" : "=r"(channel) : "0"(channel)); \
        product = weight * channel; \
        __asm__ ("" : "=r"(product), "=r"(right) : "0"(product), "1"(right) : "memory"); \
        channel = *(const volatile uint8_t *)right; \
        __asm__ ("" : "=r"(channel) : "0"(channel)); \
        otherProduct = other * channel; \
        ++left; \
        blended = (product + otherProduct) >> 8; \
        __asm__ ("" : "=r"(blended) : "0"(blended), "r"(product)); \
        *out++ = (uint8_t)blended; \
        __asm__ ("" : "=r"(right) : "0"(right) : "memory"); \
        ++right; \
    } while ((int32_t)out < (int32_t)end); \
} while (0)

    if (mCurItem >= 0) {
        register uint32_t tick __asm__("$4");
        register int32_t item __asm__("$6");
        register uint32_t opcode __asm__("$3");
        register uint32_t entryMask __asm__("$5");
        scratch.colorA = 0x00a4a45c;
        tick = MapMarkerTick_8011F668;
        scratch.colorB = 0x00c05c00;
        BLEND_MAP_COLOR(rsin((int32_t)(tick << 8)));
        entryMask = 0x3ffff0;
        __asm__ ("" : "=r"(entryMask) : "0"(entryMask));
        opcode = 0x28000000;
        __asm__ ("" : "=r"(opcode) : "0"(opcode) : "memory");
        *(uint32_t *)(quad + 12) = scratch.color | opcode;
        item = mCurItem;
        entry = &MenuMapLists_80142280[MenuShort_8012B02C].items[item];
        if ((*entry & entryMask) != 0x1509c0) {
            register int32_t markerBase __asm__("$5") = 0x1df14;
            register int32_t quadOffset __asm__("$2");
            register uint32_t angle __asm__("$4");
            register uint8_t *heap __asm__("$3");
            register uint32_t rgb __asm__("$2");
            __asm__ ("" : "=r"(markerBase) : "0"(markerBase));
            rgb = 0x005c5cff;
            __asm__ ("" : "=r"(rgb) : "0"(rgb));
            scratch.colorA = rgb;
            rgb = 0x0000ffff;
            __asm__ ("" : "=r"(rgb) : "0"(rgb) : "memory");
            scratch.colorB = rgb;
            __asm__ ("" : "=r"(item) : "0"(item) : "memory");
            quadOffset = item * 64 + markerBase;
            __asm__ ("" : "=r"(quadOffset) : "0"(quadOffset));
            angle = MapMarkerTick_8011F668;
            heap = MenuGlobal_80114920;
            angle <<= 8;
            __asm__ ("" : "=r"(angle), "=r"(heap) : "0"(angle), "1"(heap));
            quad = heap + quadOffset;
            BLEND_MAP_COLOR(rsin((int32_t)angle));
            *(uint32_t *)(quad + 12) = scratch.color | 0x28000000;
            if (*(uint32_t *)quad != 0) {
                register uint32_t ticks __asm__("$3") = MapMarkerTick_8011F668;
                register uint32_t encoded __asm__("$2") = *(volatile uint32_t *)entry;
                register int32_t frame __asm__("$7") = (ticks >> 1) & 3;
                register uint32_t x __asm__("$3");
                register uint32_t position __asm__("$6");
                __asm__ ("" : "=r"(encoded), "=r"(frame) : "0"(encoded), "1"(frame));
                x = (uint16_t)((int32_t)(encoded << 18) >> 22);
                __asm__ ("" : "=r"(x) : "0"(x));
                position = x | ((uint32_t)((int32_t)(encoded << 10) >> 24) << 16);
                __asm__ ("" : "=r"(position) : "0"(position));
                if (frame >= 2) {
                    frame = 5 - frame;
                } else {
                    ++frame;
                }
                __asm__ ("" : "=r"(frame) : "0"(frame));
                MenuCallee_80057A98(quad, 0, position, frame, frame);
            }
        }
    } else {
        register uint32_t tick __asm__("$4") = MapMarkerTick_8011F668;
        scratch.colorA = 0x005cffff;
        scratch.colorB = 0x00005cff;
        BLEND_MAP_COLOR(rsin((int32_t)(tick << 8)));
        *(uint32_t *)(quad + 12) = scratch.color | 0x28000000;
    }
#undef BLEND_MAP_COLOR
}
