#include "sf/recovered.h"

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
