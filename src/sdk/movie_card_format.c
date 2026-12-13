#include "sf/recovered.h"

/* US MOVIE PsyQ variant. The packed frame copies require unaligned word
 * loads and stores. Register hints and empty constraints preserve temporary
 * lifetimes across the inlined frame checksum and retry loops. */
int32_t _card_format2(int32_t channel)
{
    typedef struct {
        int32_t type;
        int32_t size;
        uint16_t next;
        uint8_t name[22];
    } Directory;
    extern uint8_t cardFrame[];
    extern Directory cardDirectory[];
    extern int32_t cardBadSectors[];
    extern void bzero(void *, int32_t);
    extern void _clr_card_event(void);
    extern int32_t _get_card_event(void);
    extern int32_t _get_card_event_x(void);
    extern void _card_write(int32_t, int32_t, uint8_t *);
    extern void _card_clear(int32_t);
    extern void _card_load(int32_t);

#define KEEP(x) __asm__("" : "=r"(x) : "0"(x))
#define KEEP2(x,y) __asm__("" : "=r"(x), "=r"(y) : "0"(x), "1"(y))
#define REG(n) __asm__("$" #n)
    register int32_t port REG(20) = channel;
    int32_t attempts;
    register int32_t status REG(16), retry REG(17), i REG(18), sector REG(21);
    register int32_t clear REG(23);
    register uint8_t *frame REG(22);
    register Directory *entry REG(19);
    register int32_t *bad REG(19);

#define WRITE_FRAME(clearEvent,number) do { \
        do { \
            _clr_card_event(); \
            _card_write(port, number, cardFrame); \
            status = _get_card_event_x(); \
            if (!status) break; \
            if (status == clearEvent) { \
                _clr_card_event(); \
                _card_clear(port); \
                _get_card_event_x(); \
            } \
        } while (++retry < 8); \
        KEEP(status); \
        if (status) goto done; \
    } while (0)
#define CHECKSUM(ptr,sum,count) do { \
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
#define FINISH_FRAME(number) do { \
        register uint8_t *ptr REG(4); \
        register int32_t sum REG(5); \
        register int32_t count REG(3); \
        sector = (number); \
        retry = 0; \
        KEEP2(sector,retry); \
        ptr = frame; \
        sum = 0; \
        KEEP2(ptr,sum); \
        count = 126; \
        CHECKSUM(ptr,sum,count); \
        WRITE_FRAME(clear,sector); \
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
    KEEP(port);
    attempts = 0;
    KEEP(attempts);
    i = 0;
    KEEP(i);
    frame = cardFrame;
    KEEP(frame);
    clear = 4;
    KEEP(clear);
    entry = cardDirectory;
    KEEP(entry);
    /* Initialize the fifteen directory frames. */
    do {
        bzero(frame, 128);
        bzero(entry, 32);
        {
            register uint32_t delta REG(3) = i << 5;
            register uint32_t freeSlot REG(7) = 0xa0;
            register uint32_t end REG(2) = 0xffff;
            KEEP(delta);
            KEEP(freeSlot);
            KEEP(end);
            ((Directory *)((uint8_t *)cardDirectory + delta))->type = freeSlot;
            ((Directory *)((uint8_t *)cardDirectory + delta))->size = 0;
            ((Directory *)((uint8_t *)cardDirectory + delta))->next = end;
        }
        COPY_GROUP(0);
        COPY_GROUP(4);
        FINISH_FRAME(i + 1);
        entry++;
    } while (++i < 15);
    KEEP(status);
    i = 0;
    KEEP(i);
    frame = cardFrame;
    KEEP(frame);
    clear = 4;
    KEEP(clear);
    /* Clear each broken-sector entry before publishing the header. */
    bad = cardBadSectors;
    KEEP(bad);
    do {
        register int32_t unused REG(7) = -1;
        KEEP(unused);
        *bad = unused;
        __asm__("" : : "r"(bad) : "memory");
        bzero(frame, 128);
        {
            register uint32_t data REG(2) = ((Word *)bad)->value;
            ((Word *)frame)->value = data;
        }
        FINISH_FRAME(i + 16);
        bad++;
    } while (++i < 20);
    {
        register uint8_t *ptr REG(16) = cardFrame;
        register int32_t sum REG(4), count REG(3);
        KEEP(ptr);
        bzero(ptr, 128);
        retry = 0;
        KEEP(retry);
        sum = 0;
        KEEP(sum);
        count = 126;
        KEEP(count);
        ptr[0] = 'M';
        ptr[1] = 'C';
        CHECKSUM(ptr,sum,count);
    }
    i = 4;
    KEEP(i);
    WRITE_FRAME(i, 0);
    do {
        _clr_card_event();
        _card_load(port);
        status = _get_card_event();
        if (!status)
            return 0;
        _clr_card_event();
        _card_clear(port);
        _get_card_event_x();
    } while (++attempts < 8);
#undef COPY_GROUP
#undef FINISH_FRAME
#undef CHECKSUM
#undef WRITE_FRAME
#undef REG
#undef KEEP2
#undef KEEP
done:
    return status;
}
