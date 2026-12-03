#include "sf/recovered.h"

void ObjectDoQuip(int id)
{
    extern void SysSoundQueueXA(int, int);
    extern void StringContactMeiXingMsg(void);
    SysSoundQueueXA(*(short *)(gameObjectsInfo + id * 76 + 0x4a), 0);
    StringContactMeiXingMsg();
}
