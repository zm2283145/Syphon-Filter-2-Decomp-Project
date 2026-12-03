#include "sf/recovered.h"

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