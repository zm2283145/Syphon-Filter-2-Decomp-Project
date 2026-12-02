#include "sf/recovered.h"

int32_t iPathSetupEX(uint8_t *object, uint8_t useGate, uint8_t initialize)
{
    extern void InitCallee_8002D3A8(int16_t id, SfAddress *path, SfAddress *data);
    extern void InitCallee_80066B18(uint8_t *object);
    SfAddress path;
    SfAddress data = 0;
    if (*(SfAddress *)(object + 0xC)) {
        return 1;
    }
    InitCallee_8002D3A8(*(int16_t *)(object + 2), &path, &data);
    if (!data || !path) {
        return 1;
    }
    if (useGate && *(int32_t *)(uintptr_t)data < 2) {
        return 1;
    }
    *(SfAddress *)(uintptr_t)(data + 4) = data + 8;
    if (initialize) {
        SfAddress state;
        SfAddress savedPath;
        InitCallee_80066B18(object);
        state = *(SfAddress *)(object + 0xC);
        savedPath = path;
        *(SfAddress *)(uintptr_t)(state + 0x124) = 0;
        *(SfAddress *)(uintptr_t)(state + 0x128) = 0;
        *(SfAddress *)(uintptr_t)(state + 0x140) = savedPath;
    }
    return 1;
}
