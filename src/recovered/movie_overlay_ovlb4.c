#include "sf/recovered.h"

int32_t movieCardResultCode(int32_t status)
{
    int32_t result = 0;
    switch (status) {
    case 0:
        break;
    case 2:
        result = 1;
        break;
    default:
        result = status | 0x8000;
        break;
    case 4:
        result = 3;
        break;
    case 1:
        result = 2;
        break;
    }
    return result;
}
void movieCardMakeDeviceName(int32_t port, char *name)
{
    extern const struct SF2CardDeviceName {
        char text[6];
    } movieCardDeviceNameTemplate;
    *(struct SF2CardDeviceName *)name = movieCardDeviceNameTemplate;
    name[2] = port / 16 + '0';
    name[3] = port % 16 + '0';
}

