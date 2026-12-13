#include "sf/recovered.h"

/* The camera field and primary-player aliases retain independent absolute loads.
 * Loop-local counters preserve the separate lifetimes of the three map walks. */
void TerrainUpdateActivation(uint8_t force)
{
    typedef struct {
        int16_t id;
        uint8_t hold, pad;
    } Request;
    typedef struct {
        int count;
        uint8_t **entries;
    } List;
    extern uint8_t gCameraArray[];
    extern uint8_t *cameraView[], *cameraNodes[];
    extern int16_t cameraSector[], activeSector[];
    extern uint8_t *gPlayerInfo[], *gOtherPlayerInfo[], *primaryPlayer[];
    extern uint8_t multiplayer[] __asm__("gMultiPlayerFlag");
    extern uint8_t **objects[] __asm__("gGobjArray");
    extern uint8_t *gLevData[];
    extern int D_8011F634[], gLevelGameObjCount[];
    extern List *objActivationList[];
    extern int gSHCount, gTUTime;
    extern uint8_t gForceStream, gStreamEnabled;
    extern SfAsTerr *gTerrSector;
    extern Request gSHArray[];
    extern int EGSDisplayGetFuzzyFoggedOutDistance(void);
    extern void ActivateSector(int32_t, uint8_t, uint8_t);
    extern int16_t TerrainGetCollisionSector(uint8_t *);
    extern void FindBadCacheEntries(void);
    extern int FindSectorInNewMap(int16_t, uint8_t *, uint8_t);
    extern void DeactivateSector(int);
    extern int NPCActivationOK(int);
    extern int EGSDisplayAddAnim(char *, SfAddress *);
    extern int EGSDisplayDeleteAnim(uint8_t *, uint8_t *);
    extern void ObjectTurnOnString(int16_t *);
    extern void ObjectTurnOffString(int16_t *);
#define PTR(p, n) (*(uint8_t **)((p) + (n)))
#define H(p, n) (*(int16_t *)((p) + (n)))
#define W(p, n) (*(int32_t *)((p) + (n)))
#define SECTOR H(gCameraArray, 416)
#define POSITION(v, model)                                                                                 \
    {                                                                                                      \
        uint8_t *frame = PTR(model, 12);                                                                   \
        v[0] = W(frame, 20);                                                                               \
        v[1] = W(frame, 24);                                                                               \
        v[2] = W(frame, 28);                                                                               \
        v[1] = -v[1];                                                                                      \
    }
#define RANGE(obj) ((obj)[37] ? (obj)[37] << 5 : *D_8011F634)
    int32_t camera[4], pos[4];
    uint8_t *view = *cameraView;
    int16_t old = *cameraSector;
    uint8_t done = 0, multi = *multiplayer;
    int16_t current;
    uint8_t *map, *node;
    int i, tick;
    *D_8011F634 = EGSDisplayGetFuzzyFoggedOutDistance();
    if (force) {
        /* Literal byte store through the compiler's reload temporary. */
        __asm__ volatile("" : : : "memory");
        __asm__ volatile("sb %1,%0" : "=m"(gForceStream) : "r"(1));
    }
    {
        uint8_t *frame = PTR(view, 12);
        camera[0] = W(frame, 20);
        camera[1] = W(frame, 24);
        ++gTUTime;
        camera[2] = W(frame, 28);
        camera[1] = -camera[1];
    }
    if (gForceStream) {
        current = *activeSector;
        ActivateSector(current, gForceStream, 0);
        SECTOR = -1;
    } else
        current = TerrainGetCollisionSector(gCameraArray);
    if (gStreamEnabled) {
        uint8_t mode;
        if (current < 0)
            return;
        mode = 0;
        /* Retail tests a constant zero between the force and sector checks. */
        if (force || ({
                register int refresh __asm__("$2") = 0;
                __asm__("" : "=r"(refresh) : "0"(refresh));
                refresh;
            }) ||
            current != old) {
            uint8_t *prior = *gLevData + 144 + old * 16;
            uint8_t *next = *gLevData + 144 + current * 16;
            if (old >= 0) {
                int16_t id;
                int i, j;
                if (SECTOR >= 0)
                    FindBadCacheEntries();
                i = 0;
                do {
                    id = *prior;
                    if (id == 255 || i == 14)
                        id = old;
                    if (id != 254 && !(uint8_t)FindSectorInNewMap(id, next, 0) && id != current) {
                        List *list = &(*objActivationList)[id];
                        DeactivateSector(id);
                        for (j = 0; j < list->count; ++j) {
                            uint8_t *obj = PTR(list->entries[j], 52);
                            int index = H(obj, 2);
                            if (index != H(*gPlayerInfo, 2) &&
                                (!*multiplayer || index != H(*gOtherPlayerInfo, 2)) && PTR(PTR(obj, 8), 0))
                                SHReq(index, 0);
                        }
                    }
                    ++prior;
                    ++i;
                } while (id != old);
            }
            {
                int i;
                ActivateSector(current, gForceStream, 0);
                for (i = 0; i < 14; ++i, ++next) {
                    int16_t id = *next;
                    if (id == 255)
                        break;
                    if (id == 254)
                        mode = 1;
                    else if (!PTR(gTerrSector[id].sector, 0))
                        ActivateSector(id, gForceStream, mode);
                }
            }
        }
    }
    map = *gLevData + 144 + current * 16;
    tick = gTUTime;
    {
        int i, j;
        for (i = 0;; ++map, ++i) {
            int16_t id = *map;
            List *list;
            if (id == 254 || id == 255 || i == 14) {
                done = 1;
                id = current;
            }
            {
                register int number __asm__("$4") = id;
                list = &(*objActivationList)[number];
                __asm__("" : "=r"(list) : "0"(list) : "memory");
                if (!gStreamEnabled)
                    done = 1;
                else if (PTR(gTerrSector[number].sector, 0)) {
                    uint8_t *sector = gTerrSector[number].sector;
                    for (j = 0; j < list->count; ++j) {
                        uint8_t *obj = PTR(list->entries[j], 52);
                        uint8_t *model;
                        int distance, limit;
                        if (!obj || (!(obj[39] & 4) && obj[38] != 2 && (j & 1) == (tick & 1)))
                            continue;
                        model = PTR(obj, 8);
                        if (!model)
                            continue;
                        POSITION(pos, model);
                        distance = GameSysFuzzyDistPt2Pt(camera, pos);
                        limit = RANGE(obj);
                        if (!PTR(model, 4))
                            PTR(model, 4) = sector;
                        if (multi)
                            SHReq(H(obj, 2), !(obj[39] & 2));
                        else if (model && !(obj[39] & 2) && (distance <= limit || (obj[39] & 1)))
                            SHReq(H(obj, 2), 1);
                        else if (obj != *gPlayerInfo && obj != *gOtherPlayerInfo && model && PTR(model, 0))
                            SHReq(H(obj, 2), 0);
                    }
                }
            }
            if (!done)
                continue;
            for (node = *cameraNodes; node; node = PTR(node, 8)) {
                int flags = H(PTR(node, 0), 20);
                if (flags & 0x2000) {
                    uint8_t *obj = (*objects)[flags & 1023];
                    if (obj[36] & 64)
                        SysPostMessage(9, 2, 0xfffe, H(obj, 2), 0, 0, 0, 0);
                }
            }
            break;
        }
    }
    if (multi || !force) {
        for (i = 0; i < gSHCount; ++i) {
            Request *req = &gSHArray[i];
            int id = req->id;
            uint8_t *obj = (*objects)[id];
            uint8_t *model = PTR(obj, 8);
            if (id == H(*gPlayerInfo, 2) || (*multiplayer && id == H(*gOtherPlayerInfo, 2)) || id < 0 ||
                id >= *gLevelGameObjCount)
                continue;
            if (req->hold) {
                uint8_t ok;
                if (PTR(model, 0))
                    continue;
                ok = 0;
                if (obj[38] == 2)
                    ok = NPCActivationOK(H(obj, 2));
                if (obj == *primaryPlayer || obj == *gOtherPlayerInfo || (obj[38] == 2 && !ok))
                    continue;
                if (obj[36] & 2) {
                    SysPostMessage(5, 1, 0xfffe, req->id, 0, 0, 0, 0);
                    if ((obj[39] & 64) && obj[38] != 2)
                        ObjectTurnOnString((int16_t *)obj);
                }
                EGSDisplayAddAnim((char *)gCameraArray, (SfAddress *)model);
            } else if (PTR(model, 0)) {
                uint8_t remove = 1;
                if (!multi && !(obj[39] & 2) && (obj[1] & 128) && (obj[38] == 7 || obj[38] == 17)) {
                    int distance;
                    POSITION(pos, model);
                    distance = GameSysFuzzyDistPt2Pt(camera, pos);
                    remove = RANGE(obj) < distance;
                }
                if (remove) {
                    if (obj[36] & 4) {
                        SysPostMessage(4, 4, 0xfffe, req->id, 0, 0, 0, 0);
                        if ((obj[39] & 64) && obj[38] != 2)
                            ObjectTurnOffString((int16_t *)obj);
                    }
                    EGSDisplayDeleteAnim(gCameraArray, model);
                    if (obj[39] & 8)
                        obj[39] = (obj[39] & ~8) | 2;
                }
            }
        }
        gSHCount = 0;
    }
    /* Keep the multiplayer snapshot live through the request count reset. */
    __asm__("" : : "r"(multi) : "memory");
    if (gForceStream) {
        StreamSynchronous();
        gForceStream = 0;
    }
#undef PTR
#undef W
#undef H
#undef SECTOR
#undef POSITION
#undef RANGE
}
