#include "sf/recovered.h"

/* main: SYPHON.MAP name (gcc emits the SDK __main call itself). Clears the cheat-available flag, resets gMpGameInfo (two 68-byte player
 * records: default 5-byte name, three option bits set, value 100), sets up the callbacks and NTSC video, marks no disc
 * as current and enters MainLoop. AUTHORED names (no MAP symbol): sf_main_cheat_available_8011f654 (called
 * gCheatAvailableFlag by the overlay work), sf_main_default_player_name_8011ee74; record field names are guesses. */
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
    EGSDeviceSetVideoType(0);
    gCurrentDisc_a[0] = -1;
    MainLoop();
    return 0;
}

/* MainLoop (SF2 0x80029700, 2,384 B + .rdata 0x80108AA0, 80 B: the demo path format string and the 14-entry
 * gSystemState jump table). SYPHON.MAP name (prototype 0x800296F4, 2,168 B). Port of SF3's MainLoop (D:/Claude/SF3 claude-main
 * src/recovered/main_loop.c, itself guided by SF1's MainLoop) cut back to SF2: halt state 5 only pushes state 4, case 0/5
 * starts the disc swap with 'level 8..22 except 21', case 4 and case 7 call one overlay entry each, player 2 is gPlayerInfo[1].
 * gSystemState/gSystemTick are read through sized scalar aliases of the same symbols (the shared header declares them as arrays,
 * whose addresses gcc would hoist into a register); SysGetMovieStatus/SysIsPaused are declared with their uint8_t returns.
 * ORIGINAL INLINE ASM: retail 0x800298E4 is a lone 'break 0' executed when the four debug buttons are held; C cannot emit it,
 * so it is written as inline asm (same treatment as AllocateFromTerrainCache's 'break 255', INLINE-ASM-FUNCTIONS.txt).
 * Nothing else is asm; no register hints, no barriers, no volatile. */

/* MainLoop: system frame loop */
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
        }
        SysReallyHalt();
    }
}

void SYSGameInit(void)
{
    sf_move_request_count_halfword = 0;
    sf_previous_move_request_halfword = 0;
}

/* Adapted from the SF1 project's MIT-licensed upstream-reuse C. */
int32_t GameSysIsTime(uint32_t start, uint32_t duration)
{
    return gExeTick - start >= duration;
}

void GameSysTableHook(void)
{
    sf2_game_sys_table_slot = (SfAddress)(uintptr_t)gameSysTable;
    __asm__ volatile ("" : : : "memory");
}

void GameSysUpdate(void)
{
    extern void TerrainUpdateActivation(int);
    extern void TerrainGetCollisionSector(int);
    extern struct { uint8_t *gobj; uint8_t unknown_04[0xdc]; int *sector; uint8_t unknown_e4[0x478]; } gPlayerInfo[];
    SF_SCRATCHPAD_CALL(TerrainUpdateActivation(0));
    if (gMultiPlayerFlag)
        TerrainGetCollisionSector(*gPlayerInfo[1].sector);
    CheckStreamRequests(0);
    SysPostMessage(15, 0, 0xfffe, 0xfffe, 0, 0, 0, 0);
}

/* GameSysLevelStop: SYPHON.MAP name (adapted from SF3's match). Clears gContinueLevel, hides the interfaces, stops songs
 * and sound, stops the level display (and in level 14 clears camera 3's bit 0), clears the display, flushes the running
 * stream requests, zeroes both 1372-byte gPlayerInfo records and resets the interfaces. */
void GameSysLevelStop(void)
{
    typedef struct { uint8_t pad0[6]; uint16_t flags; uint8_t pad8[472]; } EGSCamera;
    extern uint8_t gPlayerInfo[];
    extern uint8_t *gInterface[];
    extern int16_t gSysInfo[];
    extern EGSCamera gCameraArray_v[] __asm__("gCameraArray");
    extern EGSCamera gCameraArray_w[] __asm__("gCameraArray+0");
    extern void EGSDisplayStopLevel(void);
    extern void *memset(void *, int, unsigned int);

    gContinueLevel[0] = 0;
    InterfaceForceOff(0, 0);
    SysStopAllSongs();
    SysStopSound();
    EGSDisplayStopLevel();
    if (gSysInfo[0] == 14)
        gCameraArray_w[3].flags = gCameraArray_v[3].flags & ~1;
    EGSDisplayClear();
    FlushStreamReqList(&gStreamReqListRun);
    memset(gPlayerInfo, 0, 2744);
    if (gInterface[0] != 0) {
        *(int32_t *)(gInterface[0] + 32) = 0;
    }
    gInterface[1] = 0;
}

void GameSysEOL(void)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern short gSysInfo[];
    extern int gPlayerHitpoints;
    extern int gPlayerArmor;
    extern int gCheatInfo;
    extern void SaveEOL(void);
    extern void GameSysLevelStop(void);
    short *info;
    EGSDeviceControllerVibrate(2, 0, 0, 0);
    EGSDeviceControllerVibrate(2, 4, 0, 0);
    TextInitialize(0);
    info = gSysInfo;
    if (info[0] < 20) {
        if (*(short *)(*(uint8_t **)(gPlayerInfo[0].gobj + 24) + 8) <= 0) {
            *(short *)(*(uint8_t **)(gPlayerInfo[0].gobj + 24) + 8) = gPlayerHitpoints;
            *(short *)(*(uint8_t **)(gPlayerInfo[0].gobj + 24) + 6) = gPlayerArmor;
        }
        SaveEOL();
        GameSysLevelStop();
        info[0]++;
        SysSaveScreen(1);
    } else {
        SaveEOL();
        GameSysLevelStop();
        SysHalt(5);
        gCheatInfo |= 0xb;
    }
}

void GameSysFrameInit(void)
{
}

void GameSysRequestMove(int request)
{
    extern short gMoveRequestCount;
    extern int gMoveRequests[];
    short count = gMoveRequestCount;
    if (count < 30) {
        gMoveRequestCount = count + 1;
        gMoveRequests[count] = request;
    }
}

/* Claude MAIN matcher round 9: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* GameSysMoveOther: applies a gobj's pending move (movement info +324): offsets the frame position by it (the frame stores Y negated) through EGSFrameSetPosition, writes the new position into the current and previous position slots (+0, +64) and the delta scaled to 20.12 into the four velocity slots, refreshes the frame hierarchy when the frame has one and clears the pending move. The negation of Y precedes the X/Y/Z additions, which sets the retail register choice */
void GameSysMoveOther(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } Vec;
    extern void EGSFrameUpdateHierarchy(void *frame);
    uint8_t *mi = *(uint8_t **)(gobj + 12);
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);
    Vec delta;
    Vec pos;
    Vec vel;

    if (mi == 0)
        return;
    delta = *(Vec *)(mi + 324);
    if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
        pos.vx = *(int32_t *)(frame + 20);
        pos.vy = *(int32_t *)(frame + 24);
        pos.vz = *(int32_t *)(frame + 28);
        pos.vy = -pos.vy;
        pos.vx += delta.vx;
        pos.vy += delta.vy;
        pos.vz += delta.vz;
        EGSFrameSetPosition((SfFrame *)frame, 0, (void *)&pos);
    }
    vel.vx = delta.vx << 12;
    vel.vy = delta.vy << 12;
    vel.vz = delta.vz << 12;
    if (delta.vx != 0 || delta.vy != 0 || delta.vz != 0) {
        *(Vec *)(mi + 0) = pos;
        *(Vec *)(mi + 64) = pos;
    }
    *(Vec *)(mi + 16) = vel;
    *(Vec *)(mi + 80) = vel;
    *(Vec *)(mi + 32) = vel;
    *(Vec *)(mi + 96) = vel;
    if (*(int32_t *)(frame + 32) != 0)
        EGSFrameUpdateHierarchy(frame);
    *(int32_t *)(mi + 324) = 0;
    *(int32_t *)(mi + 328) = 0;
    *(int32_t *)(mi + 332) = 0;
}

void GameSysProcessMoveRequests(void)
{
    struct v4 { int32_t v[4]; };
    extern int16_t gPrevMoveRequestCount;
    extern int16_t gMoveRequestCount;
    extern uint8_t *gPrevMoveRequests[];
    extern uint8_t *gMoveRequests[];
    extern struct v4 sf_game_sys_zero_vector_8010910c;
    extern void GameSysMoveOther(uint8_t *gobj);
    int16_t i;

    for (i = 0; i < gPrevMoveRequestCount; i++) {
        uint8_t *gobj = gPrevMoveRequests[i];
        uint8_t *move = *(uint8_t **)(gobj + 12);
        int j;
        for (j = 0; j < gMoveRequestCount; j++) {
            if (gobj == gMoveRequests[j]) {
                move = 0;
                break;
            }
        }
        if (move != 0) {
            struct v4 zero = sf_game_sys_zero_vector_8010910c;
            *(struct v4 *)(move + 16) = zero;
            *(struct v4 *)(move + 80) = zero;
            *(struct v4 *)(move + 32) = zero;
            *(struct v4 *)(move + 96) = zero;
        }
    }
    for (i = 0; i < gMoveRequestCount; i++) {
        GameSysMoveOther(gMoveRequests[i]);
    }
}

void GameSysClearMoveRequests(void)
{
    extern short gMoveRequestCount;
    extern short gPrevMoveRequestCount;
    extern int gMoveRequests[];
    extern int gPrevMoveRequests[];
    short i;
    short count = gMoveRequestCount;
    for (i = 0; i < count; i++)
        gPrevMoveRequests[i] = gMoveRequests[i];
    gPrevMoveRequestCount = gMoveRequestCount;
    gMoveRequestCount = 0;
}

/* GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX and ..._FOR_GOBJ_WITH_MOVE_INFO: SYPHON.MAP names (SF2
 * 0x8002CB5C / 0x8002CC94; SF3 drops SF2's EGSDebugAssert calls). Re-create a frame linked under 'parent' while keeping
 * the old frame's matrix with the Y axis flipped (odd matrix elements and translation Y negated), then update the
 * hierarchy. The gobj variant works on the move info's frame (+12) and re-attaches the gobj to its parent frame. */
void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress *frame, SfAddress parent)
{
    typedef struct { int16_t m[9]; int16_t pad; int32_t t[3]; } SfFrameMatrix;
    extern void EGSFrameCreateWithNode(SfAddress *frame, SfAddress parent);
    extern void EGSFrameSetMatrix(SfAddress frame, int32_t mode, SfFrameMatrix *matrix);
    extern void EGSFrameUpdateHierarchy(SfAddress frame);
    extern void MovementGobjAttachToParentFrame(uint8_t *gobj, SfAddress parent);
    SfFrameMatrix m;
    SfFrameMatrix *src;

    if (frame != 0 && (src = (SfFrameMatrix *)*frame) != 0) {
        m.m[0] = src->m[0];
        m.m[1] = -src->m[1];
        m.m[2] = src->m[2];
        m.m[3] = -src->m[3];
        m.m[4] = src->m[4];
        m.m[5] = -src->m[5];
        m.m[6] = src->m[6];
        m.m[7] = -src->m[7];
        m.m[8] = src->m[8];
        m.t[0] = src->t[0];
        m.t[1] = -src->t[1];
        m.t[2] = src->t[2];
        EGSFrameCreateWithNode(frame, parent);
        EGSFrameSetMatrix(*frame, 0, &m);
        EGSFrameUpdateHierarchy(*frame);
    }
}

/* GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX and ..._FOR_GOBJ_WITH_MOVE_INFO: SYPHON.MAP names (SF2
 * 0x8002CB5C / 0x8002CC94; SF3 drops SF2's EGSDebugAssert calls). Re-create a frame linked under 'parent' while keeping
 * the old frame's matrix with the Y axis flipped (odd matrix elements and translation Y negated), then update the
 * hierarchy. The gobj variant works on the move info's frame (+12) and re-attaches the gobj to its parent frame. */
void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX__FOR_GOBJ_WITH_MOVE_INFO(uint8_t *gobj, SfAddress parent)
{
    typedef struct { int16_t m[9]; int16_t pad; int32_t t[3]; } SfFrameMatrix;
    extern void EGSFrameCreateWithNode(SfAddress *frame, SfAddress parent);
    extern void EGSFrameSetMatrix(SfAddress frame, int32_t mode, SfFrameMatrix *matrix);
    extern void EGSFrameUpdateHierarchy(SfAddress frame);
    extern void MovementGobjAttachToParentFrame(uint8_t *gobj, SfAddress parent);
    SfFrameMatrix m;
    SfFrameMatrix *src;
    uint8_t *move = *(uint8_t **)(gobj + 8);
    SfAddress *frame = (SfAddress *)(move + 12);

    if ((src = (SfFrameMatrix *)*frame) != 0) {
        m.m[0] = src->m[0];
        m.m[1] = -src->m[1];
        m.m[2] = src->m[2];
        m.m[3] = -src->m[3];
        m.m[4] = src->m[4];
        m.m[5] = -src->m[5];
        m.m[6] = src->m[6];
        m.m[7] = -src->m[7];
        m.m[8] = src->m[8];
        m.t[0] = src->t[0];
        m.t[1] = -src->t[1];
        m.t[2] = src->t[2];
        EGSFrameCreateWithNode(frame, 0);
        EGSFrameSetMatrix(*frame, 0, &m);
        MovementGobjAttachToParentFrame(gobj, parent);
        EGSFrameUpdateHierarchy(*frame);
    }
}

int32_t GameVelocityToMilesPerHour(int32_t value)
{
    return ((value / 4096) * 72000) / 168960;
}

int32_t GetHighestSetState(const uint8_t *flags, int32_t count)
{
    int32_t index = count - 1;
    while (index >= 0) {
        uint32_t address = (uint32_t)(uintptr_t)flags;
        int32_t bit = index;
        int32_t word_index;
        int32_t bit_index;
        if (address & 3u) {
            bit += (address & 3u) << 3;
            address &= ~3u;
        }
        word_index = bit >> 5;
        bit_index = bit & 31;
        if (((const uint32_t *)(uintptr_t)address)[word_index] &
            (1 << bit_index))
            return index;
        --index;
    }
    return -1;
}

int SetOrClearState(uint32_t *states, int count, int index, unsigned char set, int *highest)
{
#define BIT_ARRAY_SET(ptr, idx) ({ \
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
        bits_[word_] |= mask_; \
    })


#define BIT_ARRAY_CLEAR(ptr, idx) ({ \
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
        bits_[word_] &= ~mask_; \
    })


    int before = GetHighestSetState((const uint8_t *)states, count);

    if (set) {
        BIT_ARRAY_SET(states, index);
    } else {
        BIT_ARRAY_CLEAR(states, index);
    }
    *highest = GetHighestSetState((const uint8_t *)states, count);
    return *highest != before;
}
