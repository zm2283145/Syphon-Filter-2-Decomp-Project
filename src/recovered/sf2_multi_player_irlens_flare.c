#include "sf/recovered.h"

/* MultiPlayerIRLensFlare: SYPHON.MAP name. Infrared variant of MultiPlayerLensFlare (SF3 main-a port): adds (on != 0) a
 * lens-flare source with the caller's id and flag bits 16-18 set to player 1's camera and, in multiplayer, player 2's
 * camera (gPlayerInfo + 0x55C, camera pointer +0xE0), or removes it. */
void MultiPlayerIRLensFlare(void *source, uint8_t on, int32_t offset, int32_t id)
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
    int32_t set = 1; /* flag bits are stored from a variable: retail clears each bit before setting it */

    if (on) {
        light.source = source;
        light.offset = offset;
        light.unknown_06 = 0;
        light.id = id;
        light.flag = set;
        light.unknown_bit17 = set;
        light.unknown_bit18 = set;
        light.occlude = 0;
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
