#include "sf/recovered.h"

/* ssGobjMessage: SYPHON.MAP name (SF2 port of the SF3 main-b source). Posts a script message to gobj 'index', sent from
   the player gobj, or from the gobj itself when it is of type 8 or 18. */

void ssGobjMessage(int16_t index, uint32_t message)
{
    extern SfAddress gPlayerInfo;
    int32_t from = *(int16_t *)(uintptr_t)(gPlayerInfo + 2u);
    SfAddress gobj = gGobjArray[(int16_t)index];
    uint8_t type = *(uint8_t *)(uintptr_t)(gobj + 0x26u);

    if (type == 8 || type == 18) {
        from = (uint16_t)index;
    }
    SysPostMessage((uint8_t)message, 2, from, (uint16_t)index, 0, 0, 0, 0);
}