#include "sf/recovered.h"

void StringMissionFailedMsg(void)
{
    extern SfAddress gStringTable[];
    extern void LevelMissionStatusMsg(SfAddress string);
    LevelMissionStatusMsg(gStringTable[8]);
}

void StringInitMessages(void)
{
    extern struct { int32_t id; int32_t time; } mStringSubObjectiveInfo[];
    int32_t i;
    for (i = 0; i < 2; i++) {
        mStringSubObjectiveInfo[i].id = -1;
        mStringSubObjectiveInfo[i].time = 0;
    }
}

void StringObjectiveMsg(SfAddress *out, uint32_t unused, uint32_t objective, uint32_t complete)
{
    extern SfAddress gStringTable[];
    if ((uint8_t)objective) {
        if ((uint8_t)complete) {
            *out = gStringTable[5];
        } else {
            *out = gStringTable[6];
        }
    } else {
        *out = gStringTable[7];
    }
}

void StringReplaceContactMeiXingMsg(SfAddress message)
{
    extern int32_t gContactLianXingMsgH;
    extern int32_t TextIsStringShowing(int32_t ticket);
    extern void TextRemoveString(int32_t ticket);
    extern int32_t InterfaceMessage(uint32_t a, SfAddress message, uint32_t c);
    extern void TextStringMakeNoise(int32_t ticket, uint32_t noise);
    if (TextIsStringShowing(gContactLianXingMsgH)) {
        TextRemoveString(gContactLianXingMsgH);
    }
    if (message) {
        TextStringMakeNoise(InterfaceMessage(0, message, 0), 1);
    }
    gContactLianXingMsgH = -1;
}

void StringTakeObjectMsg(uint32_t unused, SfAddress *out, int32_t count, int32_t type, int32_t index)
{
    extern SfAddress gUseMsgs[][4];
    if ((type != 0x10 && type != 0x12) || count == 1) {
        *out = gUseMsgs[type][index];
    } else if (type == 0x10) {
        *out = gUseMsgs[17][index];
    } else {
        *out = gUseMsgs[19][index];
    }
}

void StringObjectiveObjectsRemaining(char *buffer, const char *format, const char *plural, const char *single, int32_t done, int32_t total)
{
    int32_t remaining = total;
    if (done != total) {
        remaining = total - done;
    }
    if (remaining != total) {
        format = remaining >= 2 ? plural : single;
    }
    sprintf(buffer, format, remaining);
}

SfAddress StringSetUseMsg(int32_t id, int32_t info_index, int32_t type)
{
    typedef struct { uint8_t pad[0x2A]; uint8_t kind; uint8_t pad2[5]; int32_t link; uint8_t pad3[0x18]; } SfInfo;
    extern SfAddress gUseMsgs[];
    extern uint8_t *gameObjectsInfo_far[];
    extern SfAddress *gGobjArray_far[];
    extern SfAddress gStringTable[];
    extern uint8_t gWeaponInfo[];
    SfAddress msg = gUseMsgs[type * 4];
    uint8_t *target;
    int32_t link;
    int32_t n;
    if (type == 35) {
        link = ((SfInfo *)gameObjectsInfo_far[0])[info_index].link;
        if (link != -1) {
            if (((SfInfo *)gameObjectsInfo_far[0])[info_index].kind == 0x55)
                msg = gUseMsgs[33 * 4];
            else {
                target = (uint8_t *)gGobjArray_far[0][link];
                if (target != 0 && target[0x26] == 0xC)
                    msg = gStringTable[14];
            }
        }
    } else if (type == 16) {
        if ((n = gWeaponInfo[0x325]) >= 2)
            msg = gUseMsgs[17 * 4];
    } else if (type == 18) {
        if ((n = gWeaponInfo[0x349]) >= 2)
            msg = gUseMsgs[19 * 4];
    }
    return msg;
}
