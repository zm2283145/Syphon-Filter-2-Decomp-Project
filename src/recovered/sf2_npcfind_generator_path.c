#include "sf/recovered.h"

int32_t NPCFindGeneratorPath(int32_t generator, int32_t exclude)
{
    extern uint8_t *generatorInfoFar[] __asm__("generatorInfo");
    extern int16_t generatorSlotID;
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray");
    extern uint8_t *gameObjectsInfoFar[] __asm__("gameObjectsInfo");
    uint8_t *info = generatorInfoFar[0] + generator * 16;
    int32_t count = info[4];
    int32_t start = rand() % count;
    int32_t i, j, path, data;

    for (i = 0; i < count; i++) {
        path = i + start;
        if (path >= count)
            path -= count;
        if (path == exclude)
            continue;
        data = (*(int32_t **)(info + 8))[path];
        for (j = 0; j < 5; j++) {
            int32_t id = generatorSlotID + j;
            if (*(int16_t *)(*(uint8_t **)((uint8_t *)gGobjArrayFar[0][id] + 24) + 8) > 0
                && *(int32_t *)(gameObjectsInfoFar[0] + id * 76 + 44) == data)
                path = -1;
        }
        if (path >= 0)
            return path;
    }
    return -1;
}
