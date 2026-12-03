#include "sf/recovered.h"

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
