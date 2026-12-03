#include "sf/recovered.h"

/* INIT.OVL routines recovered by agent ovl-a; names from SYPHON.MAP unless marked AUTHORED. */
void iFinishDoorInit(uint8_t *object)
{
    uint8_t *info;
    int16_t link = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 48);
    int32_t count = 1;
    if (link != -1) {
        SfAddress *gobjs = gGobjArray;
        info = gameObjectsInfo;
        do {
            uint8_t *gobj = (uint8_t *)(uintptr_t)gobjs[link];
            uint8_t *entry = (uint8_t *)(link * 76 + (uintptr_t)info);
            if (entry[42] == 91) {
                *(int16_t *)(info + *(int16_t *)(object + 2) * 76 + 72) = link;
                return;
            }
            if (gobj != 0 && gobj[38] != 8) {
                return;
            }
            if (++count >= 3) {
                return;
            }
            link = *(int32_t *)(entry + 48);
        } while (link != -1);
    }
}

int32_t CollisionDetectorCreate(SfAddress *detector, int32_t first, int32_t second, uint8_t *buffer)
{
    extern void CollisionDetectorInitParams(SfAddress detector, int32_t first, int32_t second);
    int32_t i;
    if (detector == 0 || (*detector = EGSMemMalloc(368)) == 0) {
        return 0;
    }
    *(SfAddress *)(uintptr_t)(*detector + 360) = EGSMemMalloc(72);
    for (i = 0; i < 18; i++) {
        if (buffer == 0) {
            ((SfAddress *)(uintptr_t)*(SfAddress *)(uintptr_t)(*detector + 360))[i] = EGSMemMalloc(168);
        } else {
            ((SfAddress *)(uintptr_t)*(SfAddress *)(uintptr_t)(*detector + 360))[i] =
                (SfAddress)(uintptr_t)(buffer + i * 168);
        }
    }
    CollisionDetectorInitParams(*detector, first, second);
    return 1;
}

void iSndLoadToSoundRam(int32_t slot, char *name, int32_t unused, SfHog *hog)
{
    extern SfAddress mSndBankList[];
    extern SfHog *mSndHogFile;
    extern char sndHeaderSuffix_80158D8C[];
    extern char sndBodySuffix_80158D90[];
    extern char *strcat(char *destination, const char *source);
    extern int32_t EGSHogGetBlockByName(SfHog *hog, const char *name, SfAddress *block);
    extern void snd_BankTransfer(SfAddress body, SfAddress header, uint32_t size, int32_t a, int32_t b);
    extern void snd_EndBankTransfer(SfAddress body);
    char path[16];
    uint32_t size;
    SfAddress header;
    SfAddress body;
    mSndBankList[slot] = 0;
    strcpy(path, name);
    strcat(path, sndHeaderSuffix_80158D8C);
    EGSHogGetBlockSize(hog, EGSHogGetIdByName(hog, path), &size);
    EGSHogGetBlockByName(hog, path, &header);
    strcpy(path, name);
    strcat(path, sndBodySuffix_80158D90);
    EGSHogGetBlockByName(mSndHogFile, path, &body);
    snd_BankTransfer(body, header, size, 0, 0);
    while (!snd_IsCurrentTransferComplete()) {
    }
    snd_EndBankTransfer(body);
    mSndBankList[slot] = body;
}

void SysInitMenuSoundBank(void)
{
    typedef struct { uint32_t word[5]; } SfPath20;
    extern SfPath20 menuSoundHeaderPath_80158DB0;
    extern SfPath20 menuSoundBodyPath_80158DC4;
    extern SfAddress mSndBankList[];
    extern int32_t SysLoadData(char *path, SfAddress *buffer, int32_t flags);
    extern void snd_BankTransfer(SfAddress first, SfAddress second, int32_t size, int32_t a, int32_t b);
    extern void snd_EndBankTransfer(SfAddress first);
    extern void snd_SetReverbType(int32_t type);
    extern void snd_SetReverbDepth(int32_t left, int32_t right);
    extern void snd_ResolveBankXREFS(void);
    union { SfPath20 literal; char text[32]; } path;
    SfAddress first;
    SfAddress second;
    SfAddress heap;
    int32_t size;
    path.literal = menuSoundHeaderPath_80158DB0;
    SysLoadData(path.text, &first, 0);
    heap = EGSMemGetHeap();
    path.literal = menuSoundBodyPath_80158DC4;
    size = SysLoadData(path.text, &second, 0);
    if (second != 0 && first != 0) {
        snd_BankTransfer(first, second, size, 0, 0);
        while (!snd_IsCurrentTransferComplete()) {
        }
        snd_EndBankTransfer(first);
        mSndBankList[5] = first;
    }
    EGSMemSetHeap(heap);
    snd_SetReverbType(3);
    snd_SetReverbDepth(6553, 6553);
    snd_ResolveBankXREFS();
}

int32_t EGSAnimSimpleCreate(SfAddress model, SfAddress source, uint32_t flags, uint8_t **out)
{
    extern uint8_t *FindMasterAnim(SfAddress model, uint8_t *anim, uint32_t flags);
    extern void EGSAnimInitBox(uint8_t *master, SfAddress model);
    uint8_t *master;
    if (model == 0) {
        return 1;
    }
    *out = (uint8_t *)(uintptr_t)EGSMemMalloc(28);
    master = FindMasterAnim(model, *out, flags);
    *(uint8_t **)(*out + 16) = master;
    if (!(flags & 0x1000000)) {
        EGSAnimInitBox(master, model);
    }
    *(SfAddress *)(master + 32) = model;
    (*out)[8] = 0;
    (*out)[9] = 64;
    (*out)[10] = 0;
    (*out)[11] = 0;
    *(SfAddress *)(*out + 12) = source;
    *(SfAddress *)(*out + 0) = 0;
    *(SfAddress *)(*out + 4) = 0;
    *(int16_t *)(*out + 20) = 0;
    *(SfAddress *)(*out + 24) = 0;
    return 0;
}

void iFinishWeaponCrateInit(uint8_t *object, int32_t kind)
{
    extern uint8_t *gameObjectsModelInfo;
    extern void UseObjectTeleportCameraSetup(uint8_t *object);
    extern void EGSAnimShowDetailDef(SfAddress anim);
    int16_t first;
    int16_t second;
    int32_t model;
    if (kind != 71) {
        UseObjectTeleportCameraSetup(object);
    } else {
        *(int32_t *)(object + 4) = -1;
    }
    PickupSetDataIDs(object[1], (uint16_t *)&first, (uint16_t *)&second);
    if (second == 0) {
        if (first != 0) {
            return;
        }
        object[0] |= 0x20;
        model = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76);
        if (*(uint8_t *)(uintptr_t)*(SfAddress *)(gameObjectsModelInfo + model * 20 + 4) != 0
            && (((uint8_t *)(uintptr_t)*(SfAddress *)(object + 8))[10] & 8)) {
            EGSAnimShowDetailDef(*(SfAddress *)(object + 8));
        }
    } else if (first != 0) {
        object[1] &= ~0x40;
    }
}

void FixupTerrain(void)
{
    extern int32_t gTerrSectorCount;
    extern uint8_t gCameraArray[];
    extern int32_t gNumTerrainDataBlocks;
    extern uint8_t *gTerrainCache;
    extern uint8_t *gTerrSector;
    extern void SectorActivated(int32_t index);
    extern void DeactivateCurrentTerrain(void);
    uint8_t *cameras = gCameraArray;
    int32_t i;
    for (i = 0; i < gTerrSectorCount; i++) {
        (cameras + i)[317] = 0;
    }
    for (i = 0; i < gNumTerrainDataBlocks; i++) {
        uint8_t *block = gTerrainCache + i * 20;
        uint8_t *sector = (uint8_t *)(uintptr_t)*(SfAddress *)(block + 4);
        int32_t mode = *(int32_t *)(block + 16);
        int32_t index = *(int32_t *)(block + 12);
        if (mode == 0 && *(SfAddress *)(uintptr_t)(*(SfAddress *)(sector + 16) + 32) == 0) {
            SectorActivated(index);
        }
        if (mode >= 2) {
            uint8_t *data = (uint8_t *)(uintptr_t)*(SfAddress *)(sector + 16);
            if (*(SfAddress *)(data + 32) == 0) {
                *(SfAddress *)(data + 32) = *(SfAddress *)(gTerrSector + index * 64 + 4) & 0x7FFFFFFF;
            }
        }
    }
    DeactivateCurrentTerrain();
}

void DOORObjInit(uint8_t *gobj, int32_t kind)
{
    extern void LevelCreateGOBJ(int32_t index, int32_t flags);
    extern void PathSetupEX(uint8_t *object, int32_t mode);
    extern void PathSetPositionToPoint(uint8_t *object, int32_t point);
    int32_t width;
    gobj[38] = 8;
    LevelCreateGOBJ(*(int16_t *)(gobj + 2), 0);
    ((uint8_t *)(uintptr_t)*(SfAddress *)(gobj + 8))[9] = 64;
    PathSetupEX(gobj, 1);
    if (*(SfAddress *)(gobj + 12)) {
        PathSetPositionToPoint(gobj, 0);
        gobj[1] |= 0x80;
    } else {
        gobj[1] &= 0x7F;
    }
    gobj[0] &= 0x96;
    gobj[1] &= 0xF8;
    gobj[0] &= 0xEF;
    if ((uint32_t)(kind - 17) >= 2) {
        gobj[36] |= 0x80;
        gobj[0] &= ~2;
    } else {
        gobj[0] |= 2;
    }
    *(int16_t *)(uintptr_t)(*(SfAddress *)(gobj + 24) + 8) = 0x7FFF;
    width = !(uint8_t)IsWideDoor(gobj) ? 6 : 15;
    gobj[1] = width | (gobj[1] & 0x80);
    *(int32_t *)(gobj + 4) = -1;
    if ((*(uint32_t *)gobj & 0x8002) == 0x8000) {
        gobj[0] &= 0x7F;
    }
}
