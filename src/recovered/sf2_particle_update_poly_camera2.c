#include "sf/recovered.h"

void particleUpdatePolyCamera2(unsigned char *particle)
{
    extern char *camera2Particle;
    EGSMiscMemcpy(camera2Particle + particle[0x29] * 96 + 12, particle + 0x38, particle[0x3b] + 1);
}
