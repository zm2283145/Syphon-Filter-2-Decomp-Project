#include "sf/recovered.h"
/* US PsyQ SDK range. Read sector 16 and check the ISO 9660 identifier.
 * Register constraints preserve the retail call sequence and retry test. */
int32_t CdGetDiskType(void)
{
    extern int32_t VSync(int32_t);
    extern int32_t CdGetSector(void *, int32_t);
    extern int32_t CdReady(int32_t, uint8_t *);
    extern int32_t printError(const char *) __asm__("printf");
    extern int32_t strncmp(const char *, const char *, unsigned int);
    extern const char D_8010BE14[], D_8010BE24[];
    uint8_t pos[4];
    char sector[2048];
    uint8_t result[8], mode;
    int tries, status;

    mode = 0x80;
    CdControl(1, 0, result);
    if (result[0] & 0x10)
        return 0x10;
    {
        register int lba __asm__("$4") = 16;
        __asm__("" : "=r"(lba) : "0"(lba));
        CdIntToPos(lba, pos);
    }
    CdControl(14, (const SfCdLocation *)&mode, 0);
    VSync(3);
    CdControl(27, (const SfCdLocation *)pos, 0);
    tries = 0;
    for (;;) {
        status = CdReady(0, result);
        ++tries;
        if (status == 1 || tries >= 10)
            break;
        CdControl(27, (const SfCdLocation *)pos, 0);
    }
    /* Keep the final status test separate from the retry condition. */
    __asm__("" : "=r"(status) : "0"(status));
    if (status != 1) {
        if (result[0] & 0x10)
            return 0x10;
        if ((result[0] & 1) && (result[1] & 0x40)) {
            __asm__("" ::: "$4");
            printError(D_8010BE14);
            return 1;
        }
        if (result[0] & 2)
            return 1;
        return 0;
    }
    /* Pause the drive before transferring the sector. */
    {
        register int cmd __asm__("$4") = 9;
        register const SfCdLocation *parameters __asm__("$5") = 0;
        __asm__("" : "=r"(parameters) : "0"(parameters), "r"(cmd));
        CdControl(cmd, parameters, 0);
    }
    CdGetSector(sector, 512);
    if (strncmp(sector + 1, D_8010BE24, 5))
        return 1;
    return 2;
}
