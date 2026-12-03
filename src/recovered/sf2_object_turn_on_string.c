#include "sf/recovered.h"

void ObjectTurnOnString(int16_t *object)
{
    extern struct {
        int32_t count;
        int32_t object_id[4];
        int32_t string_id[4];
    } mHStringObjectInfo;
    extern struct {
        int32_t count;
        int16_t object_class[4];
        int16_t object_subtype[4];
        char *string[4];
    } gObjectStringTable;
    extern struct { uint8_t unknown_00[0xd8]; int32_t interface; uint8_t unknown_dc[0x480]; } gPlayerInfo[];
    extern int32_t InterfaceAddMarker(int32_t interface, int16_t *object, char *string, int32_t color);
    int32_t count = mHStringObjectInfo.count;
    uint8_t *info;
    char *string;
    int32_t object_class, object_subtype;
    int32_t i;

    if (count >= 4)
        return;
    for (i = 0; i < count; i++)
        if (mHStringObjectInfo.object_id[i] == object[1])
            return;
    i = 0;
    count = gObjectStringTable.count;
    info = (uint8_t *)(object[1] * 76 + (uintptr_t)gameObjectsInfo);
    object_class = info[42];
    object_subtype = *(int16_t *)(info + 74);
    string = 0;
    for (; i < count; i++) {
        if (gObjectStringTable.object_class[i] == object_class
            && (gObjectStringTable.object_subtype[i] == object_subtype
                || gObjectStringTable.object_subtype[i] == -1)) {
            string = gObjectStringTable.string[i];
            break;
        }
    }
    if (string) {
        count = mHStringObjectInfo.count;
        mHStringObjectInfo.object_id[count] = object[1];
        mHStringObjectInfo.string_id[count] = InterfaceAddMarker(gPlayerInfo[0].interface, object, string, -1);
        mHStringObjectInfo.count++;
    }
}


