#include "sf/recovered.h"

/* Adapted from the SF1 project's MIT-licensed upstream-reuse C. */
int32_t GameSysIsTime(uint32_t start, uint32_t duration)
{
    return gExeTick - start >= duration;
}
