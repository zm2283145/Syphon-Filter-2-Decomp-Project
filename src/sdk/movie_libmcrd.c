#include "sf/recovered.h"

int32_t MemCardCreateFile(int32_t channel, char *file, int32_t size)
{
    typedef struct { int32_t command, result, step, channels, channel; } CardState;
    extern CardState mcState;
    extern int32_t printf(const char *, ...);
    extern int32_t _card_create2(int32_t, char *, int32_t);
    extern int32_t mcError(int32_t);
    extern void mcPath(int32_t, char *);
    extern char *strcat(char *, const char *);
    register char *name __asm__("$17") = file;
    char path[32];
    int32_t result;
    extern const char mcBusy[];
    register CardState *state __asm__("$18");
    register int32_t blocks __asm__("$19");
    __asm__("" : "=r"(name) : "0"(name));
    state = &mcState;
    blocks = size;
    __asm__("" : "=r"(state) : "0"(state));

    if (state->command) {
        printf(mcBusy);
        return -1;
    }
    goto create;
full:
    return 7;
unformatted:
    return 4;
exists:
    return 6;
create:
    mcPath(channel, path);
    strcat(path, name);
    state->channels |= 1 << channel;
    __asm__("" : : "m"(state->channels) : "memory");
    result = _card_create2(channel, name, blocks);
    if (result) {
        if (result == -1)
            goto full;
        if (result == -2)
            goto unformatted;
        if (result == -3)
            goto exists;
        if (result == 4)
            return 2;
        return mcError(result);
    }
    return 0;
}

int32_t MemCardFormat(int32_t channel)
{
    typedef struct { int32_t command, result, step, channels, channel; } CardState;
    extern CardState mcState;
    extern int32_t printf(const char *, ...);
    extern int32_t _card_format2(int32_t);
    extern int32_t mcError(int32_t);
    int32_t result;
    extern const char mcBusy[];
    CardState *state = &mcState;
    __asm__("" : "=r"(state) : "0"(state));

    if (state->command) {
        printf(mcBusy);
        return -1;
    }
    result = _card_format2(channel);
    if (result) {
        if (result == 4)
            return 2;
        return mcError(result);
    }
    return 0;
}
