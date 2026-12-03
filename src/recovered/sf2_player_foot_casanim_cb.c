#include "sf/recovered.h"

/* PlayerFootCASAnimCB: SYPHON.MAP name (port of SF3's match). Clears the three foot-contact bytes of the object's
 * movement record. */
void PlayerFootCASAnimCB(int16_t id)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *info;
    uint8_t *foot;

    if (gobj == 0) return;
    info = *(uint8_t **)(gobj + 12);
    if (info == 0) return;
    foot = *(uint8_t **)(info + 352);
    if (foot == 0) return;
    foot[284] = 0;
    foot[285] = 0;
    foot[286] = 0;
}
