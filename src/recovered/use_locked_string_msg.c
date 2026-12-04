#include "sf/recovered.h"

/* UseLockedStringMsg: SYPHON.MAP name by position (between iUseCheckLockedStringTable and iUseCheckUseStringTable)
 * with the same SF2 references (gameObjectsInfo, iUseCheckLockedStringTable, gPlayerInfo, gMultiPlayerFlag,
 * TextIsStringShowing, TextComputeChecksum, TextChangeStringDuration, InterfaceMessage). Shows the "locked" string on
 * the HUD of the player whose gobj id matches, or just extends it when the same text is already showing. Port of\n * SF3 main-b with the SF2 player record layout (stride 0x55C, HUD string at +0x520, interface at +0xD8). */

void UseLockedStringMsg(int32_t id, int32_t object, int32_t c)
{
    extern SfPlayerInfoLocked gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern SfLockedObjectInfo *gameObjectsInfo_far;
    extern char *iUseCheckLockedStringTable(int32_t a, int32_t b);
    extern int32_t TextIsStringShowing(uint32_t handle);
    extern void TextChangeStringDuration(uint32_t handle, int32_t duration);
    extern uint32_t InterfaceMessage(char *iface, char *text, int32_t width);
    char *text;
    int32_t player;
    SfLockedStringHud *hud;
    uint8_t show;

    text = iUseCheckLockedStringTable(c, gameObjectsInfo_far[object].locked_4a);
    if (text == 0) {
        return;
    }
    if (id == *(int16_t *)(gPlayerInfo[0].gobj_000 + 2)) {
        player = 0;
    } else if (gMultiPlayerFlag) {
        player = id == *(int16_t *)(gPlayerInfo[1].gobj_000 + 2) ? 1 : -1;
    } else {
        player = -1;
    }
    hud = &gPlayerInfo[player].hud_470;
    show = 1;
    if (TextIsStringShowing(hud->handle_0b0) && hud->checksum_0b4 == (uint8_t)TextComputeChecksum((uint8_t *)text)) {
        TextChangeStringDuration(hud->handle_0b0, 60);
        show = 0;
    }
    if (show) {
        hud->handle_0b0 = InterfaceMessage(gPlayerInfo[player].iface_0d8, text, 0);
        hud->checksum_0b4 = TextComputeChecksum((uint8_t *)text);
    }
}