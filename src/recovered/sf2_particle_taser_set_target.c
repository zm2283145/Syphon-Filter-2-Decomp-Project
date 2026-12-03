#include "sf/recovered.h"

void ParticleTaserSetTarget(int unused, int bone)
{
    extern char taserTargetBone;
    if (bone < 0)
        taserTargetBone = 0;
    else
        taserTargetBone = bone;
}
