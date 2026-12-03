#include "sf/recovered.h"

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

