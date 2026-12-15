#include "sf/recovered.h"

void PickupInitData(void)
{
    typedef struct { int32_t count; int16_t object[25]; int16_t string[25]; int16_t message[25]; int32_t data[25]; int32_t flags[25]; } SfUseStringTable;
    typedef struct { int32_t count; int16_t object[4]; int16_t string[4]; int32_t data[4]; } SfLockedStringTable;
    extern SfUseStringTable gUseStringTable;
    extern SfLockedStringTable gLockedStringTable;
    extern int32_t gNextTickAllowMsgLongText;
    extern int32_t gExeTick_far[];
    extern uint8_t gDeviceDetonated;
    int32_t i;
    gUseStringTable.count = 0;
    gNextTickAllowMsgLongText = gExeTick_far[0];
    for (i = 0; i < 25; i++) {
        gUseStringTable.object[i] = -1;
        gUseStringTable.string[i] = -1;
        gUseStringTable.message[i] = -1;
        gUseStringTable.data[i] = 0;
        gUseStringTable.flags[i] = 0;
    }
    gLockedStringTable.count = 0;
    for (i = 0; i < 4; i++) {
        gLockedStringTable.object[i] = 0;
        gLockedStringTable.string[i] = 0;
        gLockedStringTable.data[i] = 0;
    }
    gDeviceDetonated = 0;
    UseSetLevSpecObjCallback(0);
}

void SetNextTickAllowMsgLongText(uint32_t value)
{
    extern uint32_t gNextTickAllowMsgLongText;
    if (gNextTickAllowMsgLongText < value)
        gNextTickAllowMsgLongText = value;
}

int32_t UseItemAlreadyInList(int32_t id, int32_t item)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_item_list_npc[];
    uint8_t *list;
    int32_t count, i;
    int16_t *p;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_item_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_item_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x39C;
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 4))[i] == item)
            return 1;
    }
    return 0;
}

void UseItemAdd(int32_t id, int32_t obj, int32_t msg)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_item_list_npc[];
    uint8_t *list;
    int32_t count, i;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_item_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_item_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x39C;
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 4))[i] == obj)
            return;
    }
    if (count < 8) {
        ((int16_t *)(list + 0x14))[count] = msg;
        ((int16_t *)(list + 4))[count] = obj;
        (*(int32_t *)list)++;
    }
}

void UseItemRelease(int32_t id, int32_t obj)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_item_list_npc[];
    uint8_t *list;
    uint8_t found = 0;
    int32_t count, i, j, k;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_item_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_item_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x39C;
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 4))[i] == obj) {
            found = 1;
            break;
        }
    }
    if (found) {
        count = --*(int32_t *)list;
        for (j = i, k = i + 1; j < count; j++, k++) {
            ((uint16_t *)(list + 0x14))[j] = ((uint16_t *)(list + 0x14))[k];
            ((uint16_t *)(list + 4))[j] = ((uint16_t *)(list + 4))[k];
        }
        ((uint16_t *)(list + 0x14))[count] = 0;
        ((int16_t *)(list + 4))[count] = -1;
    }
}

int32_t UseGetObjIDFromMsgID(int32_t id, int32_t *obj, int32_t msg)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_item_list_npc[];
    uint8_t *list;
    int32_t count, i;
    if (obj != 0 && msg != 0) {
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_item_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_item_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x39C;
        count = *(int32_t *)list;
        for (i = 0; i < count; i++) {
            if (((uint16_t *)(list + 0x14))[i] == msg) {
                *obj = ((int16_t *)(list + 4))[i];
                return 1;
            }
        }
        *obj = -1;
    }
    return 0;
}

int32_t UseGetFirstObjIDMsgID(int32_t id, int32_t *obj, int32_t *msg)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_item_list_npc[];
    uint8_t *list;
    if (obj != 0 && msg != 0) {
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_item_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_item_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x39C;
        if (*(int32_t *)list == 0) {
            *obj = -1;
            *msg = 0;
            return 0;
        }
        *obj = *(int16_t *)(list + 4);
        *msg = *(uint16_t *)(list + 0x14);
        return 1;
    }
    return 0;
}

void iUseUpdateStringData(uint8_t *data, int32_t index)
{
    int32_t count;
    uint32_t next = (uint32_t)index + 1u;
    register uint32_t sentinel __asm__("$3");
    register uint8_t *tail __asm__("$2");
    *(uint32_t *)data -= 1u;
    count = *(const int32_t *)data;
    for (; index < count; ++index, ++next) {
        ((uint32_t *)(data + 4))[index] = ((const uint32_t *)(data + 4))[next];
        ((int16_t *)(data + 0x54))[index] =
            ((const int16_t *)(data + 0x54))[next];
        ((int16_t *)(data + 0x24))[index] =
            ((const int16_t *)(data + 0x24))[next];
    }
    tail = (uint8_t *)((uintptr_t)((uint32_t)count * 4) + (uintptr_t)data);
    __asm__ volatile ("" : "=r"(tail) : "0"(tail) : "$3");
    sentinel = 0xffffffffu;
    *(uint32_t *)(tail + 4) = sentinel;
    /* Keep the distinct halfword sentinel materialization. */
    __asm__ volatile ("" : "=r"(sentinel) : "0"(sentinel));
    ((int16_t *)(data + 0x54))[count] = -1;
    ((int16_t *)(data + 0x24))[count] = -1;
}

int32_t UseStringAlreadyInList(int32_t id, int32_t string)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_string_list_npc[];
    uint8_t *list;
    int32_t count, i;
    if (string != -1) {
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_string_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_string_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x3C0;
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 0x24))[i] == string)
            return 1;
    }
    }
    return 0;
}

int32_t iUseCheckLockedStringTable(int32_t object, int32_t string)
{
    typedef struct { int32_t count; int16_t object[4]; int16_t string[4]; int32_t data[4]; } SfLockedStringTable;
    extern SfLockedStringTable gLockedStringTable;
    int32_t i, count = gLockedStringTable.count;
    for (i = 0; i < count; i++) {
        if ((gLockedStringTable.object[i] == object || gLockedStringTable.object[i] == -1) &&
            (gLockedStringTable.string[i] == string || gLockedStringTable.string[i] == -1))
            return gLockedStringTable.data[i];
    }
    return 0;
}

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

int32_t iUseCheckUseStringTable(int32_t string, int32_t object, int32_t message)
{
    typedef struct { int32_t count; int16_t object[25]; int16_t string[25]; int16_t message[25]; int32_t data[25]; uint8_t *text[25]; } SfUseStringTable;
    extern SfUseStringTable gUseStringTable;
    int32_t i, count = gUseStringTable.count;
    for (i = 0; i < count; i++) {
        if ((gUseStringTable.string[i] == string || gUseStringTable.string[i] == -1) &&
            (gUseStringTable.message[i] == message || gUseStringTable.message[i] == -1) &&
            (gUseStringTable.object[i] == object || gUseStringTable.object[i] == -1))
            return gUseStringTable.data[i];
    }
    return 0;
}

/* Bulk sweep round 32: MAIN routines ported from the SF3 decomp with SF2 symbols and structure offsets.
 * Each is compiled with gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest
 * records any assembler flags. */

/* iUseSetUseString: Builds the use prompt for an action slot from the use and locked-string tables and posts it as an interface marker for the owning player. */
void iUseSetUseString(int32_t arg0, struct SfUssAct *act, int32_t arg2, int32_t arg3) {
    typedef struct { uint8_t pad0[0x2A]; uint8_t kind; uint8_t pad2B[0x1D]; int16_t link; int16_t sub; } Ent;
    struct SfUssAct { union { int32_t flags; struct { uint8_t fb; uint8_t f1; int16_t ent; } s; } u; uint8_t pad4[0x22]; uint8_t type; };
    typedef struct SfUssAct Act;
    typedef struct { int16_t f0; int16_t id; } Who;
    typedef struct { int32_t n; int32_t slot[(0x55C - 0x2EC) / 4]; } Sub;
    typedef struct { int32_t h; uint8_t pad4[0x2E4]; Sub sub; } Plr;
    #define GOI ((Ent *)gameObjectsInfo)
    extern int32_t D_8011F2EC;
    extern uint8_t gMultiPlayerFlag;
    extern Who *gPlayerInfo;
    extern Who *sf_gPlayer2Info;
    extern Plr D_8012A64C[];
    void *StringSetUseMsg(int32_t a, int32_t b, int32_t c);
    void *iUseCheckLockedStringTable(int32_t k, int32_t s);
    void *iUseCheckUseStringTable(int32_t k, int32_t a, int32_t s);
    int32_t strlen(void *p);
    int32_t InterfaceAddMarker(int32_t h, Act *a, void *p, int32_t m);

    void *res;
    int32_t ent;
    int32_t type;
    int32_t kind;
    int16_t link;
    int32_t side;
    Sub *q;

    ent = act->u.s.ent;
    type = act->type;
    kind = GOI[ent].kind;
    res = 0;
    if (type != 10 || kind == 0x49) {
        if (type != 12 || !((act->u.flags & 0xA) == 0xA)) {
            if (type != 8 || !(act->u.s.fb & 0x10)) {
                res = iUseCheckUseStringTable(kind, arg2, GOI[ent].sub);
            } else {
                res = iUseCheckLockedStringTable(kind, GOI[ent].sub);
            }
        } else {
            res = &D_8011F2EC;
        }
    } else {
        link = GOI[ent].link;
        if (link != -1 && GOI[link].kind == 0x49) {
            res = &D_8011F2EC;
        }
    }
    if (res == 0) {
        res = StringSetUseMsg(arg0, ent, arg2);
    }
    side = 0;
    if (arg0 != gPlayerInfo->id) {
        if (gMultiPlayerFlag != 0) {
            side = -1;
            if (arg0 == sf_gPlayer2Info->id) {
                side = 1;
            }
        } else {
            side = -1;
        }
    }
    q = &D_8012A64C[side].sub;
    q->slot[arg3] = strlen(res) != 0 ? InterfaceAddMarker(D_8012A64C[side].h, act, res, -1) : -1;
}

/* UseAddUseString: SYPHON.MAP name by position (SF2 0x800A8D44 between iUseSetUseString and UseRemoveUseString; ported from SF3 with the SF2 player struct size 0x55C (player 2 = gPlayerInfo[0x157]) and use-string list at +0x3C0). Picks the player-1/player-2/NPC use-string list; during a scripted camera the object is parked in the pending slots (with its hotbox from HotboxIDMatchToObjectID), otherwise it is appended (max 8) and shown via iUseSetUseString(id, obj, string, index). */
void UseAddUseString(int32_t id, uint8_t *obj, int32_t string)
{
    extern void iUseSetUseString(int32_t id, uint8_t *obj, int32_t string, int32_t index);

    extern void HotboxIDMatchToObjectID(int32_t object, int32_t *hotbox);
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_string_list_npc[];
    extern int32_t mScriptedCamInUse_far[];
    uint8_t *list;
    int32_t i, count;
    int32_t object = *(int16_t *)(obj + 2);

    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_string_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_string_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x3C0;
    if (mScriptedCamInUse_far[0] != 0) {
        for (i = 0; i < 8; i++) {
            if (((int16_t *)(list + 0x34))[i] == -1) {
                int32_t hotbox;

                ((int16_t *)(list + 0x34))[i] = object;
                HotboxIDMatchToObjectID(object, &hotbox);
                ((int16_t *)(list + 0x44))[i] = hotbox;
                return;
            }
            if (((int16_t *)(list + 0x34))[i] == object)
                return;
        }
        return;
    }
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 0x24))[i] == object)
            return;
    }
    if (count < 8) {
        ((int16_t *)(list + 0x24))[count] = object;
        ((int16_t *)(list + 0x54))[count] = string;
        iUseSetUseString(id, obj, string, count);
        (*(int32_t *)list)++;
    }
}

/* UseRemoveUseString (SYPHON.MAP name): removes an object's use string from the player-1/player-2/NPC list and the
 * matching use-item entry. Ported from SF3 integrator use_remove_use_string.c with the SF2 player layout (struct size
 * 0x55C, player 2 = gPlayerInfo[0x157], use-string list +0x3C0, use-item list +0x424). */
void UseRemoveUseString(int32_t id, int32_t obj)
{
    extern void TextRemoveString(int32_t string);

    extern void iUseUpdateStringData(uint8_t *list, int32_t index);

    extern void iPickupUpdateData(uint8_t *list, int32_t index);
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t gPlayerUseStringList[] __asm__("gPlayerInfo+0x3C0");
    extern uint8_t gPlayerUseItemList[] __asm__("gPlayerInfo+0x424");
    extern uint8_t gameObjectsInfo_far[] __asm__("gameObjectsInfo");
    int32_t player;
    int32_t i;
    uint8_t *list;
    int32_t count;

    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                player = 1;
            else
                player = -1;
        } else {
            player = -1;
        }
    } else {
        player = 0;
    }
    list = (uint8_t *)(player * 0x55C + (uint32_t)gPlayerUseStringList);
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 0x24))[i] == obj) {
            if (((int32_t *)(list + 4))[i] != -1)
                TextRemoveString(((int32_t *)(list + 4))[i]);
            iUseUpdateStringData(list, i);
            break;
        }
    }
    if (*(uint8_t *)(*(uint8_t **)gameObjectsInfo_far + obj * 76 + 42) == 72) {
        uint8_t *items = (uint8_t *)(player * 0x55C + (uint32_t)gPlayerUseItemList);
        count = *(int32_t *)items;
        for (i = 0; i < count; i++) {
            if (obj == ((int16_t *)(items + 4))[i])
                iPickupUpdateData(items, i);
        }
    }
}

uint8_t *iUseCheckActionStringTable(int32_t string, int32_t object, int32_t message)
{
    typedef struct { int32_t count; int16_t object[25]; int16_t string[25]; int16_t message[25]; int32_t data[25]; uint8_t *text[25]; } SfUseStringTable;
    extern SfUseStringTable gUseStringTable;
    uint8_t *text;
    int32_t i, count = gUseStringTable.count;
    for (i = 0; i < count; i++) {
        if ((gUseStringTable.string[i] == string || gUseStringTable.string[i] == -1) &&
            (gUseStringTable.message[i] == message || gUseStringTable.message[i] == -1) &&
            (gUseStringTable.object[i] == object || gUseStringTable.object[i] == -1)) {
            text = gUseStringTable.text[i];
            if (text[0] != '.' || text[1] != 0)
                return text;
        }
    }
    return 0;
}

/* UseActionStringMsg: SYPHON.MAP name (SF2 counterpart by position, size 176 and references: iUseCheckActionStringTable, gPlayerInfo, gMultiPlayerFlag, InterfaceMessage). Shows the use-action string on the HUD of the player whose gobj id matches. The ?: player index is folded by gcc into per-branch byte offsets (index -1 becomes 0x1FFFFAA4 in SF2, the gcc 2.x bit-size wrap), exactly as in retail. */
void UseActionStringMsg(int32_t id, int32_t a, int32_t b, int32_t c)
{

    typedef struct SfPlayerInfoMsg {
        uint8_t *gobj_000;
        uint8_t pad_004[0xD4];
        char *iface_0d8;
        uint8_t pad_0dc[0x55C - 0xDC];
    } SfPlayerInfoMsg;
    extern SfPlayerInfoMsg gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag;
    extern char *iUseCheckActionStringTable(int32_t a, int32_t b, int32_t c);
    extern int32_t InterfaceMessage(char *iface, char *text, int32_t width);
    char *text;

    text = iUseCheckActionStringTable(a, b, c);
    if (text)
        InterfaceMessage(gPlayerInfo[id == *(int16_t *)(gPlayerInfo[0].gobj_000 + 2) ? 0
                                     : gMultiPlayerFlag ? (id == *(int16_t *)(gPlayerInfo[1].gobj_000 + 2) ? 1 : -1) : -1].iface_0d8,
                         text, 0);
}

void UseRemoveUseStringsForScriptCamBegin(int32_t id)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_string_list_npc[];
    extern void HotboxIDMatchToObjectID(int32_t, int16_t *);
    uint8_t *list;
    int32_t count, i;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_string_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_string_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x3C0;
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        ((int16_t *)(list + 0x34))[i] = ((int16_t *)(list + 0x24))[i];
        HotboxIDMatchToObjectID(((int16_t *)(list + 0x24))[i], (int16_t *)(list + 0x44) + i);
        SysPostMessage(17, 5, id, ((int16_t *)(list + 0x24))[i], id, 0, 0, 0);
    }
    for (; i < 8; i++)
        ((int16_t *)(list + 0x34))[i] = -1;
}

/* The bit test is written as a GNU statement expression (the original probably used an inline bit-array helper). */
void UseReAddUseStringsAfterScriptCamEnd(int32_t index)
{
    extern SfAddress *gGobjArray_far[];
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_string_list_npc[];
    uint8_t *gobj = (uint8_t *)gGobjArray_far[0][index];
    uint8_t *list;
    int32_t hb;
    uint32_t bits, tag, mask;
    int32_t word;
    int32_t i;
    if (index != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_string_list_npc;
            if (index == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_string_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x3C0;
    for (i = 0; i < 8; i++) {
        if (((int16_t *)(list + 0x34))[i] == -1)
            return;
        hb = ((int16_t *)(list + 0x44))[i];
        SysPostMessage(hb == -1 || ({
            bits = *(uint32_t *)(*(uint8_t **)(gobj + 0x20) + 0x540);
            tag = bits & 3;
            if (tag) {
                hb += tag * 8;
                bits &= ~3u;
            }
            word = hb >> 5;
            mask = 1u << (hb & 0x1f);
            ((uint32_t *)bits)[word] & mask;
        }) ? 16 : 17, 5, index, ((int16_t *)(list + 0x34))[i], index, 0, 0, 0);        ((int16_t *)(list + 0x34))[i] = -1;
        ((int16_t *)(list + 0x44))[i] = -1;
    }
}

void UseObject(int32_t id, uint8_t *gobj)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_string_list_npc[];
    extern void UseRemoveUseString(int32_t, int32_t);
    extern void ObjectRadarRemove(int16_t);
    uint8_t *list;
    int32_t obj = *(int16_t *)(gobj + 2);
    uint8_t found = 0;
    int32_t i;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_string_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_string_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x3C0;
    for (i = *(int32_t *)list - 1; i >= 0; i--) {
        if (obj == ((int16_t *)(list + 0x24))[i]) {
            found = 1;
            break;
        }
    }
    if (found) {
        UseRemoveUseString(id, obj);
        SysPostMessage(0x17, 3, obj, id, 0, 0, 0, 0);
    }
    if (gobj[0x27] & 0x20)
        ObjectRadarRemove(obj);
}

void iUseObjectReactivateMessage(uint8_t *gobj, uint32_t target, int32_t index)
{
    uint32_t bits = *(uint32_t *)(*(uint8_t **)(gobj + 0x20) + 0x540);
    uint32_t tag = bits & 3;
    int32_t word;
    uint32_t mask;
    if (tag) {
        index += tag * 8;
        bits &= ~3u;
    }
    word = index >> 5;
    mask = 1u << (index & 0x1f);
    if (((uint32_t *)bits)[word] & mask) {
        int16_t id = *(int16_t *)(gobj + 2);
        SysPostMessage(0x10, 3, id, target, id, 0, 0, 0);
    }
}

void UseObjReactivate(uint8_t *gobj)
{
    typedef struct { int32_t model; uint8_t pad[0x26]; uint8_t kind; uint8_t pad2[0x21]; } SfInfo;
    typedef struct { int32_t a; uint8_t *flags; uint8_t pad[0xC]; } SfModelInfo;
    extern uint8_t *gameObjectsInfo_far[];
    extern SfModelInfo *gameObjectsModelInfo_far[];
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern void EGSDisplayRemoveDamage(uint8_t *);
    extern void EGSAnimHideDetailDef(SfAddress);
    extern void HotboxIDMatchToObjectID(int32_t, int32_t *);
    extern void iUseObjectReactivateMessage(uint8_t *, uint32_t, int32_t);
    int32_t flags = gobj[0];
    int32_t kind = gobj[0x26];
    int32_t index;
    gobj[0] = flags & 0xDF;
    if (kind == 13)
        gobj[0] = flags & 0x5F;
    else if (kind == 10) {
        gobj[0] = flags & 0xDB;
        if (*gameObjectsModelInfo_far[0][((SfInfo *)gameObjectsInfo_far[0])[*(int16_t *)(gobj + 2)].model].flags != 0) {
            if (((SfInfo *)gameObjectsInfo_far[0])[*(int16_t *)(gobj + 2)].kind != 0x47) {
                EGSDisplayRemoveDamage(gobj);
                EGSAnimHideDetailDef(*(SfAddress *)(gobj + 8));
            } else
                *(uint8_t *)(*(uint8_t **)(gobj + 8) + 8) &= 0xF7;
        }
    }
    HotboxIDMatchToObjectID(*(int16_t *)(gobj + 2), &index);
    if (index != -1) {
        iUseObjectReactivateMessage((uint8_t *)gPlayerInfo[0], *(int16_t *)(gobj + 2), index);
        if (gMultiPlayerFlag_far[0] != 0)
            iUseObjectReactivateMessage((uint8_t *)gPlayerInfo[0x157], *(int16_t *)(gobj + 2), index);
    }
}
