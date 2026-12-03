#include "sf/recovered.h"

void ObjectRefMultiSYSPOSTMSG4Ex(short id, short from, unsigned char type, unsigned char message,
                                 uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7)
{
    short cur = id;
    unsigned char more = 1;

    do {
        cur = *(int *)(gameObjectsInfo + cur * 76 + 48);
        if (cur != -1) {
            uint8_t *g = (uint8_t *)gGobjArray[cur];
            if (g && g[38] == 4) {
                more = 0;
            }
            SysPostMessage(type, message, from, cur, arg4, arg5, arg6, arg7);
        } else {
            more = 0;
        }
    } while (more);
}
