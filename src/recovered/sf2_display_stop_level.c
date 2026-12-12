#include "sf/recovered.h"

/* Clear display state, then flush each camera in the active array. */
void EGSDisplayStopLevel(void)
{
    typedef struct SfStopCamera {
        uint8_t head[6];
        uint16_t flags;
        uint8_t mid[0xA0 - 8];
        int32_t word_a0;
        uint8_t tail[0x1E0 - 0xA4];
    } SfStopCamera;
    extern SfStopCamera sfStopCameras[] __asm__("gCameraArray");
    extern uint16_t sfStopCameraCount __asm__("gCameraID");
    extern uint8_t sfStopFogScrim __asm__("sf_fog_scrim_registered_byte");
    extern int32_t sfStopTexAnim __asm__("gTextureAnimationList");
    extern int32_t sfStopFlashlight __asm__("gFlashlightList");
    extern int32_t sfStopPointSource __asm__("gPointSourceList");
    extern int32_t sfStopFlashEffect __asm__("gFlashEffect");
    extern void sfStopFlush(SfStopCamera *camera) __asm__("EGSDisplayFlushCamera");
    extern uint16_t resetFlags;
    extern int32_t resetWord;
    extern volatile uint16_t cameraFlags;
    int32_t i;
    register unsigned flags __asm__("$2") = cameraFlags;
    register uint16_t first __asm__("$3") = flags & 0xFFEE;
    register uint16_t final __asm__("$2") = flags & 0xFF2E;
    cameraFlags = first;
    cameraFlags = final;
    /* Keep the initial camera count read after both flag stores. */
    __asm__("" : "=m"(sfStopCameraCount) : "m"(cameraFlags), "m"(sfStopCameraCount));
    sfStopFogScrim = 0;
    sfStopTexAnim = 0;
    sfStopFlashlight = 0;
    sfStopPointSource = 0;
    sfStopFlashEffect = 0;
    resetFlags = 0;
    resetWord = 0;
    for (i = 0; i < sfStopCameraCount; i++) {
        sfStopFlush(&sfStopCameras[i]);
    }
}
