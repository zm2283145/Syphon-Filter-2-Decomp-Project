#include "sf/recovered.h"

/* npcMovementGobjSetPathEndPoints: SYPHON.MAP name (port of SF3's match). Copies the NPC path's start and end points
 * into the path-movement info (+344 of the movement data), marks it active / teleported and, when teleporting, moves the
 * NPC to the start point raised by 105. */
void npcMovementGobjSetPathEndPoints(char *npc, int from, int to, int teleport)
{
    typedef struct { int16_t x, y, z; int16_t pad[3]; } PathPoint;
    typedef struct { int32_t v[4]; } Vec4i;
    typedef struct {
        uint32_t low : 6;
        uint32_t active : 1;
        uint32_t teleported : 1;
    } PathFlags;
    extern void LevelGetPathInfo(int id, int32_t *info, PathPoint **path);
    extern void MovementGobjTeleport(char *gobj, void *position);
    extern void movementExecuteResetFunction_ByRotation(void (*reset)(char *, void *), char *gobj, int *position, int *rotation);
    Vec4i ends[2];
    int32_t info;
    PathPoint *path;
    uint8_t *pi;

    LevelGetPathInfo(*(int16_t *)(npc + 2), &info, &path);
    ends[0].v[0] = path[from].x;
    ends[0].v[1] = path[from].y;
    ends[0].v[2] = path[from].z;
    ends[1].v[0] = path[to].x;
    ends[1].v[1] = path[to].y;
    ends[1].v[2] = path[to].z;
    pi = *(uint8_t **)(*(uint8_t **)(npc + 12) + 344);
    ((PathFlags *)(pi + 64))->active = 1;
    ((PathFlags *)(pi + 64))->teleported = teleport;
    *(Vec4i *)(pi + 68) = ends[0];
    *(Vec4i *)(pi + 84) = ends[1];
    if (teleport) {
        ends[0].v[1] += 105;
        movementExecuteResetFunction_ByRotation(MovementGobjTeleport, npc, ends[0].v, 0);
    }
}

