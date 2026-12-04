#include "sf/recovered.h"

/* NPCDeactivate: SYPHON.MAP name by position (SF2 order NPCActivate, NPCDeactivate, NPCDeactivateImmediate; same callee sequence NPCRadarRemove, CASReset, NPCGetGeneratorIndex, EGSDisplayHMDCache, MovementRemoveGobj, WeaponDrop, CobjRemove*, NPCSetLOSFirstSeen, NPCListDelete, NPCPutFireOnNPCHide, TargetAcquire, npcFreeGrenade). Deactivates an active NPC (SF2 retail: no level-18 weapon-drop special case; the alert message goes to gNPCNightVisionStringsGobjID while gNPCNightVisionStringsOn is set; the gobj flag at +39 is set only for generator count -1): posts the alert message, clears pop/all-clear/aim ids, removes radar/collision/movement, drops its weapon, frees the generator slot, calls mNPCDeactivateCallback, decrements NPCNumActive. The player pointer is read through two declarations of gPlayerInfo so the second load is not CSEd (retail reloads it). Ported from the SF3 main-b match. */
typedef struct SfNpcDeactInfo { uint32_t flags; uint32_t flags2; } SfNpcDeactInfo; typedef struct SfNpcDeactGenerator { uint32_t active : 11; uint32_t rest : 21; uint8_t pad_04[12]; } SfNpcDeactGenerator; void NPCDeactivate(int32_t id)
{
    extern uint8_t **sGobjArray __asm__("gGobjArray");
    extern uint8_t *sObjectsInfo __asm__("gameObjectsInfo");
    extern SfNpcDeactGenerator *sGenerators __asm__("generatorInfo");
    extern uint8_t *sPlayer __asm__("gPlayerInfo");
    extern uint8_t *sPlayerB __asm__("gPlayerInfo");
    extern int32_t gParachuteSystemGobjID;
    extern int16_t gNPCNightVisionStringsGobjID;
    extern uint8_t gNPCNightVisionStringsOn;
    extern int16_t NPCPopRemoveID;
    extern int16_t playAllClearID;
    extern int16_t aimID;
    extern uint8_t NPCNumActive;
    extern uint8_t npcDeathfallScreamFlag;
    extern void (*sDeactivateCallback)(int16_t id) __asm__("mNPCDeactivateCallback");
    extern void NPCRadarRemove(int32_t id);
    extern void CASReset(int32_t id);
    extern int32_t NPCGetGeneratorIndex(int32_t id);
    extern void EGSDisplayHMDCache(uint8_t *model, int32_t mode);
    extern void MovementRemoveGobj(uint8_t *gobj);
    extern void WeaponDrop(uint8_t *gobj, int32_t mode);
    extern void CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj);
    extern void NPCSetLOSFirstSeen(uint8_t *gobj, int32_t seen);
    extern void NPCListDelete(uint8_t *gobj);
    extern void NPCPutFireOnNPCHide(int32_t id);
    extern void SysStopGobjXA(int32_t id);
    extern void TargetAcquire(uint8_t *player, int32_t mode);
    extern void npcFreeGrenade(uint8_t *gobj);
    uint8_t *gobj = sGobjArray[id];
    SfNpcDeactInfo *npc = *(SfNpcDeactInfo **)(gobj + 28);
    uint32_t flags;

    if (npc == 0 || !(npc->flags & 0x80)) {
        return;
    }
    if (gNPCNightVisionStringsGobjID != -1 && gNPCNightVisionStringsOn) {
        SysPostMessage(4, 5, id, gNPCNightVisionStringsGobjID, 0, 0, 0, 0);
    }
    if (NPCPopRemoveID == id) {
        NPCPopRemoveID = -1;
    }
    NPCRadarRemove(id);
    if ((npc->flags2 & 0x400) && *(uint8_t **)(*(uint8_t **)(gobj + 12) + 388)) {
        SysPostMessage(17, 5, id, gParachuteSystemGobjID, 0, 0, 0, 0);
        CASReset(id);
    }
    if (npc->flags & 4) {
        *(int32_t *)(sObjectsInfo + id * 76 + 44) = 0;
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0) {
            sGenerators[NPCGetGeneratorIndex(id)].active++;
        }
    }
    EGSDisplayHMDCache(*(uint8_t **)(gobj + 8), 0);
    MovementRemoveGobj(gobj);
    WeaponDrop(gobj, 0);
    CobjRemoveBulletCollisionBoxGobj(gobj);
    if (npc->flags & 0x8000) {
        CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
        npc->flags &= ~0x8000;
    }
    NPCSetLOSFirstSeen(gobj, 0);
    NPCListDelete(gobj);
    flags = npc->flags;
    npc->flags = flags & ~0x80;
    if (flags & 2) {
        NPCPutFireOnNPCHide(id);
    }
    if (!(npc->flags & 4) && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) == -1) {
        gobj[39] |= 2;
    }
    if (playAllClearID == id) {
        playAllClearID = -1;
    }
    if (npc->flags2 & 0x80000000) {
        SysStopGobjXA(id);
        npcDeathfallScreamFlag = 0;
        npc->flags2 &= 0x7FFFFFFF;
    }
    if (sDeactivateCallback) {
        sDeactivateCallback(id);
    }
    if (id == **(int16_t **)(sPlayerB + 20)) {
        TargetAcquire(sPlayer, 2);
    }
    npcFreeGrenade(gobj);
    if (id == aimID) {
        aimID = -1;
    }
    NPCNumActive--;
}