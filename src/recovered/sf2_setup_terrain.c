#include "sf/recovered.h"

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
