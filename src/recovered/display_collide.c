#include "sf/recovered.h"

/* Adapted from the SF3 project's MIT-licensed matching C. */
void EGSDisplaySetCollideXZ(uint32_t collide, uint32_t fine)
{
    gCollideXZ = collide;
    gFineCollideXZ = fine;
}

void EGSDisplaySetCollideY(uint16_t collide)
{
    gCollideY = collide;
}
