#include "sf/recovered.h"

void particleProcessCamera2(void)
{
    extern void *camera;
    extern void *camera2;
    extern uint8_t *groupUpdateList;
    extern uint8_t player2UpdateFlag;
    extern void (*drawFunc[])(uint8_t *group);
    extern uint8_t *particleGroupPool;
    extern uint8_t *gPlayerInfo[];
    extern void EGSDisplaySetupTransformWorldToScreen(void *camera);
    extern void ParticleUpdateShell(uint8_t *group);
    int32_t i = 0;
    int32_t index;

    camera = camera2;
    EGSDisplaySetupTransformWorldToScreen(camera2);
    player2UpdateFlag = 1;
    if (groupUpdateList[0] != 255) {
        do {
            index = groupUpdateList[i];
            {
            uint8_t *group = particleGroupPool + index * 60;
            if (group[47] == 0) {
                int32_t type = *(int32_t *)(group + 56);
                if (type != 5 && drawFunc[type] != 0) {
                    if (type != 3)
                        drawFunc[type](group);
                } else if (*(int32_t *)(group + 52) == 5) {
                    ParticleUpdateShell(group);
                }
            }
            }
            if (index == groupUpdateList[i])
                i++;
        } while (groupUpdateList[i] != 255);
    }
    camera = **(void ***)(*(uint8_t **)(gPlayerInfo[0] + 32) + 224);
    player2UpdateFlag = 0;
}