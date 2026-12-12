#include "sf/recovered.h"

int __relocDispatch(int event, unsigned *entry, int arg, int value)
{
    typedef int (*Handler)(int, int, int, int);
    typedef struct {
        char reserved[0x30];
        char *image;
        char unused[0x38];
        unsigned bnrOffset;
    } LevelHeader;
    extern LevelHeader *levelLoadHeader;
    extern char moduleFormat[7];
    extern void EGSHogGetBlockByName(char **, char *, unsigned *);
    register unsigned *module __asm__("$23") = entry;
    register int savedValue __asm__("$18") = value;
    char name[32];
    char *hog;
    Handler dispatch;

    __asm__("" : "=r"(module) : "0"(module));
    if (!(module[1] & 1)) {
        hog = levelLoadHeader->image + levelLoadHeader->bnrOffset;
        sprintf(name, moduleFormat, module + 2);
        EGSHogGetBlockByName(&hog, name, module);
        module[1] |= 1;
    }
    dispatch = (Handler)module[0];
    /* BNR code expects its module base in s7 as well as the call target in v0. */
    module = (unsigned *)dispatch;
    __asm__ volatile("" : "=r"(dispatch) : "0"(dispatch), "r"(module));
    return dispatch(event, 0, arg, savedValue);
}
