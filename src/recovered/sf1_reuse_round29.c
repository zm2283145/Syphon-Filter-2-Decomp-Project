#include "sf/recovered.h"

/* Adapted from the SF1 project's MIT-licensed upstream-reuse C. */
void EGSDisplayPointSourceFrame(uint32_t *light, SfAddress frame)
{
    light[1] = frame;
}
