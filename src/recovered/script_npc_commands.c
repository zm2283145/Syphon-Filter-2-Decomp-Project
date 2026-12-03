#include "sf/recovered.h"

void ssNpcRadarBlink(void)
{
}

void ssNpcSetVisibilityDistances(uint32_t clueless, uint32_t combat)
{
    extern uint32_t npcCluelessVisibilityOverride[];
    extern uint32_t npcCombatVisibilityOverride[];
    npcCluelessVisibilityOverride[0] = (uint16_t)clueless;
    npcCombatVisibilityOverride[0] = combat;
}

void ssNpcSurrender(uint32_t npc)
{
    extern void NPCSetSurrenderFlag(uint32_t npc);
    NPCSetSurrenderFlag((uint16_t)npc);
}

void ssNpcSetOnFire(uint32_t npc)
{
    extern void NPCPutFireOnNPCMove(uint32_t npc);
    NPCPutFireOnNPCMove((uint16_t)npc);
}

void ssNpcChangeWeapon(uint32_t npc, uint32_t weapon)
{
    extern void NPCChangeWeapon(uint32_t npc, uint32_t weapon);
    NPCChangeWeapon((uint16_t)npc, weapon);
}

void ssNpcActivateImmediate(uint32_t npc)
{
    extern void NPCActivateImmediate(uint32_t npc);
    NPCActivateImmediate((uint16_t)npc);
}

void ssNpcRadarVisible(uint32_t npc)
{
    extern void NPCRadarAdd(uint32_t npc);
    NPCRadarAdd((uint16_t)npc);
}

void ssNpcFakeChangeWeapon(uint32_t npc, uint32_t weapon)
{
    *(uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc] = weapon;
}

void ssNpcCASAction(uint32_t npc, uint32_t action)
{
    extern void CASRequestAction(uint32_t npc, uint32_t action);
    CASRequestAction((uint16_t)npc, action);
}

void ssNpcBeating(uint32_t npc)
{
    extern void CASRequestAction(uint32_t npc, uint32_t action);
    CASRequestAction((uint16_t)npc, 1);
}

void ssMonitorLink(uint32_t npc, uint32_t link)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    *(uint32_t *)(object + 4) = link;
}
