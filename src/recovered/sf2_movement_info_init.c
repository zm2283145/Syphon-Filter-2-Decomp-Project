#include "sf/recovered.h"

/* MovementInfoInit: SYPHON.MAP name (port of SF3's match). */
void MovementInfoInit(void *info)
{
    extern void *memset(void *, int, unsigned int);
    memset(info, 0, 400);
}
