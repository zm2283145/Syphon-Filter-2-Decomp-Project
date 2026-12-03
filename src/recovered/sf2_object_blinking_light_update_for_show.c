#include "sf/recovered.h"

/* ObjectBlinkingLightUpdateForShow: SYPHON.MAP name (port of SF3 main-a's match). A blinking light whose object is flagged
 * (+0 bit 0x20) or whose model counter ran out is destroyed (DamageDestroyImmediately, credited to player 1) unless
 * persistent (bit 0x01); otherwise it is switched on again with ObjectSetLightState and marked shown (bit 0x40). */
void ObjectBlinkingLightUpdateForShow(uint8_t *obj)
{
    extern uint8_t *gPlayerInfo_p[] __asm__("gPlayerInfo");
    extern void ObjectSetLightState(uint8_t *obj, int state);
    extern void DamageDestroyImmediately(int16_t by, int16_t id);
    if ((!(obj[0] & 0x20) && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) > 0) || (obj[0] & 1)) {
        obj[39] &= ~2;
        ObjectSetLightState(obj, 1);
        obj[0] |= 0x40;
    } else {
        DamageDestroyImmediately(*(int16_t *)(gPlayerInfo_p[0] + 2), *(int16_t *)(obj + 2));
    }
}
