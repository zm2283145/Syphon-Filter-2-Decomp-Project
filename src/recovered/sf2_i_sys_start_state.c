#include "sf/recovered.h"

#include "sf/recovered.h"

/* iSysStartState: SYPHON.MAP name. Enters a new system state: 0 resumes play (sound, terrain stream, infrared and
 * camera-3 flags), 3 pauses the terrain stream, 4 returns to the title (unloads the level and loads TITLE.OVL),
 * 7 stalls into the pause menu, 11/12 play the level's intro or outro movie. Leaving state 7 in multiplayer marks
 * player 2's camera for refresh. */
void iSysStartState(uint32_t state, uint32_t pushing)
{
    typedef struct {
        uint8_t id;
        uint8_t flag;
        uint8_t mode;
        uint8_t pad;
        int16_t width;
        int16_t height;
        int16_t x;
        int16_t y;
        int32_t reserved[3];
    } MovieParams;
    extern int32_t gSystemState_l __asm__("gSystemState");
    extern SfAddress gSysMovieDoneCallback;
    extern SfAddress gLevelRestartHeap;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t sf_gPlayer2Info_rec[] __asm__("sf_gPlayer2Info");
    extern uint8_t gCameraArray[];
    extern uint8_t gSysInfo[];
    extern char sf_sys_title_overlay_name_801090a0[];
    extern char sf_sys_movie_overlay_name_8010904c[];
    extern char sf_sys_menu_stall_name_8011eedc[8];
    extern uint8_t _SN_OVL_title_org[];
    extern void SysPauseSound(int mode);
    extern void SysStopXA(void);
    extern void SoundStopAmbientsBeforeEOLM(void);
    extern void SysPlayMovie_l(MovieParams *movie) __asm__("SysPlayMovie");
    extern void EGSDisplayStopLevel(void);
    extern void EGSDisplayFlush(void);
    extern void EGSDisplayResetOTs(void);
    extern void EGSDisplayMalloc_l(uint32_t size, int flags) __asm__("EGSDisplayMalloc");
    uint8_t *cam = gCameraArray;
    uint8_t *cam3 = cam + 1440;
    MovieParams movie;

    if (gSystemState_l == 7 && state != 7 && gMultiPlayerFlag) {
        *(uint16_t *)(**(uint8_t ***)(sf_gPlayer2Info_rec + 224) + 6) |= 1;
    }
    gSystemState_l = state;
    switch (state) {
    case 0:
        SysPauseSound(0);
        UnpauseTerrainStream();
        if (*(uint16_t *)(cam + 6) & 0x100) {
            EGSDisplayQueueInterrupt((SfAddress)RestoreIRMode, 2, 0);
            *(uint16_t *)(cam + 6) &= ~0x100;
        }
        if (*(uint16_t *)(cam3 + 6) & 0x400) {
            *(uint16_t *)(cam3 + 6) = (*(uint16_t *)(cam3 + 6) & ~0x400) | 1;
        }
        break;
    case 3:
        PauseTerrainStream();
        break;
    case 11:
    case 12:
        if (pushing) {
            SysStopXA();
            StreamSynchronous();
            SoundStopAmbientsBeforeEOLM();
            if (state == 12) {
                movie.id = gSysInfo[*(int16_t *)gSysInfo + 144];
            } else {
                movie.id = gSysInfo[*(int16_t *)gSysInfo + 187];
            }
            movie.width = 512;
            movie.y = 40;
            movie.mode = 1;
            movie.height = 240;
            movie.x = 0;
            movie.flag = 0;
            SysPlayMovie_l(&movie);
        }
        break;
    case 4:
        if (pushing) {
            SysStopXA();
            StreamSynchronous();
            gSysMovieDoneCallback = 0;
            if (gLevelRestartHeap) {
                EGSDisplayStopLevel();
                EGSDisplayFlush();
                DrawSync(0);
            }
            SysLoadOverlay(sf_sys_title_overlay_name_801090a0, _SN_OVL_title_org, 4);
            SysLoadTextureCacheOverlay(sf_sys_movie_overlay_name_8010904c, 0);
            if (gLevelRestartHeap) {
                EGSDisplayFlush();
                EGSMemSetHeap(gLevelRestartHeap);
                EGSDisplayResetOTs();
                EGSDisplayMalloc_l(EGSMemAvail(), 0);
            }
        }
        break;
    case 7:
        if (pushing) {
            SysStall(sf_sys_menu_stall_name_8011eedc, 14, (SfAddress)iSysFinallyPause);
        }
        break;
    case 14:
        break;
    }
}



