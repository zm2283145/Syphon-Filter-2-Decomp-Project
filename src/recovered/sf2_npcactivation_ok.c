#include "sf/recovered.h"

int NPCActivationOK(int id)
{
    extern int16_t NPCPopRemoveID;
    extern int16_t NPCPopAddID;
    extern uint32_t gExeTick_l[] __asm__("gExeTick");
    extern uint32_t deactivatedIDTick;
    extern uint8_t *gGobjArray_l[] __asm__("gGobjArray");
    extern uint8_t NPCNumActive;
    extern uint8_t NPCEndActivationFlag;
    extern int16_t generatedID;
    extern uint8_t *gLevData_l[] __asm__("gLevData");
    extern void LevelGetPathInfo_l(int id, int32_t *a, int32_t *path) __asm__("LevelGetPathInfo");
    extern void NPCTryToDeactivate_l(int a, int id) __asm__("NPCTryToDeactivate");
    int ok = 1;
    uint8_t *g;
    uint8_t numActive;
    int32_t info;
    int32_t path;

    if (NPCPopRemoveID >= 0) {
        return 0;
    }
    if (NPCPopAddID >= 0) {
        if (NPCPopAddID != id && gExeTick_l[0] - deactivatedIDTick < 5) {
            return 0;
        }
        NPCPopAddID = -1;
    }
    g = (*(uint8_t ***)gGobjArray_l)[id];
    if (**(uint32_t **)(g + 28) & 8) {
        return 1;
    }
    numActive = NPCNumActive;
    LevelGetPathInfo_l(id, &info, &path);
    if (path != 0) {
        if (NPCEndActivationFlag) {
            return 0;
        }
        if (generatedID == id) {
            generatedID = -1;
        } else {
            int16_t n = *(int16_t *)(*(uint8_t **)(g + 24) + 8);
            if (!(n > 0 || n == -2)) {
            deny:
                g[39] |= 2;
                return 0;
            }
            if (numActive >= *(int16_t *)((*(uint8_t **)gLevData_l) + 82)) {
                if (NPCPopRemoveID < 0) {
                    NPCTryToDeactivate_l(0, id);
                }
                ok = 0;
            }
        }
    } else {
        goto deny;
    }
    if (ok && !(**(uint32_t **)(g + 28) & 4)) {
        NPCNumActive++;
    }
    return ok;
}
