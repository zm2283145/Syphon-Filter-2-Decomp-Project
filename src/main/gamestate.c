#include "sf/recovered.h"

void RestoreIRMode(void)
{
    EGSDisplayInfraredOn(gCameraArray, 3);
}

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

void SysStatePush(uint32_t state)
{
    ++mSystemStateDepth;
    mSystemStateStack[mSystemStateDepth] = state;
    iSysStartState(state, 1);
}

void SysStatePop(void)
{
    --mSystemStateDepth;
    iSysStartState(mSystemStateStack[mSystemStateDepth], 0);
}

void SysSaveScreen(uint32_t value)
{
    PauseTerrainStream();
    SysStatePush(4);
    TitleSaveScreen(value);
}

int32_t SysIsPaused(void)
{
    uint32_t state = sf2_system_state;
    uint32_t paused = 0;
    if (state != 0 && state - 5u >= 2u)
        paused = state != 9;
    return paused;
}

void SysReallyHalt(void)
{
    uint32_t state = gSysHaltState;
    EGSDeviceControllerVibrate(2, 0, 0, 0);
    EGSDeviceControllerVibrate(2, 4, 0, 0);
    if (state == 3)
        SysStopAllSongs();
    else if (state != 4)
        SysStopSound();
    if (state == 5)
        iSysCloseWindows();
    SysStatePush(2);
    TextInitialize(0);
}

void SysHalt(uint32_t state)
{
    gSysHaltState = (uint8_t)state;
}

uint32_t SysGetMovieStatus(void)
{
    return sf2_movie_status_bytes[3];
}

void FadeCB(void)
{
    extern char *gPlayerInfo;
    extern unsigned char gPlayerRadioFlag;
    char *player = gPlayerInfo;
    if (player && !gPlayerRadioFlag && *(int *)(*(char **)(*(char **)(player + 0x20) + 0xe0) + 0x134) != 17)
        InterfaceSetMode(0, 1);
}

void SysStartLevel(void)
{
    gLevelReady = 1;
    SysStopMovie();
}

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

/* SysPlayMovieCB: SYPHON.MAP name (port of SF3 main-a's match). Movie start callback: stops controller vibration,
 * gives the movie the heap behind the static chunk, pushes the movie system state and raises the music excite level,
 * flags the movie as playing, switches to the movie resolution, hides the interface, adds the movie display and
 * prepares the movie sound. gMovieInfo field names are guesses; sf2_change_overlay_destination is an authored name. */
void SysPlayMovieCB(void)
{
    typedef struct {
        uint8_t unknown_00[3];
        uint8_t playing;
        int16_t width;
        int16_t height;
        uint8_t unknown_08[12];
        int32_t bufferSize;
    } SfMovieInfo;
    extern SfMovieInfo gMovieInfo;
    extern uint8_t sf2_change_overlay_destination[];
    extern int32_t EGSDisplayMovieMalloc(uint8_t *buffer, int32_t size);
    extern void EGSDisplayFlush(void);
    extern int32_t gSystemState_s __asm__("gSystemState");
    extern void snd_PrepareMovieSound(int32_t a, int32_t b);
    extern int32_t EGSDisplayAddMovie_l(uint8_t *camera, int32_t flag) __asm__("EGSDisplayAddMovie");

    EGSDeviceControllerVibrate(2, 0, 0, 0);
    EGSDeviceControllerVibrate(2, 4, 0, 0);
    EGSDisplayMovieMalloc(sf2_change_overlay_destination, gMovieInfo.bufferSize);
    if (gSystemState_s != 4) {
        SysStatePush(3);
        SysSetMusicExciteLevel(1);
    }
    gMovieInfo.playing = 1;
    EGSDisplayFlush();
    EGSDeviceGraphicsSetResolution(gMovieInfo.width, gMovieInfo.height);
    InterfaceForceOff(0, 0);
    EGSDisplayAddMovie_l(gCameraArray, 1);
    snd_PrepareMovieSound(80, 0);
}

void iSysStartMovie(void)
{
    extern int32_t gSystemStateWord __asm__("gSystemState");
    extern struct {
        uint8_t index;
        uint8_t unknown_01;
        uint8_t color24;
        uint8_t playing;
        uint8_t unknown_04[4];
        int16_t width;
        int16_t height;
        uint8_t unknown_0c[8];
        int32_t frame_size;
    } gMovieInfo;
    extern uint8_t gMovieCount;
    extern int32_t gMovieStartSector[];
    extern int32_t gMovieEndSector[];
    extern void MovieSetStreamBufferNumSectors(int32_t sectors);
    extern void MovieSetDoubleDecodeBuffers(int32_t enable);
    extern int32_t MovieOpen(int32_t start, int32_t end, int32_t width, int32_t height,
                             int32_t loops, void (*done)(void), uint8_t *buffer, int32_t frame_size);
    extern void SysPlayMovieCB(void);
    uint8_t *buffer = sf2_change_overlay_destination;
    int32_t result;

    if (gSystemStateWord == 9)
        SysStatePop();
    MovieSetStreamBufferNumSectors(25);
    MovieSetDoubleDecodeBuffers(0);
    if (gMovieInfo.color24)
        EGSDeviceGraphicsSetColorMode(1);
    if (gMovieInfo.height)
        gMovieInfo.frame_size = 0x20f58;
    else
        gMovieInfo.frame_size = 0x25d78;
    if (gMovieInfo.index >= gMovieCount)
        result = 5;
    else
        result = MovieOpen(gMovieStartSector[gMovieInfo.index], gMovieEndSector[gMovieInfo.index],
                           gMovieInfo.width, gMovieInfo.height, -1, SysStopMovie, buffer,
                           gMovieInfo.frame_size);
    if (result == 0) {
        SysPlayMovieCB();
    } else {
        gMovieInfo.playing = 0;
        if (gSystemStateWord == 3)
            SysStatePop();
        SysStopMovie();
    }
}

/* SysMovieInit: SYPHON.MAP name. Opens the current disc's key file (gCdKeyFile[gCurrentDisc[0]]), reads its HOG
 * directory and records the start/end CD sector of every movie (at most 27; 2336-byte XA sectors). Returns the
 * EGSFileOpen result, or 41 when no disc is selected. */
int SysMovieInit(void)
{
    typedef struct {
        int32_t pad0;
        int32_t count;
        int32_t table;
    } MovieFileHeader;
    extern int8_t gCurrentDisc[];
    extern char *gCdKeyFile[];
    extern uint8_t gMovieCount;
    extern int32_t gMovieStartSector[];
    extern int32_t gMovieEndSector[];
    uint8_t buffer[2048];
    MovieFileHeader *header = (MovieFileHeader *)buffer;
    SfAddress file;
    int32_t result;
    int32_t base;
    int32_t *table;
    int32_t sector;
    int32_t offset;
    int i;

    if (gCurrentDisc[0] < 0)
        return 41;
    result = EGSFileOpen(gCdKeyFile[gCurrentDisc[0]], &file);
    if (result == 0) {
        base = CdPosToInt((const uint8_t *)file) + 1;
        EGSFileReadHogDirectory((SfFileSlot *)file, (SfHogSectorHeaderView *)header);
        gMovieCount = header->count;
        table = (int32_t *)((uint8_t *)header + header->table);
        if (gMovieCount >= 28)
            gMovieCount = 27;
        for (i = 0; i < gMovieCount; i++) {
            offset = table[i];
            sector = base + offset;
            gMovieStartSector[i] = sector;
            gMovieEndSector[i] = sector + ((uint32_t)((table[i + 1] - offset) * 2336 + 2047) >> 11);
        }
        EGSFileClose(&file);
        EGSMemFree((SfAddress)header);
    } else {
        gMovieCount = 0;
    }
    return result;
}

/* SysPlayMovie: SYPHON.MAP name (port of SF3 main-a's match). Loads the movie table on first use, shows text over
 * movies, cleans up the player, releases the stream lock (stopping XA or cycling the terrain stream), copies the movie
 * info and starts it now when stalled (state 4) or already playing, otherwise through a stall.
 * sf2_movie_stall_token_8011eee4 is an AUTHORED name (gp-relative 8-byte token, no MAP symbol at that address). */
void SysPlayMovie(void *info_arg)
{
    typedef struct {
        uint8_t index;
        uint8_t unknown_01;
        uint8_t color24;
        uint8_t playing;
        uint8_t unknown_04[4];
        int16_t width;
        int16_t height;
        uint8_t unknown_0c[8];
        int32_t frame_size;
    } MovieInfo;
    extern MovieInfo gMovieInfo;
    extern uint8_t gMovieCount;
    extern int32_t gSystemState_s __asm__("gSystemState");
    extern char sf2_movie_stall_token_8011eee4[8];
    extern int SysMovieInit(void);
    extern void PlayerCleanupBeforeNastiness(uint8_t *player);
    extern void SysStopXA(void);
    extern void iSysStartMovie(void);
    MovieInfo *info = info_arg;
    extern uint8_t *gTextCamera_l[] __asm__("gTextCamera");
    extern uint8_t *gPlayerInfo_l[] __asm__("gPlayerInfo");
    uint8_t playing;

    if (!gMovieCount)
        SysMovieInit();
    EGSDisplayTextOverMovies(gTextCamera_l[0], 0);
    if (gPlayerInfo_l[0])
        PlayerCleanupBeforeNastiness(gPlayerInfo_l[0]);
    if (!(uint8_t)StreamLock()) {
        if ((uint8_t)SysSoundIsXAPlaying()) {
            SysStopXA();
        } else {
            PauseTerrainStream();
            UnpauseTerrainStream();
            StreamLock();
        }
    }
    playing = gMovieInfo.playing;
    gMovieInfo = *info;
    if (gSystemState_s != 4) {
        if (!playing) {
            SysStall(sf2_movie_stall_token_8011eee4, 0, (SfAddress)iSysStartMovie);
            return;
        }
        SysStopMovie();
        gMovieInfo.playing = 0;
    }
    iSysStartMovie();
}

void SysScriptPlayMovie(unsigned char id)
{
    struct movie { unsigned char id, b, c, d; short w, h, x, y; int extra[3]; };
    extern void SysPlayMovie(struct movie *);
    struct movie movie;
    movie.w = 512;
    movie.h = 240;
    movie.y = 40;
    movie.id = id;
    movie.x = 0;
    movie.c = 1;
    movie.b = 0;
    SysPlayMovie(&movie);
}

void SysExeTickQueueInit(void)
{
    extern int exeTickTimerList;
    extern struct { int a, b, c; } exeTickTimerArray[];
    int i;
    exeTickTimerList = 0;
    for (i = 0; i < 16; i++) {
        exeTickTimerArray[i].a = 0;
        exeTickTimerArray[i].b = 0;
        exeTickTimerArray[i].c = 0;
    }
}

/* SysExeTickQueueTimer: SYPHON.MAP name (port of SF3 main-a's match). Queues (or re-arms) a per-tick timer: an existing
 * entry with the same callback and argument gets the new tick count, or is removed when ticks == 0; otherwise a free
 * entry of the 16-entry exeTickTimerArray pool is filled and linked into exeTickTimerList. */
void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t arg)
{
    typedef struct { void *callback; int32_t ticks; int32_t arg; } SfTickTimer;
    extern SfAddress exeTickTimerList;
    extern SfTickTimer exeTickTimerArray[16];
    SfListNode *node;
    SfTickTimer *timer;
    int32_t i;

    for (node = (SfListNode *)exeTickTimerList; node != 0; node = (SfListNode *)node->next) {
        timer = (SfTickTimer *)node->value;
        if (timer->callback == callback && timer->arg == arg) {
            if (ticks == 0) {
                EGSListRemove(&exeTickTimerList, node);
                timer->callback = 0;
            } else {
                timer->ticks = ticks;
            }
            return;
        }
    }
    if (ticks == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        timer = &exeTickTimerArray[i];
        if (timer->callback == 0) {
            break;
        }
    }
    timer->callback = callback;
    timer->ticks = ticks;
    timer->arg = arg;
    EGSListAdd(&exeTickTimerList, (uint32_t)timer);
}

void SysExeTickCheckTimerQueue(void)
{
    extern SfAddress exeTickTimerList;
    SfListNode *node = (SfListNode *)exeTickTimerList;
    while (node) {
        int *timer = (int *)node->value;
        SfListNode *next = (SfListNode *)node->next;
        if (--timer[1] == 0) {
            void (*callback)(int) = (void (*)(int))timer[0];
            timer[0] = 0;
            EGSListRemove(&exeTickTimerList, node);
            callback(timer[2]);
        }
        node = next;
    }
}

int ValidateHMD(int index)
{
    SfAddress gobj = gGobjArray[index];
    int valid = 0;
    if (gobj != 0)
        valid = *(int *)(gobj + 12) != 0;
    return valid;
}

void SysSceneryUpdate(uint32_t scenery)
{
    SysPostMessage(9, 5, scenery & 0xffff, scenery & 0xffff, 0, 0, 0, 0);
    EGSDisplayQueueInterrupt((SfAddress)SysSceneryUpdate, 1, scenery);
}
