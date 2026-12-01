#include "sf/recovered.h"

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
