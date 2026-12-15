#include "sf/recovered.h"

SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name)
{
    char buffer[40];
    char *separator;
    const uint8_t *item;
    int32_t index;
    uint32_t offset;
    uint32_t sectors;
    if (gFogHeader) {
        separator = strrchr(name, '\\');
        /* The original leaves the buffer unchanged without a separator. */
        if (separator)
            strcpy(buffer, separator + 1);
        separator = strchr(buffer, ';');
        if (separator)
            *separator = 0;
        for (index = 0, offset = 16; index < 20; ++index, offset += 28) {
            item = (const uint8_t *)(uintptr_t)gFogHeader + offset;
            if (!strcmp((const char *)item, buffer)) {
                CdIntToPos((int32_t)(
                    ((const uint32_t *)(uintptr_t)gFogHeader)[2] +
                    *(const uint32_t *)(item + 20)), entry->location.byte);
                sectors = *(const uint32_t *)(item + 24);
                if (!sectors)
                    return 0;
                entry->size = sectors << 11;
                return entry;
            }
        }
    }
    return CdSearchFile(entry, name);
}

void FileCloseFog(void)
{
    if (gFogHeader) {
        EGSFileClose(&gFogFilePtr);
        gFogHeader = 0;
    }
}

/* EGSFileOpenFog: SYPHON.MAP name (port of SF3's match). Closes the previous fog file, opens 'name', reads its first
 * sector, keeps the 144-byte header in fogHeader (gFogHeader points at it) and stores the file's start sector at +8. */
int32_t EGSFileOpenFog(char *name)
{
    extern int32_t EGSFileOpen_l(const char *name, SfAddress *file) __asm__("EGSFileOpen");
    extern int32_t EGSFileRead_l(void *file, void *buffer, uint32_t size, uint32_t *read) __asm__("EGSFileRead");
    extern void EGSMiscMemcpy_l(void *destination, const void *source, uint32_t words) __asm__("EGSMiscMemcpy");
    extern uint8_t fogHeader[];
    uint8_t buffer[2048];
    uint32_t read;

    FileCloseFog();
    if (EGSFileOpen_l(name, &gFogFilePtr) == 0) {
        EGSFileRead_l((void *)gFogFilePtr, buffer, 2048, &read);
        EGSMiscMemcpy_l(fogHeader, buffer, 144);
        gFogHeader = (SfAddress)fogHeader;
        *(int32_t *)((uint8_t *)gFogHeader + 8) = CdPosToInt((const uint8_t *)gFogFilePtr);
        return 1;
    }
    return 0;
}

SfAddress FindFreeFile(void)
{
    int32_t i;
    int32_t offset;
    uint32_t marker;
    if (!sf2_files_initialized) {
        sf2_files_initialized = 1;
        marker = 0xcacacacau;
        __asm__("" : "=r"(marker) : "0"(marker));
        for (offset = 80; offset >= 0; offset -= 20)
            *(uint32_t *)((uint8_t *)gFileArray + offset + 4) = marker;
    }
    for (i = 0; i < 5; ++i) {
        if (gFileArray[i].word[1] == 0xcacacacau) {
            gFileArray[i].word[1] = 0;
            return (SfAddress)(uintptr_t)&gFileArray[i];
        }
    }
    return 0;
}

int32_t fileSetCdLocation(SfFileSlot *file)
{
    int32_t attempt = 0;
    int32_t status = 0;
    while (!status && attempt++ < 10) {
        status = CdControl(2, (const SfCdLocation *)((const uint8_t *)file + 12), 0);
        if (status == 1)
            status = CdControl(21, 0, 0);
    }
    if (!status) {
        fileCallErrorCallback(37);
        return 37;
    }
    return 0;
}

int32_t EGSFileOpen(const char *name, SfAddress *file)
{
    SfCdFileInfo entry;
    SfCdFileInfo *found;
    int32_t attempt;
    int32_t pause_status;
    uint32_t sector;
    int32_t result;

    if (!name || !file)
        return 1;
    if (gIsStreamingFlag == 1) {
        pause_status = EGSFileStreamPause(0);
        if (pause_status)
            return pause_status;
    }
    *file = FindFreeFile();
    if (!*file)
        return 3;
    attempt = 0;
    found = 0;
    while (!found && attempt++ < 5)
        found = EGSFileSearchCD(&entry, name);
    if (!found) {
        ((SfFileSlot *)(uintptr_t)*file)->word[1] = 0xcacacacau;
        *file = 0;
        fileCallErrorCallback(5);
        return 5;
    }
    if (entry.size) {
        sector = (uint32_t)CdPosToInt(entry.location.byte);
        *(SfCdLocation *)(uintptr_t)*file = entry.location;
        ((SfFileSlot *)(uintptr_t)*file)->word[1] = entry.size;
        ((SfFileSlot *)(uintptr_t)*file)->word[2] =
            sector + ((entry.size + 2047u) >> 11) - 1u;
        *(SfCdLocation *)((uint8_t *)(uintptr_t)*file + 12) = entry.location;
        ((SfFileSlot *)(uintptr_t)*file)->word[4] = entry.size;
        result = fileSetCdLocation((SfFileSlot *)(uintptr_t)*file);
    } else {
        ((SfFileSlot *)(uintptr_t)*file)->word[1] = 0xcacacacau;
        *file = 0;
        fileCallErrorCallback(4);
        result = 4;
    }
    return result;
}

uint32_t EGSFileGetBufferSize(const uint8_t *file, uint32_t *size)
{
    if (!file || !size)
        return 1;
    if (*(const int32_t *)(file + 8) < 0)
        *size = *(const uint32_t *)(file + 4);
    else
        *size = ((*(const uint32_t *)(file + 4) + 2047u) >> 11) << 11;
    return 0;
}

int32_t EGSFileRead(SfFileSlot *file, void *buffer, uint32_t size, uint32_t *read)
{
    uint32_t sectors;
    uint32_t requested;
    uint32_t rounded;
    int32_t attempt;
    int32_t status;
    int32_t pause_status;
    register int32_t result __asm__("$2");

    if (!file || !buffer || ((int32_t)file->word[2] >= 0 && size < 2048) || !read) {
        /* Preserve the original guest-memory write, even for a null output. */
        *read = 0;
        return 1;
    }
    if (!file->word[4]) {
        *read = 0;
        return 0;
    }
    if (gIsStreamingFlag == 1) {
        pause_status = EGSFileStreamPause(0);
        if (pause_status) {
            *read = 0;
            return pause_status;
        }
    }
    requested = size >> 11;
    rounded = requested << 11;
    if (file->word[4] >= rounded) {
        sectors = requested;
        *read = rounded;
    } else {
        sectors = (file->word[4] + 2047u) >> 11;
        *read = file->word[4];
    }
    attempt = 0;
    status = 0;
    while (!status && attempt++ < 10) {
        status = CdControl(2, (const SfCdLocation *)((const uint8_t *)file + 12), 0);
        if (status) {
            CdRead(sectors, buffer, 128);
            status = CdReadSync(0, 0) != -1;
        }
    }
    if (status) {
        CdIntToPos((int32_t)((uint32_t)CdPosToInt(
            (const uint8_t *)file + 12) + sectors),
            (uint8_t *)file + 12);
        file->word[4] -= *read;
        result = 0;
    } else {
        *read = 0;
        fileCallErrorCallback(36);
        result = 36;
    }
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

int32_t EGSFileRewind(SfFileSlot *file)
{
    if (!file)
        return 1;
    if ((int32_t)file->word[2] < 0)
        return 4;
    if (gIsStreamingFlag == 1)
        EGSFileStreamPause(0);
    *(SfCdLocation *)((uint8_t *)file + 12) = *(const SfCdLocation *)file;
    file->word[4] = file->word[1];
    return fileSetCdLocation(file);
}

int32_t EGSFileClose(SfAddress *file)
{
    if (!file || !*file)
        return 1;
    if (gIsStreamingFlag == 1 && *file == gStreamFilePointer)
        EGSFileStreamPause(1);
    ((SfFileSlot *)(uintptr_t)*file)->word[1] = 0xcacacacau;
    *file = 0;
    return 0;
}

void fileCallErrorCallback(int32_t error)
{
    if (gFileErrorCallback)
        gFileErrorCallback(error);
}

/* Periodic callback registered by EGSFileStreamPlay. Once CdSync reports the
 * seek is complete it retries the CdControl seek and CdRead2 up to ten times,
 * reporting error 0x25 and pausing the stream if every try fails. */
void checkStreamReadyCallback(void) {
    extern uint8_t gPlaySoundOnlyFlag;
    extern int32_t gCheckStreamReadyCallbackID;
    extern int32_t D_8011EE58;
    extern void EGSDeviceCounterUnsetPeriodicCallback(int32_t);
    extern int32_t CdRead2(int32_t);
    extern void checkEndOfStreamCallback(void);
    int32_t r = 0;
    int32_t i = 0;
    uint8_t result[8];

    CdSync(1, result);
    if (result[0] == 2) {
        if (gCheckStreamReadyCallbackID != 0) {
            EGSDeviceCounterUnsetPeriodicCallback(gCheckStreamReadyCallbackID);
        }
        gCheckStreamReadyCallbackID = 0;
        while (r == 0) {
            if (++i > 10) {
                break;
            }
            r = CdControl(2, (const SfCdLocation *)(gStreamFilePointer + 0xC), 0);
            if (r == 1) {
                r = CdRead2(gPlaySoundOnlyFlag == 1 ? 0xC0 : 0x1C0);
            }
        }
        if (r == 0) {
            fileCallErrorCallback(0x25);
            EGSFileStreamPause(1);
        } else if (gPlaySoundOnlyFlag == 1 && D_8011EE58 == 0) {
            EGSDeviceCounterSetPeriodicCallback((SfAddress)checkEndOfStreamCallback, 3, (SfAddress *)&D_8011EE58);
        }
    }
}

void checkEndOfStreamCallback(void)
{
    uint8_t result[8];
    uint8_t position[4];
    if (CdControl(16, 0, result) == 1) {
        position[0] = result[0];
        position[1] = result[1];
        position[2] = result[2];
        if (CdPosToInt(position) > *(int *)(gStreamFilePointer + 8) - 12)
            EGSFileStreamPause(1);
    }
}

/* EGSFileStreamPlay: SYPHON.MAP name (port of SF3's match). Starts streaming 'file' (pausing a running stream first),
 * records the end-of-stream callback and sound-only flag and registers checkStreamReadyCallback as a periodic
 * counter callback. Returns 1 for no file, else the first non-zero status, else 0. */
int32_t EGSFileStreamPlay(SfAddress file, uint8_t soundOnly, SfAddress endCallback)
{
    extern uint8_t gPlaySoundOnlyFlag;
    extern SfAddress gEndOfStreamCallback;
    extern int32_t gCheckStreamReadyCallbackID;
    extern void checkStreamReadyCallback(void);
    int status;

    if (file == 0)
        return 1;
    if (gIsStreamingFlag == 1) {
        status = EGSFileStreamPause(0);
        if (status)
            return status;
    }
    gStreamFilePointer = file;
    gEndOfStreamCallback = endCallback;
    gPlaySoundOnlyFlag = soundOnly;
    gIsStreamingFlag = 1;
    status = EGSDeviceCounterSetPeriodicCallback((SfAddress)checkStreamReadyCallback, 1, (SfAddress *)&gCheckStreamReadyCallbackID);
    if (status)
        return status;
    return 0;
}

/* EGSFileStreamPause: stops a running stream: removes the stream-ready and end-of-stream counter callbacks, clears the streaming flag, runs and clears the end-of-stream callback, then sends CdlPause (mode 1) or CdlSetmode (up to 10 tries); on success copies three bytes of the local CD block into the stream file record (+12..+14) and forgets the stream, on failure reports error 37. Ported from the SF3 decomp (egs_file_stream_pause.c) with SF2 globals and the recovered.h prototype */
int32_t EGSFileStreamPause(int32_t mode)
{
    extern void (*gEndOfStreamCallback)(void);
    extern int32_t D_8011EE58;
    extern int32_t gCheckStreamReadyCallbackID;
    extern int EGSDeviceCounterUnsetPeriodicCallback(int32_t id);
    uint8_t loc[8];
    uint8_t param[8];
    int ok = 0;
    int i;
    uint8_t cmd;
    uint8_t *arg;

    param[0] = 0x80;
    if (!gIsStreamingFlag)
        return 0;
    if (gCheckStreamReadyCallbackID)
        EGSDeviceCounterUnsetPeriodicCallback(gCheckStreamReadyCallbackID);
    gCheckStreamReadyCallbackID = 0;
    if (D_8011EE58)
        EGSDeviceCounterUnsetPeriodicCallback(D_8011EE58);
    D_8011EE58 = 0;
    if (!gIsStreamingFlag)
        return 0;
    gIsStreamingFlag = 0;
    if (gEndOfStreamCallback)
        gEndOfStreamCallback();
    gEndOfStreamCallback = 0;
    i = 0;
    while (ok == 0) {
        if (++i > 10)
            break;
        if ((uint8_t)mode == 1) {
            cmd = 9;
            arg = 0;
        } else {
            cmd = 14;
            arg = param;
        }
        ok = CdControl(cmd, (const SfCdLocation *)arg, 0);
    }
    if (!ok) {
        fileCallErrorCallback(37);
        return 37;
    }
    ((uint8_t *)gStreamFilePointer)[12] = loc[0];
    ((uint8_t *)gStreamFilePointer)[13] = loc[1];
    ((uint8_t *)gStreamFilePointer)[14] = loc[2];
    gStreamFilePointer = 0;
    return 0;
}

int32_t EGSHogOpen_Common(SfAddress file, uint32_t parameter, SfAddress *hog,
                         uint8_t *buffer, uint32_t reserved)
{
    uint32_t size;
    uint32_t read;
    int32_t status;
    status = EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &size);
    if (status != 0) {
        EGSFileClose(&file);
        return status;
    }
    if (buffer == 0) {
        buffer = (uint8_t *)(uintptr_t)EGSMemMalloc((int32_t)size);
        if (buffer == 0)
            return 3;
    }
    status = EGSFileRead((SfFileSlot *)(uintptr_t)file, buffer, size, &read);
    if (status != 0) {
        EGSFileClose(&file);
        goto failed;
    }
    status = EGSFileClose(&file);
    if (status != 0) {
failed:
        EGSMemFree((SfAddress)(uintptr_t)buffer);
        return status;
    }
    if (hog != 0) {
        if (*hog == 0) {
            *hog = EGSMemMalloc(8);
            if (*hog == 0) {
                EGSMemFree((SfAddress)(uintptr_t)buffer);
                return 3;
            }
        }
        ((SfHog *)(uintptr_t)*hog)->header = (SfAddress)(uintptr_t)buffer;
    }
    return 0;
}

int32_t EGSHogOpenDirectoryOnly(const char *name, uint32_t parameter,
                               SfAddress *header)
{
    SfAddress file;
    uint32_t read;
    uint8_t *buffer = (uint8_t *)(uintptr_t)EGSMemMalloc(2048);
    int32_t size;
    if (name == 0)
        return 1;
    if (EGSFileOpen(name, &file) != 0)
        return 4;
    if (EGSFileRead((SfFileSlot *)(uintptr_t)file, buffer, 2048, &read) != 0)
        goto failed;
    size = 2048;
    if (size < (int32_t)((SfHogHeader *)buffer)->data_offset)
        size = (int32_t)((SfHogHeader *)buffer)->data_offset;
    if (size <= 2048)
        goto ready;
    EGSMemFree((SfAddress)(uintptr_t)buffer);
    buffer = (uint8_t *)(uintptr_t)EGSMemMalloc(size);
    if (EGSFileRewind((SfFileSlot *)(uintptr_t)file) != 0)
        goto failed;
    if (EGSFileRead((SfFileSlot *)(uintptr_t)file, buffer,
                    (uint32_t)size, &read) == 0)
        goto ready;
failed:
    EGSFileClose(&file);
    return 4;
ready:
    *header = (SfAddress)(uintptr_t)buffer;
    EGSFileClose(&file);
    return 0;
}

int32_t EGSHogOpen(const char *name, uint32_t parameter, SfAddress *hog)
{
    SfAddress file;
    int32_t status;
    if (name == 0 || name == &sf2_hog_name_sentinel || hog == 0)
        return 1;
    *hog = 0;
    status = EGSFileOpen(name, &file);
    if (status == 0)
        status = EGSHogOpen_Common(file, parameter, hog, 0, 0);
    return status;
}

uint32_t EGSHogGetBlockCount(const SfHog *hog)
{
    const SfHogHeader *header;
    if (hog == 0)
        return 1;
#ifdef SF_PS1_MATCHING
    header = (const SfHogHeader *)(uintptr_t)hog->header;
#else
    header = (const SfHogHeader *)sf_address_to_pointer(hog->header);
#endif
    if (header == 0)
        return 1;
    return header->block_count;
}

int32_t EGSHogGetBlock(const SfHog *hog, int32_t index, SfAddress *block)
{
    const SfHogHeader *header;
    const uint32_t *offsets;
    SfAddress address;
    if (hog == 0)
        return 1;
    address = hog->header;
    header = (const SfHogHeader *)(uintptr_t)address;
    if (header == 0 || block == 0)
        return 1;
    if (index < 0 || index >= (int32_t)header->block_count)
        return 14;
    offsets = (const uint32_t *)(uintptr_t)(address + header->offsets_offset);
    *block = address + header->data_offset + offsets[index];
    return 0;
}

int32_t EGSHogGetBlockSize(const SfHog *hog, int32_t index, uint32_t *size)
{
    const SfHogHeader *header;
    const uint32_t *offsets;
    register SfAddress entry __asm__("$3");
    SfAddress address;
    uint32_t current;
    uint32_t next;
    if (hog == 0)
        return 1;
    address = hog->header;
    header = (const SfHogHeader *)(uintptr_t)address;
    if (header == 0)
        return 1;
    if (index < 0 || index >= (int32_t)header->block_count)
        return 14;
    entry = (uint32_t)index * 4u;
    __asm__("" : "=r"(entry) : "0"(entry));
    entry += address + header->offsets_offset;
    __asm__("" : "=r"(entry) : "0"(entry));
    offsets = (const uint32_t *)(uintptr_t)entry;
    current = offsets[0];
    next = offsets[1];
    /* The original does not check the output pointer. */
    *size = next - current;
    return 0;
}

uint32_t EGSHogGetBlockByName(uint32_t *handle, const char *name, uint32_t *output)
{
    struct header { uint32_t opaque00; int32_t count; uint32_t entries, names, payload; };
    extern int32_t strcmp();
    uint8_t observed_frame_area_10[8];
    uint32_t offset, names;
    int32_t index;
    uint8_t byte;
    if (handle == 0 || handle[0] == 0 || name == 0)
        return 1;
    offset = 0;
    if (output == 0)
        return 1;
    index = 0;
    if (((struct header *)handle[0])->count <= 0)
        return 5;
    do {
        if (strcmp(name, (const char *)(handle[0] + ((struct header *)handle[0])->names + offset)) == 0)
            break;
        names = handle[0] + ((struct header *)handle[0])->names;
        if (((uint8_t *)(names + offset++))[0] != 0) {
            uint32_t cursor = offset + names;
            do {
                byte = ((uint8_t *)(cursor++))[0];
                ++offset;
            } while (byte != 0);
        }
        ++index;
    } while (index < ((struct header *)handle[0])->count);
    if (index >= ((struct header *)handle[0])->count)
        return 5;
    *output = handle[0] + ((struct header *)handle[0])->payload
        + ((uint32_t *)(handle[0] + ((struct header *)handle[0])->entries))[index];
    return 0;
}

int32_t EGSHogGetIdByName(SfHog *hog, const char *name)
{
    SfHogHeader *header;
    const uint8_t *names;
    uint32_t offset;
    int32_t index;
    register int32_t result __asm__("$2");
    for (index = 0, offset = 0;
         index < (int32_t)((SfHogHeader *)(uintptr_t)hog->header)->block_count;
         ++index) {
        if (!strcmp(name, (const char *)(uintptr_t)(
                hog->header +
                ((SfHogHeader *)(uintptr_t)hog->header)->names_offset) + offset))
            break;
        names = (const uint8_t *)(uintptr_t)(
            hog->header + ((SfHogHeader *)(uintptr_t)hog->header)->names_offset);
        while (names[offset++]) {
        }
    }
    header = (SfHogHeader *)(uintptr_t)hog->header;
    result = index < (int32_t)header->block_count ? index : -1;
    __asm__("" : "=r"(result) : "0"(result));
    return result;
}

int32_t EGSHogGetBlockName(SfHog *hog, int32_t index, SfAddress *name)
{
    uint32_t offset;
    int32_t current;
    if (hog == 0 || hog->header == 0 || name == 0)
        return 1;
    if (index < 0 || index >= (int32_t)(
            (SfHogHeader *)(uintptr_t)hog->header)->block_count)
        return 14;
    for (current = 0, offset = 0; current < index; ++current) {
        while (((const uint8_t *)(uintptr_t)(
                hog->header +
                ((SfHogHeader *)(uintptr_t)hog->header)->names_offset))[offset++]) {
        }
    }
    *name = hog->header +
        ((SfHogHeader *)(uintptr_t)hog->header)->names_offset + offset;
    return 0;
}

int32_t EGSHogGetBlockInfoFromHeader(SfHogSectorHeaderView *header,
                                    const char *name, uint32_t *offset,
                                    uint32_t *size)
{
    const uint8_t *current = (const uint8_t *)header + header->prefix.names_offset;
    uint32_t *offsets = (uint32_t *)(
        (const uint8_t *)header + header->prefix.offsets_offset);
    uint32_t index;
    for (index = 0; index < header->prefix.block_count; ++index) {
        if (!strcmp(name, (const char *)current))
            break;
        while (*current++) {
        }
    }
    if (index >= header->prefix.block_count)
        return 0;
    /* Outputs can alias the header or offset table. */
    *offset = header->prefix.data_offset + offsets[index];
    if (index == header->prefix.block_count - 1)
        *size = header->tail_size_word - offsets[index] - 2048;
    else
        *size = offsets[index + 1] - offsets[index];
    return 1;
}

int32_t EGSFileReadHogDirectory(SfFileSlot *file, SfHogSectorHeaderView *header)
{
    uint32_t read;
    if (EGSFileRead(file, header, 2048, &read) != 0)
        return 0;
    header->start_sector = CdPosToInt((const uint8_t *)file);
    header->tail_size_word = file->word[1];
    return 1;
}
