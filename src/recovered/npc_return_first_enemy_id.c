#include "sf/recovered.h"

extern uint8_t sf3_enemy_npc_iteration_cursor;
extern int32_t npcReturnNextEnemyNPCID(SfAddress object);

int32_t npcReturnFirstEnemyNPCID(SfAddress object)
{
    sf3_enemy_npc_iteration_cursor = 0;
    return npcReturnNextEnemyNPCID(object);
}
