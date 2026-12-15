#include "sf/recovered.h"

/* VramSwap: SYPHON.MAP name (gTexturePageMap, gTextureCache); mVramSwapRect (gp 0x8011F1EC) is an authored name. Ported from SF3 main-b. gcc-2.7.2-psx. */
void VramSwap(uint8_t *texture)
{
    extern SfRectangleView mVramSwapRect;
    extern uint8_t gTexturePageMap[2][32];
    extern int32_t LoadImage(SfRectangleView *rect, SfAddress data);
    extern SfAddress sf_texture_cache __asm__("gTextureCache");
    SfRectangleView rect = mVramSwapRect;
    int32_t page = *(int32_t *)(texture + 0x18);
    int32_t x = page & 0x1F;
    int32_t y = page >> 5;
    int32_t other;

    if ((x & 0xF) < 6)
        other = x + 6;
    else
        other = x - 6;
    if ((x & 0xF) < 12) {
        gTexturePageMap[y][x] = 1;
        gTexturePageMap[y == 0][x] = 0;
        gTexturePageMap[0][other] = 0;
        gTexturePageMap[1][other] = 0;
    }
    if ((x & 0xF) < 6)
        x += 6;
    if (x >= 28)
        rect.height -= 32;
    rect.x = (x & 0xF) << 6;
    if (x >= 16)
        rect.y = 256;
    else
        rect.y = 0;
    LoadImage(&rect, sf_texture_cache);
}

int32_t GameSysFuzzyDistPt2Pt(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    return x + ((y + z) >> 2);
}

void FindBadCacheEntries(void)
{
    /* gLevData_far: authored alias of gLevData; the incomplete array keeps absolute LUI addressing. */
    extern uint8_t *gLevData_far[];
    extern uint8_t gPlayerInfo[];
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
    extern uint8_t FindSectorInNewMap(int16_t sector, uint8_t *map, uint32_t ignoreBreaks);
    extern void DeactivateSector(int32_t sector);
    int32_t i = 0;
    int32_t sector;
    uint8_t *map = gLevData_far[0] + (*(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) * 16 + 0x90);
    uint8_t *block;
    for (; i < gNumTerrainDataBlocks; i++) {
        block = gTerrainCache + i * 0x14;
        sector = *(int32_t *)(block + 12);
        if (*(int32_t *)(block + 16) <= 0 && sector != *(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) &&
            !FindSectorInNewMap(sector, map, 1)) {
            DeactivateSector(sector);
        }
    }
}

int32_t TerrainSectorIsCached(int32_t sector)
{
    typedef struct { int32_t a; int32_t data; int32_t b; int32_t c; int32_t state; } SfTerrainCache;
    extern uint8_t *gTerrSector;
    extern SfTerrainCache *gTerrainCache;
    extern int32_t gNumTerrainDataBlocks;
    int32_t i;
    sector = ((int32_t *)gTerrSector)[sector * 16];
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].data == sector && (gTerrainCache[i].state == 0 || gTerrainCache[i].state >= 2))
            return 1;
    }
    return 0;
}

/* AllocateFromTerrainCache (SYPHON.MAP name by position, SF2 prototype 0x8009CCB4 with the same references; one inline-asm break 255 where the prototype called EGSDebugAssert, listed in INLINE-ASM-FUNCTIONS.txt) */

/* AllocateFromTerrainCache (SYPHON.MAP name by position: SF2 prototype 0x8009CCB4 between FindBadCacheEntries and
 * StreamVramPage, same references). Allocates the terrain cache blocks a sector needs (sector byte +8 divided by
 * gSectorsPerBlock): returns 0 when the owner already holds a block still in use, -1 when it re-activated its own
 * inactive blocks; otherwise frees the oldest inactive blocks (posting a VRAM release message 0x26 for each block
 * with a VRAM slot) until enough are free, then claims free blocks for the owner, storing them through out, and
 * returns how many it claimed. Where the prototype called EGSDebugAssert, SF3 retail has a lone
 * 'break 0,255' instruction (no C equivalent), written as inline asm. Field names are authored. */
int32_t AllocateFromTerrainCache(int32_t owner, uint8_t *sector, void *out_arg)
{
#ifdef SF_PS1_MATCHING
#define TERRAIN_CACHE_ASSERT_BREAK() __asm__ volatile("break 255")
#else
#define TERRAIN_CACHE_ASSERT_BREAK() ((void)0)
#endif
    typedef struct SfTerrainCacheBlock {
        int32_t opaque_00;
        int32_t owner_04;
        uint8_t *sector_08;
        int32_t vram_0c;
        int32_t time_10;
    } SfTerrainCacheBlock;

    extern int32_t gSectorsPerBlock;

    extern int32_t gNumTerrainDataBlocks;

    extern SfTerrainCacheBlock *gTerrainCache;

    extern int32_t gTerrainCacheInactiveBlocks;

    extern int32_t gTerrainCacheFreeBlocks;

    extern void FindBadCacheEntries(void);
    SfTerrainCacheBlock **out = out_arg;
    SfTerrainCacheBlock *b;
    int32_t i;
    int32_t count;
    int32_t needed;
    int32_t left;
    int32_t oldest;
    uint8_t found;

    found = 0;
    needed = sector[8] / gSectorsPerBlock;
    count = 0;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].owner_04 == owner) {
            if (gTerrainCache[i].time_10 <= 0) return 0;
            if (gTerrainCache[i].time_10 >= 2) {
                found = 1;
                gTerrainCache[i].time_10 = 0;
                gTerrainCacheInactiveBlocks--;
            }
        }
    }
    if (found) return -1;
    if (gTerrainCacheInactiveBlocks < needed) {
        FindBadCacheEntries();
        if (gTerrainCacheInactiveBlocks < needed) TERRAIN_CACHE_ASSERT_BREAK();
    }
    while (gTerrainCacheFreeBlocks < needed) {
        oldest = 0x7FFFFFFF;
        for (i = 0; i < gNumTerrainDataBlocks; i++) {
            if (gTerrainCache[i].time_10 >= 2 && gTerrainCache[i].time_10 < oldest) oldest = gTerrainCache[i].time_10;
        }
        for (i = 0; i < gNumTerrainDataBlocks; i++) {
            b = &gTerrainCache[i];
            if (b->time_10 == oldest) {
                b->time_10 = 1;
                b->owner_04 = 0;
                if (b->vram_0c >= 0) SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (b->vram_0c & 0xFFFF) | 0x260000, 0, 0, 0);
                b->vram_0c = -1;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    left = needed;
    for (i = 0; left > 0; i++) {
        if (i >= gNumTerrainDataBlocks) return count;
        if (gTerrainCache[i].time_10 == 1) {
            left--;
            gTerrainCache[i].owner_04 = owner;
            gTerrainCache[i].sector_08 = sector;
            gTerrainCache[i].vram_0c = sector[9];
            gTerrainCache[i].time_10 = -1;
            out[count++] = &gTerrainCache[i];
            gTerrainCacheFreeBlocks--;
            gTerrainCacheInactiveBlocks--;
        }
    }
    return count;
}

void StreamVramPage(int32_t page, int32_t row)
{
    /* gTextureCache_near: authored scalar alias of gTextureCache (header declares an array); keeps GP-relative addressing. */
    extern SfAddress gTextureCache_near;
    extern uint8_t gVRAMMap[];
    extern void VramSwap(SfStreamRequestView *request);
    uint8_t *entry = gVRAMMap + row * 0x210 + page * 0x10;
    StreamRequest(gTextureCache_near, CdPosToInt(entry + 4), 16, 0, VramSwap, page + (row << 5));
    SysLoadTextureCacheOverlay(0, 0);
}

void SectorActivated(int32_t index)
{
    extern uint8_t *gTerrSector;
    extern uint8_t gTexturePageMap[][32];
    extern void StreamVramPage(int32_t, uint32_t);
    extern void GSAddAnim(uint8_t *);
    extern void HotboxInit(uint8_t *);
    uint8_t *sector = gTerrSector + (index << 6);
    uint8_t *terr = *(uint8_t **)(sector + 0);
    uint8_t *data = *(uint8_t **)(sector + 4);
    uint32_t pages = *(uint32_t *)(data + 0x88);
    uint32_t clut;
    uint8_t *map;
    int32_t i;
    *(uint8_t **)(*(uint8_t **)(terr + 0x10) + 0x20) = data;
    if (!(*(uint32_t *)(*(uint8_t **)(terr + 0x10) + 0x28) & 0x08000000))
        *(int16_t *)(data + 2) = index;
    clut = data[0] >> 4;
    for (i = 0; i < 32; i++, pages >>= 1) {
        if ((pages & 1) && gTexturePageMap[clut][i] == 0)
            StreamVramPage(i, clut);
    }
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (index & 0xFFFF) | 0x250000, 0, 0, 0);
    if (sector[0x3C] == 0)
        GSAddAnim(terr);
    HotboxInit(terr);
}

/* Names from the SF2 prototype SYPHON.MAP by position (SectorActivated .. FindSectorInNewMap): ClearTerrainCachePending (SF3 drops SF2's EGSDebugAssert), TerrainPartCallback, FlushedStreamCallback; globals gNumTerrainDataBlocks/gTerrainCache/gTerrainCacheFreeBlocks by the same SF2 references. */
void ClearTerrainCachePending(int32_t id)
{
    typedef struct SfTerrainCacheBlock {
        uint8_t pad_00[12];
        int32_t id_0c;
        int32_t pending_10;
    } SfTerrainCacheBlock;

    extern int32_t gNumTerrainDataBlocks;

    extern SfTerrainCacheBlock *gTerrainCache;

    extern int32_t gTerrainCacheFreeBlocks;
    int32_t i;

    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        if (gTerrainCache[i].id_0c == id) {
            if (gTerrainCache[i].pending_10 == 1) {
                gTerrainCacheFreeBlocks--;
            }
            gTerrainCache[i].pending_10 = 0;
        }
    }
}

void TerrainPartCallback(SfStreamRequestView *request)
{
    request->context = 0;
}

void FlushedStreamCallback(SfStreamRequestView *request)
{
    request->context = 0;
}

/* TerrainStreamCallback: SYPHON.MAP name by position (after FlushedStreamCallback) with the same SF2 references
 * (gTerrSector, gSectorsPerBlock, SectorActivated, EGSDisplayGetSectorBox, InitBxv, gGobjArray,
 * ObjectSetSectorLighting, ClearTerrainCachePending); port of SF3 main-b. Relocates the streamed
 * sector's 33 block offsets through its 4 cache-block addresses. */
void TerrainStreamCallback(SfStreamRequestView *request)
{
    extern SfTerrSectorEntry *gTerrSector;
    extern int32_t gSectorsPerBlock;
    extern void SectorActivated(int32_t sector);
    extern void EGSDisplayGetSectorBox(uint32_t *data, uint32_t box);
    extern void InitBxv(uint32_t box);
    extern void ObjectSetSectorLighting(int32_t sector);
    extern void ClearTerrainCachePending(int32_t id);
    int32_t sector = request->context;
    SfTerrSectorEntry *entry = &gTerrSector[sector];
    uint32_t *data = entry->blocks_04[0];
    uint8_t *model = entry->model_00;
    uint32_t block;
    int32_t i;

    for (i = 0; i < 4; i++) {
        data[35 + i] = (uint32_t)entry->blocks_04[i];
    }
    block = gSectorsPerBlock << 11;
    for (i = 0; i < 33; i++) {
        uint32_t offset = data[1 + i];
        uint32_t index = offset / block;
        uint32_t rest = offset % block;

        if (offset != (uint32_t)-1 && offset != 0) {
            data[1 + i] = data[35 + index] + rest;
        }
    }
    SectorActivated(sector);
    EGSDisplayGetSectorBox(data, *(uint32_t *)(model + 16));
    InitBxv(*(uint32_t *)(model + 16));
    if (gGobjArray) {
        ObjectSetSectorLighting(sector);
    }
    ClearTerrainCachePending(sector);
}

/* GabeSector: SYPHON.MAP name by position (between TerrainStreamCallback and FindSectorInNewMap); posts the
 * sector-exit message (0x14xxxx) for the camera gobj's old sector and the sector-enter message (0x13xxxx) for the new one. */
void GabeSector(int32_t sector)
{
    extern struct { uint8_t pad_00[0xE0]; uint8_t **camera_e0; } gPlayerInfo;
#define GABE_CAMERA_SECTOR (*(int16_t *)(*gPlayerInfo.camera_e0 + 0x1A0))

    if (GABE_CAMERA_SECTOR >= 0) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (GABE_CAMERA_SECTOR & 0xFFFF) | 0x140000, 0, 0, 0);
    }
    GABE_CAMERA_SECTOR = sector;
    if (GABE_CAMERA_SECTOR >= 0) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (GABE_CAMERA_SECTOR & 0xFFFF) | 0x130000, 0, 0, 0);
    }
#undef GABE_CAMERA_SECTOR
}

/* FindSectorInNewMap: SYPHON.MAP name; searches an 0xFF-terminated adjacency list (at most 14 entries). Ported from SF1 main-a. gcc-2.7.2-cdk. */
int32_t FindSectorInNewMap(int16_t sector, uint8_t * map, uint8_t flag)
{
    int32_t i = 0;
    for (;;) {
        int16_t v = *map;
        if (v == 0xFF || i == 14 || (flag == 0 && v == 0xFE))
            return 0;
        if (v == sector)
            return 1;
        map++;
        i++;
    }
}

/* TerrainGetCollisionSector (SYPHON.MAP; gp refs gTerrSectorCount, gTerrSector). Picks the terrain sector a game
 * object collides with from its per-sector hit counts (+0x13D): the best and second-best sectors; when the second
 * has at least two hits and the object's position (root frame translation, Y negated) is outside the best
 * sector's XZ box, the previous sector (+0x1A0) or the second one is kept instead. Stores the sector index and
 * its data pointer (+0x1A4). Port of the SF3 main-b draft; the box pointers are computed before x/z are copied. */
int16_t TerrainGetCollisionSector(uint8_t *gobj)
{
    typedef struct SfTerrPoint { int32_t x, y, z; } SfTerrPoint;
    typedef struct SfTerrSectorRec {
        int32_t *data_00;
        uint8_t pad_04[0x3C];
    } SfTerrSectorRec;
    extern int32_t gTerrSectorCount;
    extern SfTerrSectorRec *gTerrSector;
    SfTerrPoint point;
    uint8_t *frame;
    uint8_t *counts;
    int32_t *box1;
    int32_t *box2;
    int16_t prev;
    int32_t i, c;
    int32_t best_count, second_count, best, second;
    int32_t x, z;
    uint8_t in1, in2;

    frame = *(uint8_t **)(*(uint8_t **)(gobj + 0x9C) + 0xC);
    prev = *(int16_t *)(gobj + 0x1A0);
    point.x = *(int32_t *)(frame + 0x14);
    point.y = *(int32_t *)(frame + 0x18);
    point.z = *(int32_t *)(frame + 0x1C);
    point.y = -point.y;
    best = -1;
    best_count = 0;
    second = -1;
    second_count = 0;
    counts = gobj + 0x13D;
    for (i = 0; i < gTerrSectorCount; i++) {
        c = counts[i];
        if (best_count < c) {
            second_count = best_count;
            second = best;
            best_count = c;
            best = i;
        } else if (second_count < c && second != best) {
            second_count = c;
            second = i;
        }
    }
    if (second_count >= 2 && second >= 0) {
        box1 = (int32_t *)gTerrSector[best].data_00[4];
        box2 = (int32_t *)gTerrSector[second].data_00[4];
        x = point.x;
        z = point.z;
        in1 = x >= box1[0] && x < box1[4] && z >= box1[2] && z < box1[6];
        in2 = x >= box2[0] && x < box2[4] && z >= box2[2] && z < box2[6];
        if (!in1) {
            if (counts[prev])
                best = prev;
            else if (in2 || second == prev)
                best = second;
        }
    }
    *(int16_t *)(gobj + 0x1A0) = best;
    if (best >= 0)
        *(int32_t **)(gobj + 0x1A4) = gTerrSector[best].data_00;
    else
        *(int32_t **)(gobj + 0x1A4) = 0;
    return best;
}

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

/* SHReq (SYPHON.MAP): queue a 'hold' request for object id in gSHArray (id halfword + hold byte per entry), updating an
 * existing entry for the same id. A release (hold 0) is ignored for objects whose flag byte +0x27 bit 0 is set.
 * SF2 port of the SF3 sh_req.c; the parameter is declared uint32_t (as in recovered.h) and narrowed into a uint8_t local. */
void SHReq(int32_t id, uint32_t hold_)
{
    uint8_t hold = hold_;
    typedef struct SfSHEntry {
        int16_t id_00;
        uint8_t hold_02;
        uint8_t pad_03;
    } SfSHEntry;

    extern int32_t gSHCount;

    extern SfSHEntry gSHArray[];
    extern uint8_t **gGobjArray_far[] __asm__("gGobjArray");
    uint8_t *gobj = gGobjArray_far[0][id];
    int32_t unused[1];
    int32_t i;
    SfSHEntry *list;
    SfSHEntry *e;

    if (hold == 0 && (gobj[39] & 1))
        return;
    list = gSHArray;
    for (i = 0; i < gSHCount; i++) {
        if (list[i].id_00 == id) {
            list[i].hold_02 = hold;
            return;
        }
    }
    e = &gSHArray[gSHCount++];
    e->id_00 = id;
    e->hold_02 = hold;
}

void GSActivateGameObject(const uint8_t *object)
{
    SHReq(*(const int16_t *)(object + 2), 1);
}

void GSDeactivateGameObject(const uint8_t *object)
{
    if (!(object[39] & 1)) {
        SHReq(*(const int16_t *)(object + 2), 0);
    }
}

/* DeactivateCurrentTerrain (SYPHON.MAP; port of SF3 main-b): deactivates the player's sector and its neighbours\n * and switches off the shadows of their objects (SF2: camera data at gPlayerInfo+0xE0, player 2 at +0x55C). */
void DeactivateCurrentTerrain(void)
{
#define CURRENT_SECTOR (*(int16_t *)(*gPlayerCamera[0] + 0x1A0))
    extern uint8_t gPlayerInfo[];
    extern uint8_t *gLevData;
    extern SfActivationList *objActivationList;
    extern void DeactivateSector(int32_t index);
    extern uint8_t **gPlayerCamera[] __asm__("gPlayerInfo+0xE0");
    int32_t k = 0;
    int32_t n = 0;
    int32_t sector;
    int32_t i;
    SfActivationList *list;
    uint8_t *gobj;
    uint8_t *adjacent = gLevData + 0x6C;

    if (CURRENT_SECTOR == -1)
        return;
    do {
        sector = (adjacent + CURRENT_SECTOR * 16 + k)[0x24];
        if (sector == 0xFF || n == 14)
            sector = CURRENT_SECTOR;
        if (sector != 0xFE) {
            list = &objActivationList[sector];
            DeactivateSector(sector);
            for (i = 0; i < list->count_00; i++) {
                gobj = *(uint8_t **)(list->objects_04[i] + 0x34);
                if (gobj && gobj != *(uint8_t **)gPlayerInfo && gobj != *(uint8_t **)(gPlayerInfo + 0x55C) &&
                    **(int32_t **)(gobj + 8))
                    SHReq(*(int16_t *)(gobj + 2), 0);
            }
        }
        k++;
        n++;
    } while (sector != CURRENT_SECTOR);
}

/* ActivateSector: name from the SF2 prototype SYPHON.MAP (ported from SF3 main-b; callees AllocateFromTerrainCache, CdPosToInt, StreamRequest, TerrainPartCallback, TerrainStreamCallback and globals gTerrSector, gSectorMap, gSectorsPerBlock from the same MAP refs). Allocates terrain cache blocks for a sector, merges contiguous blocks and queues stream requests; the memory-stream flag is the SF2 MAP's gUsePCFiles. The block-count array is filled through a struct copy of a 4-halfword initialiser (retail lwl/lwr copy). */
void ActivateSector(int32_t index, uint8_t kind, uint8_t mode)
{
    extern SfAsTerr *gTerrSector;
    extern SfAsMap *gSectorMap;
    extern int32_t gSectorsPerBlock;
    extern uint8_t gUsePCFiles;
    extern int32_t AllocateFromTerrainCache(uint8_t *sector, SfAsMap *map, SfAddress **blocks);
    extern void SectorActivated(int32_t index);
    extern void TerrainPartCallback(SfStreamRequestView *request);
    extern void TerrainStreamCallback(SfStreamRequestView *request);
    SfAsTerr *terr = &gTerrSector[index];
    uint8_t *sector = terr->sector;
    SfAddress *blocks[4];
    SfAsCounts counts;
    SfAsMap *map;
    int32_t n;
    int32_t last;
    int32_t pos;
    int32_t i;

    terr->mode_3c = mode;
    if (*(int8_t *)(*(uint8_t **)(sector + 16) + 35) == -128) {
        goto activated;
    }
    map = &gSectorMap[index];
    n = AllocateFromTerrainCache(sector, map, blocks);
    if (n == 0) {
        return;
    }
    if (n < 0) {
        *(uint32_t *)(*(uint8_t **)(sector + 16) + 32) |= 0x80000000;
        SectorActivated(index);
        return;
    }
    last = n - 1;
    {
        SfAsCounts init;
        init.c[0] = gSectorsPerBlock;
        init.c[1] = gSectorsPerBlock;
        init.c[2] = gSectorsPerBlock;
        init.c[3] = gSectorsPerBlock;
        counts = init;
    }
    pos = CdPosToInt(map->loc);
    for (i = 0; i < n; i++) {
        terr->parts[i] = *blocks[i];
    }
    for (i = last; i > 0; i--) {
        if (*blocks[i - 1] + (gSectorsPerBlock << 11) == *blocks[i]) {
            counts.c[i - 1] += counts.c[i];
            counts.c[i] = 0;
            if (i == last) {
                last = i - 1;
                n--;
            }
        }
    }
    for (i = 0; i < n;) {
        if (counts.c[i] != 0) {
            StreamRequest(*blocks[i], pos, counts.c[i], kind, i < last ? TerrainPartCallback : TerrainStreamCallback, index);
        }
        i++;
        if (gUsePCFiles) {
            pos += gSectorsPerBlock << 11;
        } else {
            pos += gSectorsPerBlock;
        }
    }
    return;
activated:
    SectorActivated(index);
}

/* DeactivateSector: SYPHON.MAP name and globals; marks the sector's terrain cache blocks inactive/free, flushes its stream requests and deletes its animation (SF2 sector stride 64). Ported from SF1 main-a. gcc-2.7.2-psx. */
void DeactivateSector(int32_t index)
{
    extern uint8_t *gTerrSector;
    extern uint8_t *gTerrainCache;
    extern int32_t gNumTerrainDataBlocks;
    extern int32_t gTUTime;
    extern int32_t gTerrainCacheInactiveBlocks;
    extern int32_t gTerrainCacheFreeBlocks;
    typedef struct TerrainBlock { int32_t opaque_00; uint8_t *sector; int32_t opaque_08; int32_t owner; int32_t time; } TerrainBlock;
    extern int32_t GSDeleteAnim(uint32_t animation);
    uint8_t *sector = *(uint8_t **)(gTerrSector + index * 64);
    int32_t i;
    uint8_t *frame;
    int32_t flags;
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        TerrainBlock *block = &((TerrainBlock *)gTerrainCache)[i];
        if (block->sector == sector) {
            if (block->time == 0) {
                block->time = gTUTime;
                gTerrainCacheInactiveBlocks++;
            } else if (block->time < 0) {
                block->sector = 0;
                block->owner = -1;
                block->time = 1;
                gTerrainCacheInactiveBlocks++;
                gTerrainCacheFreeBlocks++;
            }
        }
    }
    FlushStreamRequests(index);
    frame = *(uint8_t **)(sector + 16);
    flags = *(int32_t *)(frame + 32);
    if ((flags >> 24) == -128)
        *(int32_t *)(frame + 32) = flags & 0x7fffffff;
    GSDeleteAnim((uint32_t)(uintptr_t)sector);
}

void GSAddAnim(SfAddress anim)
{
    extern uint8_t gCameraArray[];
    extern void EGSDisplayAddAnim(void *camera, SfAddress anim);
    EGSDisplayAddAnim(gCameraArray, anim);
}

void GSDeleteAnim(SfAddress anim)
{
    extern uint8_t gCameraArray[];
    extern void EGSDisplayDeleteAnim(void *camera, SfAddress anim);
    EGSDisplayDeleteAnim(gCameraArray, anim);
}

void iTerrainZoom(int32_t player, int32_t sector)
{
    extern uint8_t gPlayerInfo[];
    extern void SniperSetMode(int32_t, int32_t);
    extern void GabeSector(int32_t);
    extern void StreamSynchronous(void);
    extern void DeactivateCurrentTerrain(void);
    extern void TerrainUpdateActivation(int32_t);
    int32_t cur;
    SniperSetMode(player, 0);
    cur = *(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0);
    if (cur != sector) {
        if (cur != -1)
            DeactivateCurrentTerrain();
        GabeSector(sector);
        TerrainUpdateActivation(1);
    }
    StreamSynchronous();
}

void TerrainZoom(SfAddress gobj, uint32_t rotation, int32_t zoom, uint8_t force)
{
    extern uint8_t gPlayerInfo[];
    extern void SysStopXA(void);
    extern void MovementGobjTeleport(void);
    extern void MovementGobjRequestTeleport(void);
    extern void movementExecuteResetFunction_ByRotation(void (*function)(void), SfAddress gobj, uint32_t rotation, uint32_t c);
    extern void iTerrainZoom(SfAddress gobj, int32_t zoom);
    int32_t changed = *(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) != zoom;
    if (changed) {
        SysStopXA();
    }
    if (changed || force) {
        movementExecuteResetFunction_ByRotation(MovementGobjTeleport, gobj, rotation, 0);
    } else {
        movementExecuteResetFunction_ByRotation(MovementGobjRequestTeleport, gobj, rotation, 0);
    }
    if (changed) {
        iTerrainZoom(gobj, zoom);
    }
}

void TerrainZoomAndOrient(SfAddress gobj, uint32_t a, uint32_t b, int32_t zoom, uint8_t force)
{
    extern uint8_t gPlayerInfo[];
    extern void MovementGobjTeleport(void);
    extern void MovementGobjRequestTeleport(void);
    extern void movementExecuteResetFunction_ByDirection(void (*function)(void), SfAddress gobj, uint32_t a, uint32_t b, uint32_t c);
    extern void iTerrainZoom(SfAddress gobj, int32_t zoom);
    if (*(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) != zoom || force) {
        movementExecuteResetFunction_ByDirection(MovementGobjTeleport, gobj, a, b, 0);
    } else {
        movementExecuteResetFunction_ByDirection(MovementGobjRequestTeleport, gobj, a, b, 0);
    }
    if (*(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) != zoom) {
        iTerrainZoom(gobj, zoom);
    }
}

void TerrainFuckWithMyHead(uint32_t a, uint32_t b, uint32_t c)
{
    extern void MovementGobjTeleport(void);
    extern void movementExecuteResetFunction_ByDirection(void (*function)(void), uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    movementExecuteResetFunction_ByDirection(MovementGobjTeleport, a, b, c, 0);
}

void FixupEMDGameObject(uint8_t *data, uint8_t *sector)
{
    typedef struct { int16_t a; int16_t id; uint32_t ptrs[33]; uint32_t pad; uint8_t *pages[4]; } SfEMD;
    extern void EGSDisplayGetSectorBox(uint8_t *, int32_t);
    SfEMD *emd = (SfEMD *)data;
    uint32_t v;
    uint32_t page;
    int32_t i;
    if (emd->id != -1) {
        emd->id = -1;
        for (i = 3; i >= 0; i--)
            emd->pages[i] = (uint8_t *)emd + i * 0x4000;
        for (i = 0; i < 33; i++) {
            v = emd->ptrs[i];
            page = v >> 14;
            if (v != (uint32_t)-1 && v != 0 && (int32_t)v > 0)
                emd->ptrs[i] = (uint32_t)emd->pages[page] + (v & 0x3FFF);
        }
    }
    EGSDisplayGetSectorBox((uint8_t *)emd, *(int32_t *)(sector + 0x10));
}

void TerrainReplaceVram(uint8_t (*pages)[32])
{
    extern uint8_t gTexturePageMap[2][32];
    void StreamVramPage(int32_t x, int32_t y);
    int32_t streamed = 0;
    int32_t y;
    int32_t x;
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 32; x++) {
            if ((x & 15) < 12 && pages[y][x] != 0 && gTexturePageMap[y][x] == 0) {
                StreamVramPage(x, y);
                streamed++;
            }
        }
    }
    if (streamed != 0) {
        StreamSynchronous();
    }
}
