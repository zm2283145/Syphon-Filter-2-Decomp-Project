#include "sf/recovered.h"

#include "sf/recovered.h"

/* JoystickInit: SYPHON.MAP name. Allocates player 'player''s 736-byte joystick info, links it to the player record
 * (+220) and the player gobj, selects the pad port (0 for player 1, 4 for player 2), enables it and resets it. */
uint8_t *JoystickInit(int player)
{
    typedef struct { uint8_t *gobj; uint8_t pad[216]; uint8_t *joy; uint8_t pad2[1148]; } PlayerRec;
    extern PlayerRec gPlayerInfo_r[] __asm__("gPlayerInfo");
    extern void JoystickInfoReset(int player);
    uint8_t *gobj = gPlayerInfo_r[player].gobj;
    uint8_t *info;

    info = (uint8_t *)EGSMemMalloc(736);
    gPlayerInfo_r[player].joy = info;
    *(uint8_t **)(info + 4) = gobj;
    if (player == 0) {
        info[0] = 0;
    } else if (player == 1) {
        info[0] = 4;
    }
    *(uint32_t *)(info + 24) |= 1;
    JoystickInfoReset(player);
    return info;
}
