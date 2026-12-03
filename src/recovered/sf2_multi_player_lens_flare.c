#include "sf/recovered.h"

/* MultiPlayerLensFlare: SYPHON.MAP name. Adds (on == 1) or removes a lens-flare light source on player 1's camera and,
 * in multiplayer, on player 2's camera (gPlayerInfo + 0x55C). gPlayerInfoP2 is a second local name for gPlayerInfo
 * (same symbol) so the player-2 access is addressed on its own, as in retail. */
void MultiPlayerLensFlare(void *source, uint8_t on, int32_t offset, int32_t flag, uint8_t occlude)
{
    typedef struct {
        void *source;
        int16_t offset;
        int16_t unknown_06;
        int32_t id : 16;
        uint32_t flag : 1;
        uint32_t unknown_bit17 : 1;
        uint32_t unknown_bit18 : 1;
        uint32_t occlude : 1;
    } SfLensFlareSource;
    extern uint8_t gPlayerInfo[];
    extern uint8_t gPlayerInfoP2[] __asm__("gPlayerInfo");
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag");
    extern void EGSLensFlareAddLightSourceToCamera(void *camera, void *light);
    extern void EGSLensFlareRemoveLightSourceFromCamera(void *camera, void *light);
    SfLensFlareSource light;
    SfLensFlareSource *p;

    if (on == 1) {
        light.source = source;
        light.offset = offset;
        light.unknown_06 = 0;
        light.id = -1;
        light.flag = flag;
        light.unknown_bit17 = 0;
        light.unknown_bit18 = 0;
        light.occlude = occlude;
        p = &light;
        EGSLensFlareAddLightSourceToCamera(**(void ***)(gPlayerInfo + 0xE0), p);
        if (gMultiPlayerFlagFar[0])
            EGSLensFlareAddLightSourceToCamera(**(void ***)(gPlayerInfoP2 + 0x55C + 0xE0), p);
    } else {
        EGSLensFlareRemoveLightSourceFromCamera(**(void ***)(gPlayerInfo + 0xE0), source);
        if (gMultiPlayerFlagFar[0])
            EGSLensFlareRemoveLightSourceFromCamera(**(void ***)(gPlayerInfoP2 + 0x55C + 0xE0), source);
    }
}