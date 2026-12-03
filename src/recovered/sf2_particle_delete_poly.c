#include "sf/recovered.h"

void particleDeletePoly(uint8_t *p, int sprite)
{
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag+0"); /* retail reaches gMultiPlayerFlag with lui here */
    extern uint8_t *camera;
    extern uint8_t *camera2;
    extern uint8_t *camera2Particle;
    if (sprite) {
        EGSDisplayDeleteSprite(camera, p + 48);
        if (gMultiPlayerFlagFar[0]) {
            EGSDisplayDeleteSprite(camera2, camera2Particle + p[41] * 96 + 4);
            (camera2Particle + p[41] * 96)[92] = 0;
        }
    } else {
        EGSDisplayDeletePoly((SfAddress)camera, p + 48);
        if ((*(unsigned int *)(p + 60) & 0xff000000) != 0x24000000 && gMultiPlayerFlagFar[0])
            EGSDisplayDeletePoly((SfAddress)camera2, camera2Particle + p[41] * 96 + 4);
    }
}


