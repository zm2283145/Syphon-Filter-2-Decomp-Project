#include "sf/recovered.h"

/* ObjectHugeExplosion: SYPHON.MAP name (port of SF3's match). Once only (gDeviceDetonated): builds the object's
 * position (y negated; the copy is not passed on in retail), fires explosion FX 17, starts the big fire sound and the
 * fire wave, and kills everyone in range. */
void ObjectHugeExplosion(uint8_t *gobj, int arg)
{
    extern uint8_t gDeviceDetonated;
    extern void iObjectExplosionFX(int, int, int);
    extern void ObjectBigFireSndStart(void);
    extern void ParticleFireWaveDeath(void);
    extern void DamageKillAllPeople(int, int);
    int32_t pos[3];
    int32_t *frame;
    int32_t y;

    if (!gDeviceDetonated) {
        frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        pos[0] = frame[5];
        gDeviceDetonated = 1;
        y = frame[6];
        *(volatile int32_t *)&pos[1] = y;
        *(volatile int32_t *)&pos[1] = -y;
        pos[2] = frame[7];
        iObjectExplosionFX(0, 17, 10);
        ObjectBigFireSndStart();
        ParticleFireWaveDeath();
        DamageKillAllPeople(arg, 18);
    }
}




