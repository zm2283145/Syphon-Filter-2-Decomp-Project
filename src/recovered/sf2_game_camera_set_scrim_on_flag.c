#include "sf/recovered.h"

void GameCameraSetScrimOnFlag(uint8_t *camera, unsigned char on)
{
    extern uint8_t *gLevData;
    extern void EGSDisplayAddAnim(uint8_t *, uint8_t *);
    extern void EGSDisplayDeleteAnim(uint8_t *, uint8_t *);
    extern void iScrimRemoveVRAMScroll(uint8_t *);
    extern void iGameCameraScrimUpdate(uint8_t *);
    int i;
    if (*(signed char *)(camera + 4908) == -1)
        return;
    camera[4908] = on;
    if (on) {
        for (i = 0; i < 2; i++) {
            if (((uint8_t **)(camera + 4896))[i])
                EGSDisplayAddAnim(gCameraArray, ((uint8_t **)(camera + 4896))[i]);
        }
        if (*(short *)(gLevData + 84))
            *(int *)(camera + 4904) = -1;
    } else {
        for (i = 0; i < 2; i++) {
            if (((uint8_t **)(camera + 4896))[i])
                EGSDisplayDeleteAnim(gCameraArray, ((uint8_t **)(camera + 4896))[i]);
        }
        if (*(int *)(camera + 4904) > 0)
            iScrimRemoveVRAMScroll(camera);
        *(int *)(camera + 4904) = 0;
    }
    iGameCameraScrimUpdate(camera);
}
