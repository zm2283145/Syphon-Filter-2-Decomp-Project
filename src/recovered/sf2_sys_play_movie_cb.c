#include "sf/recovered.h"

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