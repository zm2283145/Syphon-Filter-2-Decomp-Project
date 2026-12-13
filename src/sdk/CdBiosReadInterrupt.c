#include "sf/recovered.h"

/* Read the stable interrupt cause and drain the CD result FIFO. The
 * return mask selects the pending notifications. Register
 * constraints preserve live values across the inlined eight-byte copies. */
int32_t CdBiosReadInterrupt(void)
{
    extern volatile uint8_t *reg0[], *reg1[], *reg2[], *reg3[];
    extern volatile uint8_t lastCommand;
    extern volatile uint8_t events[];
    register volatile uint8_t *ev __asm__("$2");
    extern uint8_t syncResult[], readyResult[], endResult[];
    extern volatile int debugLevel;
    extern int driveStatus[], driveError[], asyncCommand[], hasStatus[];
    extern int doorOpens;
    extern char *commandNames[], diskError[], errorFormat[], unknownInterrupt[], numberFormat[];
    extern int printf(const char *, ...), puts(const char *);
    auto inline void copyResult(uint8_t *dest, volatile uint8_t *src);
    inline void copyResult(uint8_t *dest, volatile uint8_t *src)
    {
        int i;
        if (dest)
            for (i = 8; i--;)
                *dest++ = *src++;
    }
    register uint8_t *dst __asm__("$4");
    volatile uint8_t cause;
    volatile uint8_t result[8];
    int count, i;
    register int error __asm__("$17") = 0;
    *reg0[0] = 1;
    cause = *reg3[0] & 7;
    if (!cause)
        return 0;
    while (cause != (*reg3[0] & 7))
        cause = *reg3[0] & 7;
    for (count = 0; count < 8; count++) {
        if (!(*reg0[0] & 32))
            break;
        result[count] = *reg1[0];
    }
    for (i = count; i < 8; i++)
        result[i] = 0;
    *reg0[0] = 1;
    *reg3[0] = 7;
    *reg2[0] = 7;
    if (cause != 3 || hasStatus[lastCommand]) {
        if (!(driveStatus[0] & 16) && (result[0] & 16))
            doorOpens++;
        driveStatus[0] = result[0];
        driveError[0] = result[1];
        error = driveStatus[0] & 0x1d;
    }
    if (cause == 5 && debugLevel > 2) {
        printf(diskError);
        if (debugLevel > 2)
            printf(errorFormat, commandNames[lastCommand], driveStatus[0], driveError[0]);
    }
    switch (cause) {
    case 3:
        if (error) {
            events[0] = 5;
            copyResult(syncResult, result);
            return 2;
        }
        if (asyncCommand[lastCommand]) {
            events[0] = 3;
            copyResult(syncResult, result);
            return 1;
        }
        events[0] = 2;
        copyResult(syncResult, result);
        return 2;
    case 2:
        events[0] = error ? 5 : 2;
        copyResult(syncResult, result);
        return 2;
    case 1:
        if (error && count == 1)
            error = 0;
        {
            register int event __asm__("$3") = error ? 5 : 1;
            __asm__("" : : "r"(event));
            ev = events;
            ev[1] = event;
        }
        copyResult(readyResult, result);
        __asm__("" : : "r"(error));
        *reg0[0] = 0;
        *reg3[0] = 0;
        return 4;
    case 4:
        dst = endResult;
        __asm__("" : : "r"(dst));
        ev = events;
        ev[2] = 4;
        ev[1] = ev[2];
        copyResult(dst, result);
        copyResult(readyResult, result);
        return 4;
    case 5:
        dst = syncResult;
        __asm__("" : : "r"(dst));
        ev = events;
        ev[1] = 5;
        ev[0] = ev[1];
        copyResult(dst, result);
        copyResult(readyResult, result);
        return 6;
    default:
        puts(unknownInterrupt);
        printf(numberFormat, cause);
        return 0;
    }
}
