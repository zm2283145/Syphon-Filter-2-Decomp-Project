#include "sf/recovered.h"

void particleAddPoly(uint8_t *particle, int32_t sprite)
{
    extern uint8_t gPlayerInfo[];
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag");
    extern void *camera;
    extern void *camera2;
    extern uint8_t *camera2Particle;

    camera = **(void ***)(*(uint8_t **)(*(uint8_t **)gPlayerInfo + 32) + 224);
    if (sprite) {
        EGSDisplayAddSprite(camera, particle + 48);
        if (gMultiPlayerFlagFar[0]) {
            camera2 = **(void ***)(*(uint8_t **)(*(uint8_t **)(gPlayerInfo + 0x55C) + 32) + 224);
            EGSDisplayAddSprite(camera2, camera2Particle + particle[41] * 96 + 4);
            (camera2Particle + particle[41] * 96)[92] = 1;
        }
    } else {
        EGSDisplayAddPoly(camera, particle + 48);
        if ((*(uint32_t *)(particle + 60) & 0xff000000) != 0x24000000 && gMultiPlayerFlagFar[0]) {
            camera2 = **(void ***)(*(uint8_t **)(*(uint8_t **)(gPlayerInfo + 0x55C) + 32) + 224);
            EGSDisplayBuildTile1(camera2Particle + particle[41] * 96 + 4, 0, 400);
            EGSDisplayAddPoly(camera2, camera2Particle + particle[41] * 96 + 4);
        }
    }
}