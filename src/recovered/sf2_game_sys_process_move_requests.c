#include "sf/recovered.h"

void GameSysProcessMoveRequests(void)
{
    struct v4 { int32_t v[4]; };
    extern int16_t gPrevMoveRequestCount;
    extern int16_t gMoveRequestCount;
    extern uint8_t *gPrevMoveRequests[];
    extern uint8_t *gMoveRequests[];
    extern struct v4 sf_game_sys_zero_vector_8010910c;
    extern void GameSysMoveOther(uint8_t *gobj);
    int16_t i;

    for (i = 0; i < gPrevMoveRequestCount; i++) {
        uint8_t *gobj = gPrevMoveRequests[i];
        uint8_t *move = *(uint8_t **)(gobj + 12);
        int j;
        for (j = 0; j < gMoveRequestCount; j++) {
            if (gobj == gMoveRequests[j]) {
                move = 0;
                break;
            }
        }
        if (move != 0) {
            struct v4 zero = sf_game_sys_zero_vector_8010910c;
            *(struct v4 *)(move + 16) = zero;
            *(struct v4 *)(move + 80) = zero;
            *(struct v4 *)(move + 32) = zero;
            *(struct v4 *)(move + 96) = zero;
        }
    }
    for (i = 0; i < gMoveRequestCount; i++) {
        GameSysMoveOther(gMoveRequests[i]);
    }
}
