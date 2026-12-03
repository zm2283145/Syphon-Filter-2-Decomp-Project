#include "sf/recovered.h"

/* UseLockedStringMsg: SYPHON.MAP name by position (between iUseCheckLockedStringTable and iUseCheckUseStringTable) with the same SF2 references. */

/* UseLockedStringMsg: SYPHON.MAP name by position (between iUseCheckLockedStringTable and iUseCheckUseStringTable)
 * with the same SF2 references (gameObjectsInfo, iUseCheckLockedStringTable, gPlayerInfo, gMultiPlayerFlag,
 * TextIsStringShowing, TextComputeChecksum, TextChangeStringDuration, InterfaceMessage). Shows the "locked" string on
 * the HUD of the player whose gobj id matches, or just extends it when the same text is already showing. */
typedef struct SfLockedStringHud {
    uint8_t pad_000[0xD0];
    uint32_t handle_0d0;
    uint8_t checksum_0d4;
} SfLockedStringHud;

typedef struct SfPlayerInfoLocked {
    uint8_t *gobj_000;
    uint8_t pad_004[0xEC];
    char *iface_0f0;
    uint8_t pad_0f4[0x488 - 0xF4];
    SfLockedStringHud hud_488;
    uint8_t pad_55d[0x594 - 0x488 - sizeof(SfLockedStringHud)];
} SfPlayerInfoLocked;

typedef struct SfLockedObjectInfo {
    uint8_t pad_00[74];
    int16_t locked_4a;
} SfLockedObjectInfo;

extern SfPlayerInfoLocked gPlayerInfo[];
extern uint8_t gMultiPlayerFlag;
extern SfLockedObjectInfo *gameObjectsInfo_far;
extern char *iUseCheckLockedStringTable(int32_t a, int32_t b);
extern int32_t TextIsStringShowing(uint32_t handle);
extern void TextChangeStringDuration(uint32_t handle, int32_t duration);
extern uint32_t InterfaceMessage(char *iface, char *text, int32_t width);

void UseLockedStringMsg(int32_t id, int32_t object, int32_t c)
{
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
    hud = &gPlayerInfo[player].hud_488;
    show = 1;
    if (TextIsStringShowing(hud->handle_0d0) && hud->checksum_0d4 == (uint8_t)TextComputeChecksum((uint8_t *)text)) {
        TextChangeStringDuration(hud->handle_0d0, 60);
        show = 0;
    }
    if (show) {
        hud->handle_0d0 = InterfaceMessage(gPlayerInfo[player].iface_0f0, text, 0);
        hud->checksum_0d4 = TextComputeChecksum((uint8_t *)text);
    }
}