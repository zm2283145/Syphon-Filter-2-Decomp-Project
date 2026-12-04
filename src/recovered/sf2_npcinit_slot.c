#include "sf/recovered.h"

/* NPCInitSlot: SYPHON.MAP name by position (SF2 order NPCLosCheck, NPCInitSlot, NPCUninitSlot; same callee sequence TargetInitGobj, MovementGobjInit, MovementGobjInitCAS, PhysicsGobjBasicInit, CollisionGobjBasicInit, npcMovementGobjSetPathEndPoints, SysPostMessage, LevelGetPathInfo, npcFindPathPointLink, EGSFrameSetOrientation, EGSFrameGetOrientation). Binds an NPC gobj to slot 'slot': target, movement and movement-CAS blocks (target/moveInfo/moveCASInfo arrays, SYPHON.MAP names by reference order), physics/collision init, path end points, path-done message, initial facing towards the first path link, AI state defaults and the player position. Field names are authored.
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. */
typedef struct SfNpcInitInfo { uint32_t flags; uint32_t flags2; uint8_t *state; uint32_t mode; uint8_t pad_10[2]; uint8_t path; uint8_t pad_13[2]; uint8_t path_done; } SfNpcInitInfo; typedef struct SfNpcInitState { int32_t pos[4]; SfVector3Words12 orientation; uint8_t pad_1c[14]; int16_t h42; int16_t h44; int16_t h46; uint8_t pad_30[8]; uint8_t b56; int8_t b57; uint8_t b58; uint8_t pad_3b; uint8_t b60; } SfNpcInitState; typedef struct SfNpcInitWeapon { uint8_t pad_00[12]; uint8_t b12; uint8_t pad_0d[23]; } SfNpcInitWeapon; typedef struct SfNpcPathPoint { int16_t x, y, z; uint8_t pad_06[6]; } SfNpcPathPoint; void NPCInitSlot(uint8_t *gobj, int32_t slot)
{
    extern uint8_t target[][236];
    extern uint8_t moveInfo[][400];
    extern uint8_t moveCASInfo[][416];
    extern uint8_t *sObjectsInfo __asm__("gameObjectsInfo");
    extern SfNpcInitWeapon gWeaponInfo[];
    extern int32_t pcPos[];
    extern SfNpcPathPoint *pathInfo;
    extern void TargetInitGobj(uint8_t *gobj, uint8_t *target, int32_t mode);
    extern void MovementGobjInit(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d);
    extern void MovementGobjInitCAS(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f);
    extern void PhysicsGobjBasicInit(uint8_t *gobj, int32_t a, int32_t b);
    extern void CollisionGobjBasicInit(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern void npcMovementGobjSetPathEndPoints(uint8_t *gobj, int32_t a, int32_t b, int32_t c);
    extern void LevelGetPathInfo(int32_t id, int32_t *count, SfNpcPathPoint **path);
    extern int32_t npcFindPathPointLink(SfNpcPathPoint *path, int32_t point, int32_t a, int32_t b);
    extern void EGSFrameSetOrientation(void *frame, void *relative, int32_t *dir, int32_t mode);
    SfNpcInitInfo *npc = *(SfNpcInitInfo **)(gobj + 28);
    SfNpcInitState *state;

    npc->mode = (npc->mode & ~0xF00) | ((slot & 0xF) << 8);
    state = (SfNpcInitState *)(*(SfNpcInitInfo **)(gobj + 28))->state;
    TargetInitGobj(gobj, target[slot], 2);
    *(uint8_t **)(gobj + 12) = moveInfo[slot];
    MovementGobjInit(gobj, 0, 0, 0, 0);
    *(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) = moveCASInfo[slot];
    MovementGobjInitCAS(gobj, 30144, 0x18500, 4096, 819, 819, 0);
    PhysicsGobjBasicInit(gobj, -1, 1);
    CollisionGobjBasicInit(gobj, -32767, 0, 4096, -1, -1);
    *(*(uint8_t **)(gobj + 12) + 258) = 3;
    npcMovementGobjSetPathEndPoints(gobj, npc->path, npc->path, 0);
    if (npc->path == npc->path_done) {
        if (npc->flags & 0x18000000) {
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (((npc->path << 9) | *(int16_t *)(gobj + 2)) & 0xFFFF) | 0x90000, 0, 0, 0);
            (*(SfNpcInitInfo **)(gobj + 28))->flags = ((*(SfNpcInitInfo **)(gobj + 28))->flags | 0x20000) & ~0x800000;
            npc->flags &= ~0x10000000;
            npc->flags &= ~0x08000000;
        }
        npc->path_done = 255;
    }
    if ((npc->flags & 4) && npc->path == 0) {
        int32_t count;
        int32_t link;

        LevelGetPathInfo(*(int16_t *)(gobj + 2), &count, &pathInfo);
        link = npcFindPathPointLink(pathInfo, npc->path, 0, 0);
        if (link > 0) {
            int32_t a[4];
            int32_t dir[4];

            a[0] = pathInfo[0].x;
            a[1] = pathInfo[0].y;
            a[2] = pathInfo[0].z;
            dir[0] = pathInfo[link].x;
            dir[1] = pathInfo[link].y;
            dir[2] = pathInfo[link].z;
            dir[0] = a[0] - dir[0];
            dir[1] = 0;
            dir[2] = a[2] - dir[2];
            EGSFrameSetOrientation(*(void **)(*(uint8_t **)(gobj + 8) + 12), 0, dir, 0);
        }
    }
    npc->flags &= ~0x100;
    EGSFrameGetOrientation(*(SfFrame **)(*(uint8_t **)(gobj + 8) + 12), 0, &state->orientation);
    state->h44 = -1;
    state->b57 = -1;
    state->h46 = 0;
    state->h42 = 100;
    if (!((npc->mode & 0xF) - 2 < 2)) {
        state->b56 = 20;
    }
    state->b58 = gWeaponInfo[*(uint16_t *)(sObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F].b12;
    state->b60 = npc->path;
    state->pos[0] = pcPos[0];
    state->pos[1] = pcPos[1];
    state->pos[2] = pcPos[2];
    npc->flags |= 0x200;
}