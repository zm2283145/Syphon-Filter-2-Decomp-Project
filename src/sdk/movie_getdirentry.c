#include "sf/recovered.h"

int32_t MemCardGetDirentry(int32_t slot, char *file, void *buffer,
                           int32_t *total, volatile int32_t skip, volatile int32_t limit)
{
    typedef struct { int32_t command, result, step, channels, channel; } CardState;
    extern CardState mcState;
    extern int32_t printf(const char *, ...);
    typedef struct { uint32_t words[10]; } DirEntry;
    extern void mcPath(int32_t, char *);
    extern char *strcat(char *, const char *);
    extern void _clr_card_event(void);
    extern int32_t _get_card_event_x(void);
    extern int32_t mcError(int32_t);
    extern DirEntry *firstfile(char *, DirEntry *);
    extern DirEntry *nextfile(DirEntry *);
    extern uint32_t MemCardCallback(uint32_t);
    extern int32_t MemCardSync(int32_t, int32_t *, int32_t *);
    extern int32_t MemCardAcceptCallback(int32_t *);
    extern void UserFuncOpen(int32_t (*)(int32_t *));
    extern const char mcAlreadyOpen[];
    extern uint32_t mcCallbackBackup;
    /* mcChannel is the independent direct reference to mcState.channel. */
    extern int32_t mcChannel;
    char path[32];
    DirEntry entry, *found;
    int32_t result;
    int32_t offset;
    /* Preserve the SDK register allocation with empty constraints. */
    register int32_t bound __asm__("$2");
    register int32_t drive __asm__("$4");
    register int32_t span __asm__("$8");
    register int32_t sync __asm__("$4");
    int32_t count;
    register uint32_t displacement __asm__("$20");
    uint32_t *end;
    register uint32_t *stop __asm__("$8");
    register int32_t retries __asm__("$18");
    register int32_t index __asm__("$17");
    int32_t *files;
    extern const char mcBusy[];
    register int32_t channel __asm__("$22") = slot;
    register char *name __asm__("$17") = file;
    register void *dir __asm__("$23") = buffer;
    register CardState *head __asm__("$16");
    register CardState *state __asm__("$19");

    __asm__("" : "=r"(channel), "=r"(name), "=r"(dir) : "0"(channel), "1"(name), "2"(dir));

    head = &mcState;
    __asm__("" : "=r"(head) : "0"(head));
    files = total;
    __asm__("" : : "m"(result), "m"(files));

    offset = skip;
    drive = channel;
    if (head->command) {
        printf(mcBusy);
        return -1;
    }
    __asm__("" : "=r"(drive) : "0"(drive));
    mcPath(drive, path);
    strcat(path, name);
    retries = 0;
    __asm__("" : "=r"(retries) : "0"(retries));
    index = 0;
    __asm__("" : "=r"(index) : "0"(index));
    result = 0;
    head->channels |= 1 << channel;
    __asm__("" : : "m"(head->channels) : "memory");
    span = limit;
    __asm__("" : "=r"(span) : "0"(span));
    bound = offset + span;
    __asm__("" : "=r"(bound) : "0"(bound));
    count = 0;
    if (bound > 0) {
        state = head;
        __asm__("" : "=r"(state) : "0"(state));
        stop = &entry.words[8];
        __asm__("" : "=r"(stop) : "0"(stop));
        end = stop;
        __asm__("" : : "m"(end));
        __asm__("" : "=r"(count) : "0"(count));
        displacement = 0;
        do {
            if (index == 0) {
                do {
                    _clr_card_event();
                    found = firstfile(path, &entry);
                    if (found)
                        break;
                    result = mcError(_get_card_event_x());
                    if (!result)
                        break;
                    /* Four failed directory reads trigger synchronous acceptance. */
                    if (++retries >= 4) {
                        register int32_t command __asm__("$8");
                        register int32_t (*cb)(int32_t *) __asm__("$4");
                        mcCallbackBackup = MemCardCallback(0);
                        command = 2;
                        if (state->command > 0) {
                            printf(mcAlreadyOpen);
                        } else {
                            cb = MemCardAcceptCallback;
                            __asm__("" : : "r"(cb), "r"(command));
                            state->command = command;
                            state->result = 0;
                            state->step = 0;
                            __asm__("" : : "m"(state->step) : "memory");
                            mcChannel = channel;
                            UserFuncOpen(cb);
                        }
                        sync = 0;
                        __asm__("" : "=r"(sync) : "0"(sync));
                        MemCardSync(sync, 0, &result);
                        MemCardCallback(mcCallbackBackup);
                        return result;
                    }
                } while (1);
            } else {
                found = nextfile(&entry);
            }
            if (!found)
                break;
            if (index >= offset && dir) {
                /* Copy the 40-byte directory entry in two groups of four words
                 * and a final pair, retaining the SDK block-copy order. */
                register uint32_t *out __asm__("$7") = (uint32_t *)(displacement + (uint32_t)dir);
                register uint32_t *in __asm__("$6") = entry.words;
                register uint32_t a __asm__("$2"), b __asm__("$3");
                register uint32_t c __asm__("$4"), d __asm__("$5");
                do {
                    a = in[0];
                    b = in[1];
                    c = in[2];
                    d = in[3];
                    __asm__("" : : "r"(a), "r"(b), "r"(c), "r"(d), "r"(out), "r"(in));
                    out[0] = a;
                    out[1] = b;
                    out[2] = c;
                    out[3] = d;
                    __asm__("" : : "m"(*out) : "memory");
                    in += 4;
                    stop = end;
                    out += 4;
                } while (in != stop);
                __asm__("" : "=r"(in), "=r"(out) : "0"(in), "1"(out));
                a = in[0];
                b = in[1];
                __asm__("" : : "r"(a), "r"(b));
                out[0] = a;
                out[1] = b;
                __asm__("" : : "m"(*out) : "memory");
                displacement += sizeof(DirEntry);
                count++;
            }
            span = limit;
            __asm__("" : "=r"(span) : "0"(span));
            ++index;
            bound = offset + span;
            __asm__("" : "=r"(bound) : "0"(bound));
        } while (index < bound);
    }
    {
        register int32_t *output __asm__("$8") = files;
        __asm__("" : "=r"(output) : "0"(output));
        if (output)
            *output = count;
    }
    return 0;
}
