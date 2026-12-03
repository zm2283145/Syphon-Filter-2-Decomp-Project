#include "sf/recovered.h"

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
