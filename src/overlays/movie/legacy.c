#include "sf/recovered.h"

/* Earlier MOVIE reconstructions outside the current US source manifests. */

/* MOVIE.OVL +0x15E0. The prototype symbol name has not been established. */
void MovieFunction_15E0(uint32_t *addr, uint32_t size)
{
    extern volatile uint32_t *D_80146878;
    extern volatile uint32_t *D_80146840;
    extern volatile uint32_t *D_80146844;
    extern volatile uint32_t *D_80146848;
    extern volatile uint32_t *D_80146870;
    extern void MovieCallee_8014384C(void);

    MovieCallee_8014384C();
    *D_80146878 |= 0x88;
    *D_80146840 = (uint32_t)(addr + 1);
    *D_80146844 = ((size >> 5) << 16) | 0x20;
    *D_80146870 = *addr;
    *D_80146848 = 0x1000201;
}

/* MOVIE.OVL +0x1670. The prototype symbol name has not been established. */
void MovieFunction_1670(int32_t arg0, uint32_t arg1)
{
    extern int32_t *D_8014684C;
    extern int32_t *D_80146850;
    extern int32_t *D_80146854;
    extern int32_t *D_80146878;
    extern void MovieCallee_801438E0(void);

    MovieCallee_801438E0();
    *D_80146878 |= 0x88;
    *D_80146854 = 0;
    *D_8014684C = arg0;
    *D_80146850 = ((arg1 >> 5) << 0x10) | 0x20;
    *D_80146854 = 0x01000200;
}

int32_t movieCardResultCode(int32_t status)
{
    int32_t result = 0;
    switch (status) {
    case 0:
        break;
    case 2:
        result = 1;
        break;
    default:
        result = status | 0x8000;
        break;
    case 4:
        result = 3;
        break;
    case 1:
        result = 2;
        break;
    }
    return result;
}
void movieCardMakeDeviceName(int32_t port, char *name)
{
    extern const struct SF2CardDeviceName {
        char text[6];
    } movieCardDeviceNameTemplate;
    *(struct SF2CardDeviceName *)name = movieCardDeviceNameTemplate;
    name[2] = port / 16 + '0';
    name[3] = port % 16 + '0';
}

/* MOVIE.OVL +0x34F0: poll the eight stream events and clear the associated
 * status words. Volatile preserves the retail load after each chained store. */
void MovieFunction_34F0(void)
{
    extern int32_t D_80147820;
    extern int32_t D_80147824;
    extern int32_t D_80147828;
    extern int32_t D_8014782C;
    extern int32_t D_80147830;
    extern int32_t D_80147834;
    extern int32_t D_80147838;
    extern int32_t D_8014783C;
    extern volatile int32_t movieEventSpError;
    extern volatile int32_t movieEventSpErrorx;
    extern volatile int32_t movieEventSpIOE;
    extern volatile int32_t movieEventSpIOEx;
    extern volatile int32_t movieEventSpNewcard;
    extern volatile int32_t movieEventSpNewcardx;
    extern volatile int32_t movieEventSpTimeout;
    extern volatile int32_t movieEventSpTimeoutx;

    TestEvent(D_80147820);
    TestEvent(D_80147824);
    TestEvent(D_80147828);
    TestEvent(D_8014782C);
    TestEvent(D_80147830);
    TestEvent(D_80147834);
    TestEvent(D_80147838);
    TestEvent(D_8014783C);

    movieEventSpNewcard = 0;
    movieEventSpTimeout = movieEventSpNewcard;
    movieEventSpError = movieEventSpTimeout;
    movieEventSpIOE = movieEventSpError;
    movieEventSpNewcardx = 0;
    movieEventSpTimeoutx = movieEventSpNewcardx;
    movieEventSpErrorx = movieEventSpTimeoutx;
    movieEventSpIOEx = movieEventSpErrorx;
}

/* MOVIE.OVL +0x183C: report an MDEC status, clear two DMA registers,
 * read the second register back, and restart the MDEC control register. */
int32_t MovieFunction_183C(int32_t arg0)
{
    extern uint8_t D_801421BC[];
    extern int32_t *D_80146848;
    extern volatile int32_t *D_80146854;
    extern volatile int32_t *movieMdec1Reg;

    printf((int32_t)D_801421BC, arg0);
    *movieMdec1Reg = 0x80000000;
    *D_80146848 = 0;
    *D_80146854 = 0;
    (void)*D_80146854;
    *movieMdec1Reg = 0x60000000;
    return 0;
}
