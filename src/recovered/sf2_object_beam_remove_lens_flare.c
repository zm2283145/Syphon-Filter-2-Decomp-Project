#include "sf/recovered.h"

/* ObjectBeamRemoveLensFlare: SYPHON.MAP name (port of SF3's match). Turns off the lens flare of the beam's source
 * object (MultiPlayerLensFlare with all-zero parameters on its frame). */
void ObjectBeamRemoveLensFlare(uint8_t *gobj)
{
    extern uint8_t *ObjectBeamGetLensFlareSourceObject(uint8_t *gobj);
    extern void MultiPlayerLensFlare(void *frame, int a, int b, int c, int d);
    uint8_t *source = ObjectBeamGetLensFlareSourceObject(gobj);

    if (source != 0) {
        void *frame = *(void **)(*(uint8_t **)(source + 8) + 12);
        MultiPlayerLensFlare(frame, 0, 0, 0, 0);
    }
}
