#include "sf/recovered.h"

/* INIT +0x9B38. Build the action and animation lookup tables and count
 * the nonnegative steps in each assigned animation sequence. */
void CASInitOnceOnly(void)
{
    typedef struct { int16_t id; uint8_t rest[30]; } Anim;
    typedef struct {
        int16_t id, seq;
        uint8_t pad[5], count, rest[38];
    } Action;
    typedef struct { int16_t id; uint8_t rest[18]; } Step;
    extern Anim *gCASAnimDataList[], *gCASAnimData, casAnimations[];
    extern Action *gCASActionDataList[], *gCASActionData, casActions[];
    extern Step *gCASAnimSeqList[];
    int i;
    register int j __asm__("$4");
    register Action *action __asm__("$5");
    uint8_t frame[32]; /* Retail reserves 32 bytes without accessing them. */

    gCASActionData = casActions;
    gCASAnimData = casAnimations;
    for (i = 184; i >= 0; --i)
        gCASAnimDataList[i] = 0;
    for (i = 0; gCASAnimData[i].id != -1; ++i)
        gCASAnimDataList[gCASAnimData[i].id] = &gCASAnimData[i];

    for (i = 0; i < 149; ) {
        register Action *entry __asm__("$3");
        gCASActionDataList[gCASActionData[i].id] = &gCASActionData[i];
        entry = &gCASActionData[i];
        action = entry;
        /* Preserve the live table entry across the pointer copy. */
        __asm__ volatile ("" : : "r"(entry));
        action->count = 0;
        if (action->seq != -1) {
            j = 0;
            if (gCASAnimSeqList[action->seq][j].id < 0) {
                /* Retain the separate empty-sequence exit. */
                __asm__ volatile ("");
                i++;
                continue;
            } else {
                register Step *step __asm__("$3");
                do {
                    j++;
                    step = gCASAnimSeqList[action->seq] + j;
                } while (step->id >= 0);
                action->count = j;
            }
        }
        i++;
    }
}

void AckVram(void)
{
    extern uint8_t vramLoaded;
    vramLoaded = 1;
}

/* init_09CB0: Clears the texture page map and, for each of the two level texture files found on CD, fills the VRAM map with their sector positions. */
void init_09CB0(void)
{
    extern int16_t D_8011F1E0;
    extern void sf_func_800A3B90(void);
    extern int sprintf(char *, const char *, ...);
    extern SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name);
    extern int32_t CdPosToInt(const uint8_t *position);
    extern uint8_t *CdIntToPos(int32_t sector, uint8_t *position);
    extern char *gLevelNames[];
    extern int16_t gSysInfo;
    extern uint8_t gTexturePageMap[2][32];
    extern uint8_t gVRAMMap[2][33][16];
    extern char D_80136BB4[];
    extern char D_80158BB0[];
    extern char D_80158BC4[];
    extern char D_80158BC8[];
    SfCdFileInfo file;
    int32_t row, i, sector;
    SfCdFileInfo *found;
    char *suffix;

    D_8011F1E0 = 0;
    sf_func_800A3B90();
    for (row = 0; row < 2; row++) {
        for (i = 31; i >= 0; i--)
            gTexturePageMap[row][i] = 0;
        sprintf(D_80136BB4, D_80158BB0, gLevelNames[gSysInfo], row ? D_80158BC4 : D_80158BC8);
        found = EGSFileSearchCD(&file, D_80136BB4);
        if (found) {
            D_8011F1E0++;
            sector = CdPosToInt((const uint8_t *)found) + 1;
            for (i = 0; i < 33; i++) {
                int32_t s = sector + i * 16;
                uint8_t *e = gVRAMMap[row][i];
                *(int32_t *)e = 0;
                CdIntToPos(s, e + 4);
                e[9] = i;
                e[10] = i;
            }
        }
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

void SetupTerrain(int32_t sectorsPerBlock, uint8_t preload)
{
    typedef struct {
        uint32_t pad_00;
        int32_t count;
        uint32_t range_offset, names_offset, data_offset;
    } TerrainHeader;
    typedef struct {
        char *name;
        uint8_t cd[4];
        uint8_t blocks, sector, source_sector, pad_0b;
        uint16_t data_size;
        uint16_t pad_0e;
    } SectorInfo;
    typedef struct {
        uint32_t address;
        uint8_t *model;
        SectorInfo *info;
        int32_t sector, state;
    } CacheBlock;
    extern int32_t gSectorsPerBlock, gTerrSectorCount, gNumTerrainDataBlocks;
    extern int32_t terrainLoadMode, terrainFreeBlocks, terrainAvailableBlocks;
    extern SectorInfo *terrainSectorInfo;
    extern SfTerrSectorEntry *gTerrSector;
    extern TerrainHeader *terrainHeader;
    extern CacheBlock *terrainCache;
    extern uint32_t terrainCacheBase;
    extern uint8_t *terrainLevelData, *terrainResource;
    extern uint8_t terrainDisplayState[], terrainInitialFrame[];
    extern char terrainHogName[], terrainHogFormat[];
    extern int16_t terrainIndex;
    extern int32_t terrainNameArguments[];
    extern int32_t sprintf(char *, const char *, ...);
    extern uint32_t strlen(const char *);
    extern char *strchr(const char *, int32_t);
    extern int32_t EGSAnimSimpleCreate(SfAddress, SfAddress, uint32_t, uint8_t **);
    extern void TerrainStreamCallback(SfStreamRequestView *);
    extern void DeactivateSector(int32_t);
    struct {
        SfCdFileInfo found;
        SfAddress handle;
        uint32_t pad_1c;
        SfStreamRequestView request;
        uint32_t pad_40[2];
        volatile int32_t savedBlockSize;
        uint32_t pad_4c;
        volatile uint8_t savedPreload;
        uint32_t pad_54;
        uint32_t cdStart;
        uint32_t pad_5c;
        SfCdFileInfo *volatile location;
        uint32_t pad_64;
        uint8_t *residentSectors;
        uint32_t pad_6c;
        uint8_t resident;
        uint8_t pad_71[47];
    } scratch;
    register TerrainHeader *header __asm__("$22");
    register uint32_t *ranges __asm__("$18");
    register uint32_t *range __asm__("$20");
    register char *name __asm__("$21");
    register int32_t count __asm__("$23");
    register int32_t i __asm__("$17");
    int32_t largest;

    {
        register const char *path __asm__("$16") = terrainHogName;
        register int32_t blockSize __asm__("$15");
        register int32_t index __asm__("$3");
        register uint8_t *levelData __asm__("$2"), *residents __asm__("$2");
        register char *destination __asm__("$4");
        register const char *format __asm__("$5");
        register uint8_t savedPreload __asm__("$5") = preload;
        register int32_t loadMode __asm__("$2") = 5;
        __asm__("" : "=r"(path) : "0"(path));
        scratch.savedBlockSize = sectorsPerBlock;
        blockSize = scratch.savedBlockSize;
        index = terrainIndex;
        __asm__("" : "=r"(blockSize), "=r"(index) : "0"(blockSize), "1"(index));
        __asm__("addiu %0,$0,5" : "=r"(loadMode), "=r"(index) : "1"(index));
        terrainLoadMode = loadMode;
        levelData = terrainLevelData;
        __asm__("" : "=r"(levelData) : "0"(levelData));
        destination = (char *)path;
        __asm__("" : "=r"(destination) : "0"(destination));
        scratch.savedPreload = savedPreload;
        format = terrainHogFormat;
        __asm__("" : "=r"(format) : "0"(format));
        scratch.handle = 0;
        {
            register int32_t argument __asm__("$6");
            __asm__ volatile("" : "=m"(scratch.handle) : "m"(scratch.handle));
            argument = terrainNameArguments[index];
            __asm__("" : "=r"(argument) : "0"(argument));
            residents = levelData + 0x78;
            __asm__("" : "=r"(residents) : "0"(residents));
            gSectorsPerBlock = blockSize;
            scratch.residentSectors = residents;
            sprintf(destination, format, argument);
        }
        scratch.location = EGSFileSearchCD(&scratch.found, path);
        {
            register uint32_t cdStart __asm__("$2") = CdPosToInt(scratch.location->location.byte);
            register const char *hogName __asm__("$4") = path;
            register uint32_t mode __asm__("$5") = 0;
            register SfAddress *handle __asm__("$6") = &scratch.handle;
            __asm__("" : "=r"(hogName), "=r"(mode), "=r"(handle)
                    : "0"(hogName), "1"(mode), "2"(handle), "r"(cdStart));
            scratch.cdStart = cdStart;
            EGSHogOpen(hogName, mode, handle);
        }
    }
    largest = 0;
    {
        register SfAddress handle __asm__("$2") = scratch.handle;
        __asm__("" : "=r"(handle) : "0"(handle));
        header = (TerrainHeader *)(uintptr_t)handle;
    }
    {
        register uint32_t namesOffset __asm__("$2") = header->names_offset;
        count = header->count;
        __asm__ volatile("move %0,$0" : "=r"(i) : "r"(namesOffset), "r"(count));
        terrainHeader = header;
        __asm__ volatile("" : : "m"(terrainHeader));
        name = (char *)header + namesOffset;
    }
    {
        register uint32_t rangesOffset __asm__("$2") = header->range_offset;
        register int32_t infoBytes __asm__("$4");
        __asm__("" : "=r"(rangesOffset) : "0"(rangesOffset));
        __asm__("sll %0,%1,4" : "=r"(infoBytes) : "r"(count));
        __asm__("" : "=r"(infoBytes) : "0"(infoBytes));
        ranges = (uint32_t *)((uint8_t *)header + rangesOffset);
        terrainSectorInfo = (SectorInfo *)(uintptr_t)EGSMemMalloc(infoBytes);
    }
    {
        register int32_t sectorBytes __asm__("$4");
        __asm__("" : "=r"(count) : "0"(count));
        sectorBytes = count * sizeof(*gTerrSector);
        gTerrSector = (SfTerrSectorEntry *)(uintptr_t)EGSMemMalloc(sectorBytes);
    }

    {
        register uint8_t *state __asm__("$16") = terrainDisplayState;
        __asm__("" : "=r"(state) : "0"(state));
        gTerrSectorCount = count;
        if (count > 0) {
            do {
                ((uint8_t *)((uintptr_t)state + (uintptr_t)i))[0x13d] = 0;
            } while (++i < gTerrSectorCount);
        }
    }

    i = 0;
    if (count > 0) {
        range = ranges;
        do {
            register SectorInfo *info __asm__("$16");
            register SectorInfo *base __asm__("$2") = terrainSectorInfo;
            register uint32_t infoOffset __asm__("$3");
            register uint32_t first __asm__("$19");
            register uint32_t limit __asm__("$18");
            register uint32_t bytes __asm__("$4");
            register int32_t stride __asm__("$5");
            register uint8_t *scan __asm__("$3");
            register uint32_t material __asm__("$18");
            char *extension;
            uint32_t *flags;

            __asm__("sll %0,%1,4" : "=r"(infoOffset) : "r"(i), "r"(base));
            __asm__("sb $0,%0\n\tlw %1,%2" : "=m"(scratch.resident), "=r"(first)
                    : "m"(range[0]), "r"(infoOffset));
            info = (SectorInfo *)((uint8_t *)base + infoOffset);
            if (i == count - 1) {
                register SfCdFileInfo *location __asm__("$15") = scratch.location;
                register uint32_t fileBytes __asm__("$3");
                __asm__("" : "=r"(location) : "0"(location));
                fileBytes = location->size;
                __asm__("" : "=r"(fileBytes) : "0"(fileBytes));
                {
                    register uint32_t dataOffset __asm__("$2") = header->data_offset;
                    __asm__("" : "=r"(dataOffset) : "0"(dataOffset));
                    limit = fileBytes - dataOffset;
                }
                goto have_limit;
            }
            goto next_range;
    mark_resident:
            {
                register int32_t resident __asm__("$15") = 1;
                __asm__("" : "=r"(resident) : "0"(resident));
                scratch.resident = resident;
                goto scanned_residents;
            }
    next_range:
            limit = range[1];
    have_limit:
            {
                register uint32_t dataOffset __asm__("$4");
                register uint32_t cdStart __asm__("$15");
                register uint8_t *position __asm__("$5") = info->cd;
                __asm__("lw %0,%2\n\tlw %1,%3\n\taddu %0,%4,%0\n\tsrl %0,%0,11"
                        : "=&r"(dataOffset), "=r"(cdStart)
                        : "m"(header->data_offset), "m"(scratch.cdStart), "r"(first), "r"(position));
                dataOffset = cdStart + dataOffset;
                CdIntToPos(dataOffset, position);
            }
            bytes = first + 1;
            stride = gSectorsPerBlock;
            __asm__("" : "=r"(stride), "=r"(bytes) : "0"(stride), "1"(bytes));
            bytes = limit - bytes;
            {
                register uint32_t blocks __asm__("$2") = bytes / ((uint32_t)stride << 11) + 1;
                register int32_t blockCount __asm__("$15") = blocks * stride;
                register uint8_t *end __asm__("$5");
                register uint32_t sectorIndex __asm__("$2");
                register int32_t sentinel __asm__("$15");
                __asm__("lw %0,%1" : "=r"(scan) : "m"(scratch.residentSectors));
                info->name = name;
                info->data_size = bytes;
                info->sector = i;
                info->source_sector = i;
                end = scan + 16;
                __asm__("" : "=r"(end) : "0"(end));
                info->blocks = blockCount;
                __asm__("lbu %0,%1" : "=r"(material) : "m"(*name), "r"(blockCount));
                sentinel = 255;
                do {
                    __asm__("lbu %0,%2\n\taddiu %1,$0,255"
                            : "=r"(sectorIndex), "=r"(sentinel) : "m"(*scan));
                    if (sectorIndex == (uint32_t)sentinel)
                        goto scanned_residents;
                    scan++;
                    if (sectorIndex == (uint32_t)i)
                        goto mark_resident;
                } while ((int32_t)(uintptr_t)scan < (int32_t)(uintptr_t)end);
            }
    scanned_residents:
            name += strlen(name) + 1;
            extension = strchr(info->name, '.');
            if (extension)
                *extension = '\0';
            EGSAnimSimpleCreate((SfAddress)-1, (SfAddress)(uintptr_t)terrainInitialFrame,
                                0x01000000, &gTerrSector[i].model_00);
            {
                register uint8_t *currentModel __asm__("$3") = gTerrSector[i].model_00;
                __asm__("" : "=r"(currentModel) : "0"(currentModel));
                currentModel[11] |= 0x40;
            }
            {
                register uint32_t mask __asm__("$3");
                register uint32_t resident __asm__("$2");
                __asm__("lbu %0,%1" : "=r"(resident) : "m"(scratch.resident));
                mask = 0x20000;
                if (resident) {
                    register uint8_t *currentModel __asm__("$2") = gTerrSector[i].model_00;
                    register uint8_t *metadata __asm__("$4");
                    __asm__("" : "=r"(currentModel) : "0"(currentModel));
                    metadata = *(uint8_t **)(currentModel + 16);
                    __asm__("" : "=r"(metadata) : "0"(metadata));
                    flags = (uint32_t *)(metadata + 40);
                    *flags |= mask;
                }
            }
            {
                register uint32_t materialByte __asm__("$4");
                {
                    register uint32_t check __asm__("$2") = material - 56;
                    __asm__("" : "=r"(check) : "0"(check));
                    if (check >= 2)
                        continue;
                }
                materialByte = (uint8_t)material;
                {
                    register uint8_t *currentModel __asm__("$2");
                    register uint8_t *metadata __asm__("$5");
                    register uint32_t glow __asm__("$3");
                    register uint32_t attr __asm__("$2");
                    register int32_t bright __asm__("$3");
                    __asm__("lw %0,%2\n\taddiu %1,$0,57"
                            : "=r"(currentModel), "=r"(bright)
                            : "m"(gTerrSector[i].model_00), "r"(materialByte));
                    __asm__("lw %0,%1" : "=r"(metadata)
                            : "m"(*(uint8_t **)(currentModel + 16)), "r"(bright));
                    if (materialByte == bright) {
                        attr = *(uint32_t *)(metadata + 40);
                        glow = 0x200000;
                    } else {
                        glow = 0x100000;
                        attr = *(uint32_t *)(metadata + 40);
                    }
                    *(uint32_t *)(metadata + 40) = attr | glow;
                }
            }
        } while (++i, ++range, i < count);
    }

    __asm__ volatile("" : "=r"(count) : "0"(count));
    i = 0;
    if (count > 0) {
        register int32_t listEnd __asm__("$14") = 255;
        register int32_t skip __asm__("$12") = 254;
        register uint32_t listOffset __asm__("$9") = 0x90;
        register uint8_t *neighborLists __asm__("$13");
        register SectorInfo *sectorInfo __asm__("$11");
        register int32_t stride __asm__("$7");
        register SectorInfo *info __asm__("$8");
        __asm__("" : "=r"(listEnd), "=r"(skip), "=r"(listOffset)
                : "0"(listEnd), "1"(skip), "2"(listOffset));
        neighborLists = terrainLevelData;
        sectorInfo = terrainSectorInfo;
        stride = gSectorsPerBlock;
        __asm__("" : "=r"(neighborLists), "=r"(sectorInfo), "=r"(stride)
                : "0"(neighborLists), "1"(sectorInfo), "2"(stride));
        info = sectorInfo;
        do {
            register int32_t needed __asm__("$6");
            register int32_t currentBlocks __asm__("$2") = info->blocks / stride;
            register uint8_t *neighbors __asm__("$4");
            register int32_t j __asm__("$5");
            register uint32_t neighbor __asm__("$3");
            __asm__("" : "=r"(currentBlocks) : "0"(currentBlocks));
            __asm__("addu %0,%2,%3\n\tmove %1,$0" : "=r"(neighbors), "=r"(j)
                    : "r"(neighborLists), "r"(listOffset), "r"(currentBlocks));
            __asm__("lbu %0,%1" : "=r"(neighbor) : "m"(*neighbors));
            needed = currentBlocks;
            if (neighbor != (uint32_t)listEnd) {
                register int32_t end __asm__("$10") = 255;
                __asm__("" : "=r"(end) : "0"(end));
                do {
                    register int32_t belowLimit __asm__("$2") = j < 14;
                    register uint32_t sector __asm__("$2");
                    __asm__("" : "=r"(belowLimit) : "0"(belowLimit));
                    if (!belowLimit)
                        break;
                    sector = (uint8_t)neighbor;
                    if (sector != (uint32_t)skip) {
                        register SectorInfo *indexed __asm__("$2");
                        __asm__("addu %0,%1,%2" : "=r"(indexed)
                                : "r"(sectorInfo), "r"(sector * sizeof(*sectorInfo)));
                        needed += indexed->blocks / stride;
                    }
                    neighbors++;
                    __asm__("lbu %0,%1" : "=r"(neighbor) : "m"(*neighbors));
                    j++;
                } while (neighbor != (uint32_t)end);
            }
            {
                register int32_t shifted __asm__("$2") = (uint32_t)needed << 16;
                register int32_t narrowed __asm__("$3") = shifted >> 16;
                __asm__("sll %0,%1,16\n\tsra %2,%0,16"
                        : "=&r"(shifted), "=r"(needed), "=r"(narrowed) : "1"(needed));
                __asm__("" : "=r"(narrowed) : "0"(narrowed));
                if (narrowed > largest)
                    largest = narrowed;
            }
            info++;
            listOffset += 16;
        } while (++i < count);
    }

    gNumTerrainDataBlocks = largest;
    terrainFreeBlocks = largest;
    terrainAvailableBlocks = largest;
    {
        register CacheBlock *blocks __asm__("$2") =
            (CacheBlock *)(uintptr_t)EGSMemMalloc(largest * sizeof(*blocks));
        register uint8_t *resource __asm__("$4") = terrainResource;
        register uint32_t addr __asm__("$3");
        register uint32_t base __asm__("$4");
        __asm__("" : "=r"(resource), "=r"(blocks) : "0"(resource), "1"(blocks));
        addr = *(uint32_t *)(resource + 0x30);
        base = *(uint32_t *)(resource + 8);
        __asm__("" : "=r"(addr), "=r"(base) : "0"(addr), "1"(base));
        *(CacheBlock *volatile *)&terrainCache = blocks;
        __asm__("addu %0,%0,%1" : "=r"(addr)
                : "r"(base), "0"(addr), "m"(terrainCache));
        terrainCacheBase = addr;
        i = 0;
        if (largest > 0) {
            register int32_t unused __asm__("$7") = -1;
            register int32_t free __asm__("$6") = 1;
            register int32_t sectors __asm__("$15");
            register CacheBlock *block __asm__("$5");
            register uint32_t blockSize __asm__("$4");
            __asm__("" : "=r"(unused), "=r"(free) : "0"(unused), "1"(free));
            sectors = scratch.savedBlockSize;
            block = blocks;
            blockSize = (uint32_t)sectors << 11;
            __asm__("" : "=r"(block), "=r"(blockSize) : "0"(block), "1"(blockSize));
            do {
                block->address = addr;
                addr += blockSize;
                block->model = 0;
                block->info = 0;
                block->sector = unused;
                block->state = free;
                __asm__ volatile("" : "=r"(i) : "0"(i), "m"(block->state));
                i++;
                block++;
            } while (i < largest);
        }
    }

    if (scratch.savedPreload) {
        register uint32_t previous __asm__("$7") = 254;
        register int32_t slot __asm__("$6") = 0;
        register uint8_t *resource __asm__("$23") = terrainResource;
        register uint32_t index __asm__("$17") = 0;
        register uint32_t entries __asm__("$2") = *(uint32_t *)(resource + 0x34);
        register uint32_t previousIndex __asm__("$16");
        register uint8_t *listBase __asm__("$3");
        __asm__("" : "=r"(previous), "=r"(slot), "=r"(resource), "=r"(index), "=r"(entries)
                : "0"(previous), "1"(slot), "2"(resource), "3"(index), "4"(entries));
        listBase = resource + 0x38;
        if (entries) {
            register uint8_t *list __asm__("$22") = listBase;
            register uint32_t cacheOffset __asm__("$21") = 0;
            __asm__("" : "=r"(list), "=r"(cacheOffset) : "0"(list), "1"(cacheOffset));
            do {
                register uint32_t sector __asm__("$20");
                register uint32_t sectorIndex __asm__("$5");
                register CacheBlock *block __asm__("$18");
                register CacheBlock *cache __asm__("$2");
                register int32_t free __asm__("$3");
                register uint32_t sectorOffset __asm__("$19");
                register uint32_t infoOffset __asm__("$4");
                register int32_t loading __asm__("$2");
                SfTerrSectorEntry *entry;
                __asm__("andi %0,%1,255" : "=r"(previousIndex) : "r"(previous));
                cache = terrainCache;
                __asm__("lbu %0,%1" : "=r"(sector) : "m"(*list), "r"(cache));
                free = terrainFreeBlocks;
                __asm__("addu %0,%1,%2" : "=r"(block)
                        : "r"(cache), "r"(cacheOffset), "r"(free), "r"(sector));
                sectorIndex = (uint8_t)sector;
                __asm__("andi %0,%1,255" : "=r"(sectorIndex)
                        : "r"(sector), "r"(block), "r"(free));
                loading = -1;
                __asm__("" : "=r"(loading) : "0"(loading), "r"(sectorIndex));
                __asm__("sll %0,%1,4" : "=r"(infoOffset) : "r"(sectorIndex), "r"(loading));
                *(volatile int32_t *)&block->state = loading;
                {
                    register SectorInfo *infoBase __asm__("$2");
                    register SfTerrSectorEntry *sectorBase __asm__("$3");
                    __asm__("lw %0,%1" : "=r"(infoBase) : "m"(terrainSectorInfo), "m"(block->state));
                    free--;
                    __asm__("" : "=r"(infoBase), "=r"(free) : "0"(infoBase), "1"(free));
                    terrainFreeBlocks = free;
                    sectorBase = gTerrSector;
                    __asm__("sll %0,%1,6" : "=r"(sectorOffset) : "r"(sectorIndex), "r"(sectorBase));
                    __asm__("sw %1,%0" : "=m"(block->sector) : "r"(sectorIndex), "r"(sectorOffset));
                    __asm__("addu %0,%0,%1" : "=r"(infoBase) : "r"(infoOffset), "0"(infoBase));
                    __asm__("addu %0,%1,%0" : "=r"(sectorBase) : "r"(sectorOffset), "0"(sectorBase));
                    *(SectorInfo *volatile *)&block->info = infoBase;
                    entry = sectorBase;
                }
                terrainAvailableBlocks--;
                block->model = entry->model_00;
                if (sectorIndex != previousIndex) {
                    if (previousIndex != 254) {
                        scratch.request.context = previousIndex;
                        TerrainStreamCallback(&scratch.request);
                        DeactivateSector(previousIndex);
                    }
                    slot = 0;
                    __asm__("" : "=r"(slot) : "0"(slot));
                    {
                        register uint32_t mask __asm__("$4") = 0x7fffffff;
                        register SfTerrSectorEntry *base __asm__("$2");
                        __asm__("" : "=r"(mask) : "0"(mask));
                        base = gTerrSector;
                        {
                            register uint8_t *model __asm__("$3");
                            register uint32_t address __asm__("$2");
                            register uint8_t *metadata __asm__("$3");
                            __asm__("move %0,%2\n\taddu %1,%3,%1"
                                    : "=r"(previous), "=r"(base)
                                    : "r"(sector), "r"(sectorOffset), "1"(base), "r"(mask));
                            __asm__("lw %0,%2\n\tlw %1,%3"
                                    : "=r"(model), "=r"(address)
                                    : "m"(base->model_00), "m"(block->address));
                            metadata = *(uint8_t **)(model + 16);
                            __asm__("" : "=r"(metadata) : "0"(metadata));
                            *(uint32_t *)(metadata + 32) = address & mask;
                        }
                    }
                } else {
                    slot++;
                }
                list++;
                {
                    register uint32_t offset __asm__("$3") = sector * sizeof(*entry);
                    register SfTerrSectorEntry *base __asm__("$2");
                    register uint32_t address __asm__("$4");
                    __asm__("" : "=r"(offset) : "0"(offset));
                    base = gTerrSector;
                    address = block->address;
                    __asm__("addu %0,%0,%1" : "=r"(offset)
                            : "r"(base), "0"(offset), "r"(address));
                    ((SfTerrSectorEntry *)(uintptr_t)offset)->blocks_04[slot] =
                        (uint32_t *)(uintptr_t)address;
                }
                entries = *(uint32_t *)(resource + 0x34);
                __asm__("" : "=r"(entries), "=r"(index) : "0"(entries), "1"(index));
                index++;
                if (index >= entries)
                    break;
                cacheOffset += sizeof(CacheBlock);
            } while (1);
        }
        __asm__("andi %0,%1,255" : "=r"(previousIndex) : "r"(previous));
        scratch.request.context = previousIndex;
        TerrainStreamCallback(&scratch.request);
        DeactivateSector(previousIndex);
    }
    SysLoadTextureCacheOverlay(0, 0);
}

/* WeaponInit: Weapon model init: for the 34 weapon model entries loads the model from the permanent hog, creates its master animation and attaches the 'X'-prefixed companion model, loads the vest model and its companion, creates the 30 weapon animation pool entries, and resets mWeaponUsed, gTaserGobjID and the weapon-ready flag. */
void WeaponInit(void)
{
    struct Master { uint8_t pad00[0x24]; uint32_t f24; };
    struct Anim { uint8_t pad00[9]; uint8_t f9; uint8_t pad0a[0xe]; int32_t f18; };
    struct WeaponModel { char *name; struct Master *master; uint8_t pad08[0x1c]; };
    extern struct WeaponModel D_8012F624[];
    extern uint8_t D_80158BA4[];
    extern uint8_t D_80158BE0[];
    extern struct Master *mVestMasterAnim;
    extern int32_t mWeaponUsed[];
    extern struct Anim *mWeaponAnimPool[];
    extern int16_t gTaserGobjID;
    extern uint8_t D_8011F724;
    extern int32_t EGSHogGetBlockByName(SfAddress hog, char *name, uint32_t *out);
    extern struct Master *EGSAnimCreateMasterAnim(uint32_t model, int32_t flags);
    extern void EGSAnimSimpleCreate(uint32_t model, int32_t a, int32_t flags, struct Anim **out);
    char buf[16];
    uint32_t model;
    int32_t i;

    model = 0;
    for (i = 0; i < 34; i++) {
        if (D_8012F624[i].name != 0 && D_8012F624[i].name[0] != 0
            && EGSHogGetBlockByName(sf_level_permanent_hog_word, D_8012F624[i].name, &model) == 0) {
            D_8012F624[i].master = EGSAnimCreateMasterAnim(model, 0x4010000);
            strcpy(buf, D_8012F624[i].name);
            buf[0] = 'X';
            if (EGSHogGetBlockByName(sf_level_permanent_hog_word, buf, &model) == 0)
                D_8012F624[i].master->f24 = model;
        } else {
            D_8012F624[i].master = 0;
        }
    }
    LevelGetModel((uint32_t)D_80158BA4, &model);
    mVestMasterAnim = EGSAnimCreateMasterAnim(model, 0x4010000);
    LevelGetModel((uint32_t)D_80158BE0, &model);
    mVestMasterAnim->f24 = model;
    for (i = 0; i < 30; i++) {
        if (model != 0) {
            EGSAnimSimpleCreate(model, 0, 0x4010000, &mWeaponAnimPool[i]);
            mWeaponAnimPool[i]->f18 = 0;
            mWeaponAnimPool[i]->f9 = 0x11;
        }
        mWeaponUsed[i] = -1;
    }
    gTaserGobjID = -1;
    D_8011F724 = 1;
}

/* INIT.OVL 0xA790, referenced from the MAIN pointer table at 0x8010C644.
 * End-of-level save handling: re-arm the players for a fresh or multiplayer
 * game, otherwise continue or restore the saved player, then post message 0xF. */
void InitFunction_0A790(void)
{
    extern int32_t mSaveEOLLock;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int32_t SaveIsPlayerVirginal(void);
    extern void func_80040CBC(uint8_t *gobj);
    extern void func_800AD9F4(void);
    extern void SaveReturnToSOL(void);
    extern void SavePlayerRestore(void);
    extern void func_8015DCE8(void);

    if ((SaveIsPlayerVirginal() & 0xFF) || gMultiPlayerFlag != 0) {
        func_80040CBC(gPlayerInfo);
        if (gMultiPlayerFlag != 0) {
            func_80040CBC(sf_gPlayer2Info);
        }
    } else if (gContinueLevel[0] != 0) {
        func_800AD9F4();
    } else {
        SaveReturnToSOL();
        SavePlayerRestore();
    }
    mSaveEOLLock = 0;
    func_8015DCE8();
    SysPostMessage(0xF, 0, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

int32_t iPathSetupEX(uint8_t *object, uint8_t useGate, uint8_t initialize)
{
    extern void InitCallee_8002D3A8(int16_t id, SfAddress *path, SfAddress *data);
    extern void InitCallee_80066B18(uint8_t *object);
    SfAddress path;
    SfAddress data = 0;
    if (*(SfAddress *)(object + 0xC)) {
        return 1;
    }
    InitCallee_8002D3A8(*(int16_t *)(object + 2), &path, &data);
    if (!data || !path) {
        return 1;
    }
    if (useGate && *(int32_t *)(uintptr_t)data < 2) {
        return 1;
    }
    *(SfAddress *)(uintptr_t)(data + 4) = data + 8;
    if (initialize) {
        SfAddress state;
        SfAddress savedPath;
        InitCallee_80066B18(object);
        state = *(SfAddress *)(object + 0xC);
        savedPath = path;
        *(SfAddress *)(uintptr_t)(state + 0x124) = 0;
        *(SfAddress *)(uintptr_t)(state + 0x128) = 0;
        *(SfAddress *)(uintptr_t)(state + 0x140) = savedPath;
    }
    return 1;
}

uint8_t PathSetupEX(void *path, uint8_t mode)
{
    extern uint8_t PathSetupInternal(void *path, uint8_t mode, uint32_t with_move_info);
    return PathSetupInternal(path, mode, 1);
}

uint8_t PathSetupEX_NoMoveInfo(void *path, uint8_t mode)
{
    extern uint8_t PathSetupInternal(void *path, uint8_t mode, uint32_t with_move_info);
    return PathSetupInternal(path, mode, 0);
}

SfAddress LevelGetHMDModel(SfAddress hog, SfAddress name, SfAddress output)
{
    extern SfAddress EGSHogGetBlockByName(SfAddress hog, SfAddress name,
                                          SfAddress output);
    return EGSHogGetBlockByName(hog, name, output);
}

void InitFunction_0A9B0(uint8_t use_alternate)
{
    extern uint8_t initBuffer_801132C8;
    extern uint8_t initBuffer_80113560;
    extern uint8_t initBuffer_8012A1D4;
    extern void InitCallee_8002D410(void *dest, void *src, int32_t count);
    if (use_alternate) {
        InitCallee_8002D410(&initBuffer_801132C8, &initBuffer_8012A1D4, 0);
    } else {
        InitCallee_8002D410(&initBuffer_80113560, &initBuffer_8012A1D4, 0xA5);
    }
}

/* Bulk-sweep near misses refined into exact INIT.OVL C. */

/* SYPHON.MAP CollisionGobjInit (INIT offset 0xAA04; LevelGetHMDModel anchors
 * the overlay map delta). Allocates the 0x1A8-byte collision block for a
 * gobj, clears its state and enters the requested collision mode. */
int32_t CollisionGobjInit(uint8_t *gobj, uint8_t *mode)
{
    extern void CollisionGobjBasicInit(uint8_t *gobj, int32_t flags, int32_t a,
                                       int32_t b, int32_t c, int32_t d);
    extern void CollisionGobjSetFaceDepthInfo(uint8_t *gobj, int32_t info);
    uint8_t *info;
    uint8_t *collision;

    if (gobj == 0 || *(uint8_t **)(gobj + 0xC) == 0) {
        return 0;
    }
    CollisionGobjBasicInit(gobj, -0x7FFF, -1, -1, -1, -1);
    info = *(uint8_t **)(gobj + 0xC);
    collision = (uint8_t *)EGSMemMalloc(0x1A8);
    *(uint8_t **)(info + 0x160) = collision;
    if (collision == 0) {
        return 0;
    }
    *(int32_t *)(collision + 0x118) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x8) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0xC) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x10) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x4) |= 4;
    *(int8_t *)(*(uint8_t **)(info + 0x160) + 0x11C) = 0;
    *(int8_t *)(*(uint8_t **)(info + 0x160) + 0x11D) = 0;
    *(int8_t *)(*(uint8_t **)(info + 0x160) + 0x11E) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x120) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x124) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x128) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x130) = 0;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x134) = 0;
    CollisionGobjSetFaceDepthInfo(gobj, 0);
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x4) &= ~1;
    *(int32_t *)(*(uint8_t **)(info + 0x160) + 0x4) |= 2;
    CollisionGobjSetMode((const SfCollisionGobj *)gobj, mode);
    return 1;
}

/* CollisionDetectorInitParams: Copies the detector parameters, transforms the offset into the frame, makes it gobj-relative and resets the movement and rotation infos. */
int32_t CollisionDetectorInitParams(void *detector_view, const void *params_view, void *gobj)
{
    typedef struct { int32_t word[4]; } SfCdiQuad;
    typedef struct { int32_t word[3]; } SfCdiV3;
    typedef struct {
        SfAddress frame_00; SfCdiQuad offset_04; int16_t h_14; int16_t pad_16; int16_t h_18[4]; int32_t w_20[4];
        uint8_t move_30[128]; uint8_t rot_b0[128];
        int32_t z_130[3]; int32_t pad_13c; int32_t z_140[3]; int32_t pad_14c; int32_t z_150[3]; int32_t pad_15c;
        int32_t w_160; int32_t w_164; int32_t pad_168; int32_t w_16c;
    } SfCdiDetector;
    typedef struct { SfAddress frame_00; SfCdiQuad offset_04; int16_t h_14; int16_t h_16[4]; int16_t pad_1e; int32_t w_20[4]; } SfCdiParams;
    SfCdiV3 offset;
    SfCdiQuad position;
    SfCdiQuad zero = { { 0, 0, 0, 0 } };
    SfCdiDetector *det = (SfCdiDetector *)detector_view;
    SfCdiParams *params = (SfCdiParams *)params_view;

    if (det == 0)
        return 0;
    det->frame_00 = params->frame_00;
    det->offset_04 = params->offset_04;
    det->h_14 = params->h_14;
    det->h_18[0] = params->h_16[0];
    det->h_18[1] = params->h_16[1];
    det->h_18[2] = params->h_16[2];
    det->h_18[3] = params->h_16[3];
    det->w_20[0] = params->w_20[0];
    det->w_20[1] = params->w_20[1];
    det->w_20[2] = params->w_20[2];
    det->w_20[3] = params->w_20[3];
    EGSFrameTransformPoint((void *)&det->offset_04, (void *)det->frame_00, 0, (void *)&offset);
    if (gobj != 0) {
        MovementGobjGetPosition(gobj, (int32_t *)position.word);
        offset.word[0] -= position.word[0];
        offset.word[1] -= position.word[1];
        offset.word[2] -= position.word[2];
    }
    MovementBasicInfoReset((uint32_t)(uintptr_t)det->move_30, (uint32_t)(uintptr_t)&offset);
    MovementBasicInfoReset((uint32_t)(uintptr_t)det->rot_b0, (uint32_t)(uintptr_t)&zero);
    det->z_130[0] = 0; det->z_130[1] = 0; det->z_130[2] = 0;
    det->z_140[0] = 0; det->z_140[1] = 0; det->z_140[2] = 0;
    det->z_150[0] = 0; det->z_150[1] = 0; det->z_150[2] = 0;
    det->w_160 = 0;
    det->w_164 = 0;
    det->w_16c = 0;
    return 1;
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

int32_t InitFunction_0AE08(void *object, int32_t value)
{
    extern uint8_t InitCallee_8008F844(void *object, SfAddress *out);
    SfAddress selected;
    uint8_t status = InitCallee_8008F844(object, &selected);
    if (selected == 0 || status == 0) {
        return 0;
    }
    *(int32_t *)(uintptr_t)(selected + 0x134) = value;
    return 1;
}

int32_t CollisionDetectorAddToList(uint8_t *node, int32_t index, uint8_t **head)
{
    uint8_t *previous = 0;
    int32_t count = 0;
    uint8_t *current = *head;
    while (current != 0) {
        if (count >= index && index >= 0) {
            break;
        }
        previous = current;
        current = *(uint8_t **)(current + 0x16C);
        count++;
    }
    if (previous != 0) {
        *(uint8_t **)(previous + 0x16C) = node;
    } else {
        *head = node;
    }
    *(uint8_t **)(node + 0x16C) = current;
    return 1;
}

/* iPlayerCollisionInit: Player collision setup: allocates the 0x45E8-byte collision block, runs the edge and pre-init helpers, creates the four player collision detectors (body, head and the two limb detectors) from one parameter block, links three of them into the push list and sets the push detector state. Returns 1. */
int32_t iPlayerCollisionInit(struct Gobj *gobj)
{
    struct DetParams { int32_t f0, f4, f8, fc, f10; int16_t s14, s16, s18, s1a, s1c, s1e; int32_t f20, f24, f28, f2c; };
    struct ColBlock { int32_t det[4]; int32_t f10; };
    struct Ext160 { uint8_t f0; char pad[0x127]; int32_t f128; int32_t f12c; int32_t f130; };
    struct Ext158 { int32_t f0; int32_t f4; };
    struct Coll { char pad[0x102]; uint8_t f102; char pad2[0x158 - 0x103]; struct Ext158 *f158; char pad3[4]; struct Ext160 *f160; };
    struct Hier { int32_t f0; int32_t f4; char pad[0x14]; int32_t f1c; char pad2[0x18]; int32_t f38; };
    struct Anim { char pad[0xc]; int32_t fc; char pad2[8]; struct Hier *f18; };
    struct Info { char pad[0x108]; struct ColBlock *f108; };
    struct Gobj { char pad[8]; struct Anim *anim; struct Coll *coll; char pad2[0x10]; struct Info *info; };
    struct Init { uint8_t f0; };
    struct DetParams p;
    struct Init x;
    struct ColBlock *cb;
    int32_t list;

    x.f0 = 3;
    cb = (struct ColBlock *)EGSMemMalloc(0x45E8);
    gobj->info->f108 = cb;
    EdgeGobjInit(gobj);
    func_8016648C(gobj);
    func_8016327C(gobj, &x);
    gobj->coll->f102 = 1;
    p.f0 = gobj->anim->fc;
    p.f4 = 0;
    p.f8 = -0x39;
    p.fc = 0;
    p.s14 = 0x30;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[0], &p, gobj, &cb->f10);
    p.f0 = gobj->anim->f18->f38;
    p.f4 = 0;
    p.f8 = -4;
    p.fc = 0;
    p.s14 = 0x14;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[3], &p, gobj, &cb->f10);
    p.f0 = gobj->anim->f18->f1c;
    p.f4 = 0;
    p.f8 = 3;
    p.fc = -5;
    p.s14 = 0x10;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[1], &p, gobj, &cb->f10);
    p.f0 = gobj->anim->f18->f4;
    p.f4 = 0;
    p.f8 = 3;
    p.fc = -5;
    p.s14 = 0x10;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[2], &p, gobj, &cb->f10);
    gobj->coll->f160->f130 = 0;
    gobj->coll->f160->f128 = cb->det[0];
    gobj->coll->f160->f12c = cb->det[0];
    list = 0;
    CollisionDetectorAddToList(cb->det[1], 0, &list);
    CollisionDetectorAddToList(cb->det[2], 1, &list);
    CollisionDetectorAddToList(cb->det[3], 2, &list);
    InitFunction_0AE08(gobj, list);
    CollisionGobjSetPushDetector(gobj, -1);
    gobj->coll->f160->f0 = 3;
    gobj->coll->f158->f4 = 0x599;
    return 1;
}

/* Bulk sweep round 41: seven INIT overlay routines and two MOVIE overlay routines. Six INIT routines
 * were written from the SF2 retail disassembly; iInterfaceCreateMultiplayer, movieGetFrameFromStream
 * and MovieOpen are ported from matched SF3 routines. Each is compiled with gcc-2.7.2-psx and checked
 * against its retail overlay file offset and SHA-256; the manifest records any assembler flags. */

/* ===== InitFunction_0B198 (INIT.OVL 0xB198) =====
 * No January SYPHON.MAP routine has this 0x330-byte span, so it keeps the offset-based name.
 * Clears each player's 0x55C-byte gPlayerInfo record with memset and seeds its default fields. */
void InitFunction_0B198(void)
{
    typedef struct {
        uint8_t pad000[0x10];
        uint32_t flags10;
        int32_t id14;
        uint8_t pad018[0x1C];
        uint32_t flags34;
        uint8_t pad038[0x94];
        int32_t valCC;
        uint8_t pad0D0[0x130];
        uint8_t b200;
        uint8_t pad201[3];
        int32_t w204;
        int32_t w208;
        int32_t w20C;
        int16_t s210[4];
        int16_t s218;
        int16_t s21A;
        uint8_t pad21C[0x48];
        uint8_t b264;
        uint8_t pad265[0x12F];
        int32_t w394;
        uint8_t b398;
        uint8_t b399;
        uint8_t pad39A[2];
        int32_t w39C;
        int16_t s3A0[8];
        int16_t s3B0[8];
        int32_t w3C0;
        int32_t w3C4[8];
        int16_t s3E4[8];
        int16_t s3F4[8];
        int16_t s404[8];
        int16_t s414[8];
        int32_t w424;
        int16_t s428[10];
        int16_t s43C[10];
        uint8_t b450[10];
        uint8_t b45A[10];
        uint8_t b464[10];
        uint8_t pad46E[2];
        int32_t w470[35];
        uint8_t b4FC[35];
        uint8_t pad51F;
        int32_t w520;
        uint8_t b524;
        uint8_t pad525[3];
        int16_t s528;
        int16_t s52A;
        uint8_t pad52C[4];
        int32_t w530;
        int32_t w534;
        int32_t w538;
        uint8_t pad53C[0x10];
        int32_t w54C;
        int32_t w550;
        int32_t w554;
        int32_t w558;
    } SfPlayerInfo;
    extern SfPlayerInfo gPlayerInfo[];
    int32_t i, k;

    for (i = 0; i < 2; i++) {
        memset(&gPlayerInfo[i], 0, sizeof(SfPlayerInfo));
        gPlayerInfo[i].id14 = -1;
        gPlayerInfo[i].valCC = 0;
        gPlayerInfo[i].b200 = 1;
        gPlayerInfo[i].w204 = 0;
        gPlayerInfo[i].w208 = 0;
        gPlayerInfo[i].w20C = 0;
        gPlayerInfo[i].s218 = -1;
        gPlayerInfo[i].s21A = -1;
        gPlayerInfo[i].b264 = 0;
        gPlayerInfo[i].w394 = 0;
        gPlayerInfo[i].b398 = 1;
        gPlayerInfo[i].b399 = 1;
        gPlayerInfo[i].w530 = -1;
        gPlayerInfo[i].w534 = -1;
        gPlayerInfo[i].w538 = -1;
        gPlayerInfo[i].w54C = -1;
        gPlayerInfo[i].w550 = -1;
        gPlayerInfo[i].w554 = -1;
        gPlayerInfo[i].w558 = -1;
        gPlayerInfo[i].flags10 |= 4;
        gPlayerInfo[i].flags34 &= ~0x10000;
        for (k = 0; k < 4; k++) {
            gPlayerInfo[i].s210[k] = -1;
        }
        gPlayerInfo[i].w39C = 0;
        gPlayerInfo[i].w3C0 = 0;
        for (k = 0; k < 8; k++) {
            gPlayerInfo[i].s3B0[k] = 0;
            gPlayerInfo[i].s3A0[k] = -1;
            gPlayerInfo[i].w3C4[k] = -1;
            gPlayerInfo[i].s414[k] = -1;
            gPlayerInfo[i].s3E4[k] = -1;
            gPlayerInfo[i].s3F4[k] = -1;
            gPlayerInfo[i].s404[k] = -1;
        }
        gPlayerInfo[i].w424 = 0;
        for (k = 0; k < 10; k++) {
            gPlayerInfo[i].s428[k] = -1;
            gPlayerInfo[i].b45A[k] = 0;
            gPlayerInfo[i].b450[k] = 0;
            gPlayerInfo[i].s43C[k] = 0;
            gPlayerInfo[i].b464[k] = 0;
        }
        for (k = 0; k < 35; k++) {
            gPlayerInfo[i].w470[k] = -1;
            gPlayerInfo[i].b4FC[k] = 0;
        }
        gPlayerInfo[i].w520 = -1;
        gPlayerInfo[i].b524 = 0;
        gPlayerInfo[i].s528 = -1;
        gPlayerInfo[i].s52A = -1;
    }
}

void InitFunction_0B4C8(uint8_t *object, uint32_t value_a, uint32_t value_b)
{
    uint32_t flags = *(uint32_t *)(object + 0x30);
    *(uint32_t *)(object + 0x14) = value_a;
    *(uint32_t *)(object + 0x18) = value_b;
    *(uint32_t *)(object + 0x1C) = 0;
    *(uint32_t *)(object + 0x20) = 0;
    *(uint32_t *)(object + 0x24) = 0;
    *(uint16_t *)(object + 0x2C) = 0;
    *(uint16_t *)(object + 0x2E) = 0;
    flags |= 1;
    flags &= ~2U;
    flags &= ~4U;
    flags &= ~8U;
    flags &= ~16U;
    flags &= ~32U;
    *(uint32_t *)(object + 0x30) = flags;
    object[0x31] = 0;
}

void PlayerInit(uint8_t *object, uint32_t *animationOutput)
{
    typedef struct {
        uint8_t *actor;
        uint8_t state[0x558];
    } PlayerSlot;
    typedef struct {
        uint8_t prefix[8];
        uint32_t flags;
        int32_t reserved_0c;
        uint32_t tick;
        int32_t reserved_14[5];
        uint8_t suffix[28];
    } PlayerOptions;
    typedef struct {
        uint8_t *camera;
    } ViewSlot;
    typedef struct {
        uint16_t rotation[10];
        int32_t x, y, z;
    } SpawnMatrix;
    extern PlayerSlot playerSlots[2];
    extern PlayerOptions playerOptions[2];
    extern uint8_t alternateOptions[], animationResources[];
    extern uint32_t skinResources[2], commonSkinResource, flareTextures;
    extern ViewSlot *cameraSlots[2];
    extern uint32_t levelTick;
    extern uint8_t isMultiplayer, flightState[];
    extern const char playerModelA[], playerModelB[], defaultModel[];
    extern const char attachmentModel[], optionalModel[];
    extern uint8_t renderCamera[];
    extern uint8_t *cameraAnimationHead;
    extern int16_t cameraAnimationId;
    extern uint8_t *aiObjectInfo;
    extern uint8_t *attachments[];
    extern uint32_t attachmentFrames[];
    extern uint8_t *extraObject;
    extern uint8_t initFlagA, initFlagB, initFlagC, initFlagD;
    extern uint32_t initWord;
    extern uint32_t InitFunction_0CD00(uint8_t *);
    extern void LevelGetHMDModel(uint32_t, const char *, uint32_t *);
    extern void EGSDisplayFixupMPC(uint32_t, int32_t, int32_t);
    extern void EGSAnimHMDCreate(uint32_t, const void *, int32_t, int32_t, uint8_t **, int32_t);
    extern void GameCameraActivateAndDisplay(ViewSlot *, int32_t, uint8_t *);
    extern void EGSLensFlareInitCamera(uint8_t *, int32_t, uint32_t);
    extern void JoystickInit(int32_t);
    extern void JoystickSetFlightControls(uint8_t *, uint32_t);
    extern void EGSDisplayAddAnim(uint8_t *, uint8_t *);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void LevelGetGameObjectMatrix(int32_t, SpawnMatrix *);
    extern void MovementGobjInit(uint8_t *, const SpawnMatrix *, int32_t, int32_t, int32_t);
    extern void MovementGobjInitCAS(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, int32_t, int32_t);
    extern void iPlayerCollisionInit(uint8_t *);
    extern void JoystickCameraRequestCutToBehind(uint8_t *);
    extern void EGSFrameCreate(uint32_t *);
    extern void EGSAnimSimpleCreate(uint32_t, uint32_t, uint32_t, uint8_t **);
    extern void CollisionGobjBasicInit(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void InitFunction_0B4C8(uint8_t *, uint8_t *, uint32_t);
    extern void SysSoundClearCBINFO(void);
    extern void InitFunction_0C6B4(uint8_t *);
    extern void PlayerInitTail(uint8_t *);
    struct {
        SpawnMatrix spawn;
        uint32_t initialModel, secondaryModel;
        volatile int32_t adjusted[3];
        uint32_t reserved_44;
        uint32_t model, frame;
    } scratch;
    register uint8_t *actor __asm__("$18") = object;
    register uint32_t *output __asm__("$21") = animationOutput;
    register uint8_t *player __asm__("$20");
    register int32_t index __asm__("$17") = 0;
    register int32_t offset __asm__("$4") = 0;
    register int32_t playerIndex __asm__("$19");
    register int32_t primary __asm__("$16");
    uint8_t *anim;
    register uint8_t *bounds __asm__("$17");
    register int32_t savedBounds __asm__("$16");
    int32_t limit;

#define READ_PTR(ptr, offset) (*(uint8_t *volatile *)((ptr) + (offset)))
#define READ_U32(ptr, offset) (*(uint32_t *)((ptr) + (offset)))
#define READ_U16(ptr, offset) (*(uint16_t *)((ptr) + (offset)))
#define READ_ANIM(ptr) READ_PTR((ptr), 8)
#define READ_PLAYER(ptr) READ_PTR((ptr), 32)
    __asm__("" : "=r"(actor), "=r"(output), "=r"(index) : "0"(actor), "1"(output), "2"(index));
    do {
        register int32_t offsetCopy __asm__("$3") = offset;
        register uint8_t *occupant __asm__("$2");
        __asm__("" : "=r"(offsetCopy) : "0"(offsetCopy));
        occupant = ((PlayerSlot *)((uint8_t *)playerSlots + offsetCopy))->actor;
        __asm__("" : "=r"(occupant) : "0"(occupant));
        index++;
        if (occupant == 0)
            goto assign_slot;
        offset = offsetCopy + sizeof(PlayerSlot);
    } while (index < 2);
slot_ready:
    player = READ_PLAYER(actor);
    __asm__("" : "=r"(player) : "0"(player));
    READ_U32(player, 0xd8) = InitFunction_0CD00(player);
    {
        register uintptr_t other __asm__("$2") =
            (uintptr_t)player ^ (uintptr_t)&playerSlots[0];
        register uint32_t multiplayer __asm__("$3");
        __asm__("" : "=r"(other) : "0"(other));
        __asm__("lbu %0,%1" : "=r"(multiplayer) : "m"(isMultiplayer), "r"(other));
        playerIndex = other != 0;
        if (!multiplayer)
            goto single_player;
    }
    {
        register uint32_t *skin __asm__("$16");
        register uint32_t *skinBase __asm__("$3") = skinResources;
        register uint32_t skinOffset __asm__("$2");
        register PlayerOptions *options __asm__("$3");
        register uint8_t *settingsOwner __asm__("$4");
        register uint8_t *firstActor __asm__("$2");
        __asm__("" : "=r"(skinBase) : "0"(skinBase));
        __asm__("sll %0,%1,2" : "=r"(skinOffset) : "r"(playerIndex), "r"(skinBase));
        __asm__("addu %0,%1,%2" : "=r"(skin) : "r"(skinOffset), "r"(skinBase));
        LevelGetHMDModel(*skin, playerModelA, &scratch.initialModel);
        EGSDisplayFixupMPC(scratch.initialModel, playerIndex ? 15 : 14, playerIndex ? 510 : 490);
        LevelGetHMDModel(*skin, playerModelB, &scratch.secondaryModel);
        EGSDisplayFixupMPC(scratch.secondaryModel, playerIndex ? 15 : 14, playerIndex ? 510 : 490);
        EGSAnimHMDCreate(scratch.initialModel, animationResources, 0, 30,
                         (uint8_t **)(actor + 8), 0);
        READ_U32(READ_PTR(READ_ANIM(actor), 16), 36) = scratch.secondaryModel;
        READ_ANIM(actor)[10] |= 8;
        firstActor = playerSlots[0].actor;
        __asm__("lw %0,%1" : "=r"(settingsOwner) : "m"(READ_PLAYER(actor)), "r"(firstActor));
        if (actor == firstActor)
            goto first_player_options;
        options = (PlayerOptions *)alternateOptions;
        if (actor == playerSlots[1].actor)
            options = (PlayerOptions *)((uint8_t *)options + 2 * sizeof(*options));
        goto options_ready;
assign_slot:
        /* The empty-slot branch rejoins the common player initialization. */
        {
            register PlayerSlot *slot __asm__("$2") =
                (PlayerSlot *)((uint8_t *)playerSlots + offset);
            __asm__("" : "=r"(slot) : "0"(slot));
            ((PlayerSlot *)((uint8_t *)playerSlots + offset))->actor = actor;
            *(PlayerSlot **)(actor + 32) = slot;
        }
        goto slot_ready;
first_player_options:
        options = &playerOptions[0];
options_ready:
        *(PlayerOptions **)(settingsOwner + 0x52c) = options;
        {
            register PlayerOptions *liveOptions __asm__("$2") =
                *(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c);
            __asm__("" : "=r"(liveOptions) : "0"(liveOptions));
            liveOptions->reserved_0c = 0;
        }
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->tick = levelTick;
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->reserved_14[0] = 0;
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->reserved_14[3] = 0;
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->reserved_14[4] = 0;
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->reserved_14[2] = 0;
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->reserved_14[1] = 0;
        READ_U16(READ_PTR(actor, 24), 14) = 0;
        goto model_ready;
    }
single_player:
    LevelGetHMDModel(commonSkinResource, defaultModel, (uint32_t *)(READ_PLAYER(actor) + 56));
    EGSAnimHMDCreate(READ_U32(READ_PLAYER(actor), 56), animationResources, 0, 30,
                     (uint8_t **)(actor + 8), 0);

model_ready:
    READ_U16(READ_ANIM(actor), 20) = READ_U16(actor, 2) + 8192;
    bounds = READ_PTR(READ_ANIM(actor), 16);
    __asm__("" : "=r"(bounds) : "0"(bounds));
    savedBounds = READ_U32(bounds, 24);
    READ_U32(bounds, 24) = 32;
    {
        register uint8_t *boundsForInit __asm__("$4") = READ_PTR(READ_ANIM(actor), 16);
        /* The low half of the previous extent is preserved across InitBxv. */
        __asm__ volatile(".set\tnoreorder\n\tjal InitBxv\n\tsll %0,%0,16\n\t.set\treorder"
                : "=r"(savedBounds)
                : "0"(savedBounds), "r"(boundsForInit), "m"(READ_U32(bounds, 24))
                : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13",
                  "$14", "$15", "$24", "$25", "$31", "hi", "lo", "memory");
    }
    __asm__ volatile("sra %0,%0,16" : "=r"(savedBounds) : "0"(savedBounds) : "memory");
    READ_U32(bounds, 24) = savedBounds;
    {
        register uint32_t cameraOffset __asm__("$2");
        register uint8_t *viewOwner __asm__("$3");
        __asm__("sll %0,%1,2" : "=r"(cameraOffset) : "r"(playerIndex), "r"(savedBounds));
        viewOwner = READ_PLAYER(actor);
        *(ViewSlot **)(viewOwner + 0xe0) = *(ViewSlot **)((uint8_t *)cameraSlots + cameraOffset);
    }
    GameCameraActivateAndDisplay(*(ViewSlot **)(READ_PLAYER(actor) + 0xe0), 1, actor);
    EGSCameraSetReferenceAnim((*(ViewSlot **)(READ_PLAYER(actor) + 0xe0))->camera,
                              (const uint32_t *)READ_ANIM(actor));
    EGSLensFlareInitCamera((*(ViewSlot **)(READ_PLAYER(actor) + 0xe0))->camera, 4, flareTextures);
    JoystickInit(playerIndex);
    {
        register PlayerOptions *options __asm__("$16");
        register uint32_t offset __asm__("$2");
        register PlayerOptions *base __asm__("$3");
        uint32_t device, slot;
        __asm__("sll %0,%1,4" : "=r"(offset) : "r"(playerIndex));
        offset += playerIndex;
        offset <<= 2;
        __asm__("" : "=r"(offset) : "0"(offset));
        base = playerOptions;
        __asm__("addu %0,%1,%2" : "=r"(options) : "r"(offset), "r"(base));
        device = 4;
        if (((PlayerOptions volatile *)options)->flags & 0x400)
            device = 3;
        __asm__("sll %0,%1,2" : "=r"(slot) : "r"(playerIndex), "r"(device));
        EGSDeviceControllerVibrate(device, slot, 0, 0);
        JoystickSetFlightControls(actor, (options->flags >> 9) & 1);
        __asm__("sll %0,%1,1" : "=r"(offset) : "r"(playerIndex));
        offset += playerIndex;
        offset <<= 4;
        offset += playerIndex;
        flightState[offset * 28 + 1] = (options->flags >> 11) & 1;
    }
    EGSDisplayAddAnim(renderCamera, READ_ANIM(actor));
    {
        register uint8_t *current __asm__("$3") = READ_ANIM(actor);
        register uint8_t *head __asm__("$2");
        __asm__("lw %0,%1" : "=r"(head) : "m"(cameraAnimationHead), "r"(current));
        anim = current;
        if (anim == head) {
            cameraAnimationId = -1;
        } else {
            register int32_t disabled __asm__("$2") = -1;
            __asm__("" : "=r"(disabled) : "0"(disabled));
            ((int8_t *)anim)[22] = disabled;
        }
    }
    CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
    CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)actor, 1, 0, 1, 0);
    *output = READ_U32(READ_ANIM(actor), 12);
    LevelGetGameObjectMatrix((int16_t)READ_U16(actor, 2), &scratch.spawn);
    {
        register uint8_t *subject __asm__("$4") = actor;
        register SpawnMatrix *matrix __asm__("$5") = &scratch.spawn;
        register int32_t relative __asm__("$6") = 0, heading __asm__("$7") = 0;
        register int32_t x __asm__("$3");
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$8");
        __asm__("lw %0,%1" : "=r"(x) : "m"(scratch.spawn.x),
                "r"(subject), "r"(matrix), "r"(relative), "r"(heading));
        __asm__("lw %0,%1" : "=r"(y) : "m"(scratch.spawn.y), "r"(x));
        __asm__("lw %0,%1" : "=r"(z) : "m"(scratch.spawn.z), "r"(y));
        primary = 1;
        __asm__("" : "=r"(primary) : "0"(primary), "r"(z));
        __asm__("" : "=r"(y) : "0"(y), "r"(primary));
        scratch.adjusted[1] = y;
        y += 105;
        scratch.adjusted[0] = x;
        scratch.adjusted[2] = z;
        scratch.adjusted[1] = y;
        *(volatile int32_t *)&scratch.spawn.x = x;
        *(volatile int32_t *)&scratch.spawn.y = y;
        *(volatile int32_t *)&scratch.spawn.z = z;
        MovementGobjInit(subject, matrix, relative, heading, primary);
    }
    MovementGobjInitCAS(actor, 30144, 99584, 4096, 3686, 1433, primary);
    PhysicsGobjBasicInit(actor, 4096, 1);
    iPlayerCollisionInit(actor);
    JoystickCameraRequestCutToBehind(actor);
    LevelGetModel((uint32_t)(uintptr_t)attachmentModel, &scratch.model);
    limit = actor == playerSlots[0].actor ? 4 : 1;
    for (index = 0; index < limit; index++) {
        uint8_t *attachment = (uint8_t *)(uintptr_t)EGSMemMalloc(40);
        EGSFrameCreate(&scratch.frame);
        EGSAnimSimpleCreate(scratch.model, scratch.frame, 0x04010000,
                            (uint8_t **)(attachment + 8));
        READ_U32(READ_ANIM(attachment), 24) = 0;
        READ_ANIM(attachment)[9] = 17;
        READ_U32(READ_ANIM(attachment), 24) = 0;
        READ_U32(attachment, 12) = 0;
        MovementGobjInit(attachment, &scratch.spawn, 0, 0, 0);
        PhysicsGobjBasicInit(attachment, 4096, 1);
        CollisionGobjBasicInit(attachment, -32767, 409, 3993, -1, -1);
        READ_PTR(attachment, 12)[258] = 5;
        READ_U16(attachment, 2) = 666;
        attachment[38] = 9;
        attachment[0] = 1;
        READ_U32(attachment, 16) = 0;
        READ_U32(attachment, 4) = 22;
        if (index == 0) {
            InitFunction_0B4C8(READ_PLAYER(actor) + 4, attachment, scratch.frame);
        } else {
            register uint32_t frame __asm__("$3") = scratch.frame;
            register uint32_t attachmentOffset __asm__("$2");
            __asm__("sll %0,%1,2" : "=r"(attachmentOffset) : "r"(index), "r"(frame));
            __asm__("sw %1,%0" : "=m"(*(uint8_t **)((uint8_t *)attachments + attachmentOffset))
                    : "r"(attachment));
            __asm__("sw %1,%0" : "=m"(*(uint32_t *)((uint8_t *)attachmentFrames + attachmentOffset))
                    : "r"(frame));
            attachment[37] = index - 1;
        }
    }
    LevelGetModel((uint32_t)(uintptr_t)optionalModel, &scratch.model);
    if (scratch.model != 0) {
        register uint8_t *extra __asm__("$2") = (uint8_t *)(uintptr_t)EGSMemMalloc(40);
        register uint32_t model __asm__("$4") = scratch.model;
        register uint32_t frame __asm__("$5") = READ_U32(READ_ANIM(actor), 12);
        register uint32_t mode __asm__("$6") = 0x04010000;
        __asm__("" : "=r"(extra), "=r"(model), "=r"(frame), "=r"(mode)
                : "0"(extra), "1"(model), "2"(frame), "3"(mode));
        *(uint8_t *volatile *)&extraObject = extra;
        __asm__("" : "=r"(extra) : "0"(extra), "m"(extraObject));
        EGSAnimSimpleCreate(model, frame, mode, (uint8_t **)(extra + 8));
        READ_U32(READ_ANIM(extraObject), 24) = 0;
        READ_ANIM(extraObject)[9] = 17;
        READ_U32(READ_ANIM(extraObject), 24) = 0;
    }
    {
        register int32_t id __asm__("$3") = (int16_t)READ_U16(actor, 2);
        register uint32_t stride __asm__("$2");
        register uint8_t *table __asm__("$3");
        register int32_t enabled __asm__("$2");
        __asm__("" : "=r"(id) : "0"(id));
        __asm__ volatile("sb $0,%0" : "=m"(actor[39]) : "r"(id));
        stride = id * 19;
        __asm__("" : "=r"(stride) : "0"(stride), "m"(actor[39]));
        table = aiObjectInfo;
        __asm__("" : "=r"(table) : "0"(table));
        __asm__("sll %0,%0,2" : "=r"(stride) : "0"(stride), "r"(table));
        __asm__("addu %0,%0,%1" : "=r"(table) : "r"(stride), "0"(table));
        *(uint8_t *volatile *)(actor + 24) = table + 56;
        __asm__("addiu %0,$0,1" : "=r"(enabled) : "m"(*(uint8_t **)(actor + 24)));
        actor[38] = enabled;
    }
    initFlagA = 0;
    initFlagB = 0;
    initWord = 0;
    initFlagC = 0;
    SysSoundClearCBINFO();
    initFlagD = 0;
    InitFunction_0C6B4(actor);
    player[268] = 0;
    PlayerInitTail(actor);
#undef READ_PLAYER
#undef READ_ANIM
#undef READ_U16
#undef READ_U32
#undef READ_PTR
}
