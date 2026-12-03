#include "sf/recovered.h"

/* EGSAnimShowDetailDef: SYPHON.MAP name (port of SF3's match). */
void EGSAnimShowDetailDef(uint8_t *detail)
{
    extern void EGSAnimInitBox(void *anim, void *def);
    uint8_t *anim = *(uint8_t **)(detail + 16);
    detail[10] |= 4;
    EGSAnimInitBox(anim, *(void **)(anim + 36));
}
