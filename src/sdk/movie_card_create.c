#include "sf/recovered.h"

/* US MOVIE card file creation. The packed copies use three temporary words
 * for reads and four for writes. Empty constraints keep register lifetimes
 * across calls, including the stack slots used to retry the final reload. */
int32_t _card_create2(int32_t channel, const char *filename, int32_t blocks)
{
    typedef struct {
        int32_t type;
        int32_t size;
        uint16_t next;
        char name[22];
    } Directory;
    extern uint8_t cardFrame[];
    extern Directory cardDirectory[];
    extern int8_t cardSelection[];
    extern const char cardExists[];
    extern int32_t printf(const char *, ...);
    extern int32_t strcmp(const char *, const char *);
    extern char *strncpy(char *, const char *, uint32_t);
    extern void _card_read(int32_t, int32_t, uint8_t *);
    extern void bzero(void *, int32_t);
    extern void _clr_card_event(void);
    extern int32_t _get_card_event(void);
    extern int32_t _get_card_event_x(void);
    extern void _card_write(int32_t, int32_t, uint8_t *);
    extern void _card_clear(int32_t);
    extern void _card_load(int32_t);

#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#define KEEP2(x, y) __asm__("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))
#define REG(n) __asm__("$" #n)
    register int32_t port REG(22) = channel, count REG(21) = 0;
    register int32_t status REG(16), i REG(17), retry REG(18), sector REG(19);
    register Directory *entry REG(20);
    struct { const char *volatile name; volatile int32_t needed; int32_t attempts; } input;

#define IO_FRAME(call, clearEvent, number, r) do { \
        do { \
            _clr_card_event(); \
            call(port, number, cardFrame); \
            status = _get_card_event_x(); \
            if (!status) break; \
            if (status == clearEvent) { \
                _clr_card_event(); \
                _card_clear(port); \
                _get_card_event_x(); \
            } \
        } while (++r < 8); \
        KEEP(status); \
        if (status) goto done; \
    } while (0)
#define CHECKSUM(ptr, sum, count) do { \
        register int32_t result REG(2); \
        do { \
            result = *ptr++; \
            count--; \
            result = sum ^ result; \
            KEEP(result); \
            sum = result; \
        } while (count >= 0); \
        *ptr = result; \
    } while (0)
    typedef struct { uint32_t value; } __attribute__((packed)) Word;
#define COPY_GROUP(n) do { \
        register uint32_t a REG(2) = ((const Word *)entry)[n].value; \
        register uint32_t b REG(3) = ((const Word *)entry)[n + 1].value; \
        register uint32_t c REG(4) = ((const Word *)entry)[n + 2].value; \
        register uint32_t d REG(5) = ((const Word *)entry)[n + 3].value; \
        __asm__("" : "=r"(a), "=r"(b), "=r"(c), "=r"(d) : "0"(a), "1"(b), "2"(c), "3"(d)); \
        ((Word *)frame)[n].value = a; \
        ((Word *)frame)[n+1].value = b; \
        ((Word *)frame)[n+2].value = c; \
        ((Word *)frame)[n+3].value = d; \
    } while (0)

#define READ_GROUP(n) do { \
        register uint32_t a REG(2) = ((const Word *)source)[n].value; \
        register uint32_t b REG(3) = ((const Word *)source)[n + 1].value; \
        register uint32_t c REG(4) = ((const Word *)source)[n + 2].value; \
        __asm__("" : "=r"(a), "=r"(b), "=r"(c) : "0"(a), "1"(b), "2"(c)); \
        ((Word *)entry)[n].value = a; \
        ((Word *)entry)[n+1].value = b; \
        ((Word *)entry)[n+2].value = c; \
    } while (0)
    KEEP(port);
    KEEP(count);
    {
        register uint8_t *header REG(16) = cardFrame;
        register const char *name REG(5) = filename;
        register uint8_t *target REG(4) = header;
        KEEP2(target, name);
        input.name = name;
        {
            register int32_t length REG(5) = 128;
            KEEP(length);
            input.needed = blocks;
            input.attempts = 0;
            bzero(target, length);
            __asm__("" : "+m"(input));
        }
        i = 0;
        KEEP(i);
        bzero(header, 128);
        retry = 4;
        KEEP(retry);
        IO_FRAME(_card_read, retry, 0, i);
    }
    {
        register uint8_t *header REG(4) = cardFrame;
        register uint8_t *frame REG(23);
        register int32_t clear;
        KEEP(header);
        KEEP(status);
        if (header[0] != 'M' || header[1] != 'C') return -2;
        i = 0;
        KEEP(i);
        frame = header;
        KEEP(frame);
        clear = 4;
        KEEP(clear);
        entry = cardDirectory;
        KEEP(entry);
        sector = 1;
        KEEP(sector);
        do {
            register uint8_t *source REG(5);
            cardSelection[sector-1] = 0;
            bzero(frame, 128);
            retry = 0;
            KEEP(retry);
            bzero(frame, 128);
            IO_FRAME(_card_read, clear, sector, retry);
            i++;
            source = cardFrame;
            KEEP(source);
            READ_GROUP(0);
            READ_GROUP(3);
            {
                register uint32_t a REG(2) = ((const Word *)source)[6].value;
                register uint32_t b REG(3) = ((const Word *)source)[7].value;
                KEEP2(a, b);
                ((Word *)entry)[6].value = a;
                ((Word *)entry)[7].value = b;
            }
            entry++;
            sector++;
        } while (i < 15);
    }
    /* Mark every reachable block before reclaiming orphaned entries. */
    KEEP(status);
    for (i = 0; i < 15; i++) {
        if (cardDirectory[i].type == 0x51) {
            uint32_t cur = i;
            cardSelection[i] = 1;
            while (cardDirectory[cur].next != 0xffff) {
                cur = cardDirectory[cur].next;
                if (cur >= 15) break;
                cardSelection[cur] = 1;
            }
        }
    }
    for (i = 0; i < 15; i++) {
        if (!cardSelection[i]) cardDirectory[i].type = 0xa0;
    }
    {
        register char *name REG(16);
        i = 0;
        KEEP(i);
        retry = 0x51;
        KEEP(retry);
        name = (char *)cardDirectory + 10;
        KEEP(name);
        do {
            if (cardDirectory[i].type == retry && !strcmp(name, input.name)) {
                printf(cardExists, name, input.name);
                return -3;
            }
            name = (char *)((uint32_t)name + sizeof(Directory));
        } while (++i < 15);
    }
    for (i = 0; i < 15; i++) {
        cardSelection[i] = 0;
        if ((cardDirectory[i].type & 0xf0) == 0xa0) count++;
    }
    {
        register int32_t needed REG(8) = input.needed;
        register int32_t less REG(2);
        KEEP(needed);
        less = count < needed;
        KEEP(less);
        if (less) return -1;
        KEEP(less);
    }
    {
        /* Allocate the head, link subsequent blocks and terminate the chain. */
        register int32_t previous REG(3), needed REG(8);
        register Directory *cur REG(16);
        register uint32_t offset REG(19);
        register int8_t *selected REG(18);
        register char *name REG(20);
        register int32_t size, used REG(23);
        register char *initial REG(2);
        count = 0;
        KEEP(count);
        previous = 0;
        KEEP(previous);
        i = 0;
        KEEP(i);
        needed = input.needed;
        KEEP(needed);
        used = 1;
        KEEP(used);
        initial = (char *)cardDirectory + 10;
        KEEP(initial);
        cur = (Directory *)(initial - 10);
        KEEP(cur);
        offset = 0;
        KEEP(offset);
        selected = cardSelection;
        KEEP(selected);
        name = initial;
        KEEP(name);
        size = needed << 13;
        KEEP(size);
        do {
            register int32_t type REG(8);
            register int32_t current REG(2) = cur->type;
            type = 0xa0;
            KEEP2(current, type);
            if ((current & 0xf0) == type) {
                if (!count) {
                    register char *target REG(4) = name;
                    register const char *src REG(5) = input.name;
                    KEEP2(target, src);
                    type = 0x51;
                    KEEP(type);
                    cur->type = type;
                    ((Directory *)((char *)cardDirectory + offset))->size = size;
                    strncpy(target, src, 20);
                    previous = i;
                } else {
                    register int32_t prev REG(2) = previous << 5;
                    previous = i;
                    KEEP2(previous, prev);
                    ((Directory *)((char *)cardDirectory+prev))->next = i;
                    type = 0x52;
                    KEEP(type);
                    cur->type = type;
                }
                *selected = used;
                needed = input.needed;
                KEEP(needed);
                current = ++count < needed;
                KEEP(current);
                if (!current) {
                    register int32_t single REG(2);
                    type = 0xffff;
                    KEEP(type);
                    ((Directory *)((char *)cardDirectory + offset))->next = type;
                    single = count < 2;
                    KEEP(single);
                    if (!single) cur->type = 0x53;
                    break;
                }
            }
            cur++;
            offset += 32;
            selected++;
            name = (char *)((uint32_t)name + sizeof(Directory));
        } while (++i < 15);
    }
    {
        /* Write changed directory frames in descending sector order. */
        register uint8_t *frame REG(21);
        register int32_t clear REG(23);
        i = 14;
        KEEP(i);
        frame = cardFrame;
        KEEP(frame);
        clear = 4;
        KEEP(clear);
        entry = cardDirectory+14;
        KEEP(entry);
        do {
            if (cardSelection[i]) {
                register uint8_t *ptr REG(4);
                register int32_t sum REG(5);
                register int32_t n REG(3);
                bzero(frame, 128);
                COPY_GROUP(0);
                COPY_GROUP(4);
                sector = i+1;
                retry = 0;
                KEEP2(sector, retry);
                ptr = frame;
                sum = 0;
                KEEP2(ptr, sum);
                n = 126;
                CHECKSUM(ptr, sum, n);
                IO_FRAME(_card_write, clear, sector, retry);
            }
            entry = (Directory *)((uint32_t)entry - sizeof(Directory));
        } while (--i >= 0);
    }
    do {
        _clr_card_event();
        _card_load(port);
        status = _get_card_event();
        if (!status)
            return 0;
        _clr_card_event();
        _card_clear(port);
        _get_card_event_x();
        {
            register int32_t attempts REG(8) = input.attempts + 1;
            register int32_t again REG(2);
            KEEP(attempts);
            again = attempts < 8;
            KEEP(again);
            input.attempts = attempts;
            if (!again) break;
        }
    } while (1);
#undef READ_GROUP
#undef COPY_GROUP
#undef CHECKSUM
#undef IO_FRAME
#undef REG
#undef KEEP2
#undef KEEP
done:
    return status;
}
