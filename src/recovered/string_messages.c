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
