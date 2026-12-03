#include "sf/recovered.h"

void ParticleFireFade(short id)
{
    extern int rand(void);
    extern void ParticleFireSetTime(int, int, int, int);
    int fade = (rand() & 15) + 10;
    ParticleFireSetTime(id, 0, fade, (rand() & 31) + 10);
}
