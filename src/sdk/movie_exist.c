#include "sf/recovered.h"

int32_t MemCardExistCallback(int32_t *sequence)
{
    typedef struct {
        int32_t channel;
        int32_t reserved[13], flags[2];
        uint32_t status[2];
    } CardSlots;
    typedef struct {
        int32_t command, result, step, channels;
        CardSlots slots;
    } CardState;
    extern CardState mcState;
    extern void _clr_card_event(void);
    extern void _card_info(int32_t);
    extern void _card_clear(int32_t);
    extern int32_t _chk_card_event(void);
    extern int32_t _get_card_event(void);
    extern int32_t _chk_card_event_x(void);
    extern int32_t _get_card_event_x(void);
    extern int32_t mcError(int32_t);
    extern int32_t printf(const char *, ...);
    extern const char mcInvalid[];
    extern int32_t mcLastResult, mcRetries, mcStatus;
    extern uint32_t mcPrevStatus;

    /* Empty constraints preserve SDK temporaries across the event dispatch. */
    register int32_t raw __asm__("$2");
    register uint32_t bit __asm__("$3");
    register int32_t index __asm__("$3");
    int32_t event;
    register int32_t channel __asm__("$7");
    int32_t *active;
    int32_t flag;
    register int32_t done __asm__("$2");
    int32_t argument;
    register CardState *state __asm__("$3");
    CardSlots *slots;
    int32_t *flags;
    int32_t *step = sequence;

    __asm__("" : "=r"(step) : "0"(step));
    switch (*step) {
    case 0:
        mcLastResult = 0;
        mcRetries = 0;
        *step = 10;
        {
            CardSlots *initial = &mcState.slots;
            uint32_t *all;
            uint32_t *status;
            all = initial->status;
            index = initial->channel >> 4;
            status = (uint32_t *)(((uint32_t)index << 2) + (uint32_t)all);
            {
                uint32_t last = *status;
                *status = 0;
                mcPrevStatus = last;
            }
        }
        /* fall through */
    case 10:
        _clr_card_event();
        _card_info(mcState.slots.channel);
        ++*step;
        break;
    case 11:
        if (!_chk_card_event())
            return 0;
        raw = _get_card_event();
        slots = &mcState.slots;
        flags = slots->flags;
        channel = slots->channel;
        __asm__("" : : "r"(channel));
        event = raw;
        __asm__("" : "=r"(event) : "0"(event));
        mcLastResult = raw;
        __asm__("" : : "r"(event), "r"(channel), "m"(mcLastResult), "r"(raw));
        index = channel >> 4;
        active = (int32_t *)(((uint32_t)index << 2) + (uint32_t)flags);
        flag = *active;
        mcStatus = flag;

        switch (event) {
        case 4:
            if (!flag && mcPrevStatus < 128) {
                _clr_card_event();
                _card_clear(slots->channel);
                *step = 21;
                break;
            }
            {
                register CardSlots *current __asm__("$16") = &mcState.slots;
                CardState *owner;
                int32_t error;
                __asm__("" : "=r"(current) : "0"(current));
                error = 1;
                current->flags[current->channel >> 4] = error;
                error = mcError(mcLastResult);
                done = 1;
                owner = (CardState *)((char *)current - 16);
                __asm__("" : : "r"(error), "r"(done), "r"(owner));
                owner->result = error;
                return done;
            }
        case 0:
            __asm__("" : : : "memory");
            raw = ((CardState *)((char *)slots - 16))->channels;
            bit = 1u << channel;
            if (!(raw & bit))
                mcLastResult = 4;
            argument = mcLastResult;
            *active = 0;
            goto finish;
        case 2:
            if (++mcRetries < 3) {
                *step = 10;
                break;
            }
            argument = 2;
            *active = 1;
finish:
            argument = mcError(argument);
            done = 1;
            state = (CardState *)((char *)slots - 16);
            __asm__("" : : "r"(argument), "r"(done), "r"(state));
            state->result = argument;
            return done;
        case 1:
            /* Retail retries the card-info request up to 17 times. */
            if (++mcRetries < 17) {
                *step = 10;
                break;
            }
            {
                int32_t error = mcError(1);
                register CardState *owner __asm__("$5");
                register int32_t selected __asm__("$4");
                done = 1;
                selected = slots->channel;
                __asm__("" : : "r"(selected));
                owner = (CardState *)((char *)slots - 16);
                owner->result = error;
                __asm__("" : : "m"(owner->result) : "memory");
                flags[selected >> 4] = 0;
                return done;
            }
        default:
            {
                register int32_t error __asm__("$5") = mcError(mcLastResult);
                CardState *owner = &mcState;
                __asm__("" : : "r"(owner), "r"(error));
                owner->result = error;
                index = (owner->slots.channel >> 4) << 2;
                /* Subtracting the negated byte offset preserves the original
                 * base-first operand order when GCC folds this addition. */
                owner = (CardState *)((uint32_t)owner - -index);
                owner->slots.flags[0] = 0;
                return 1;
            }
        }
        break;
    case 21:
        if (_chk_card_event_x()) {
            _get_card_event_x();
            *step = 0;
        }
        break;
    default:
        printf(mcInvalid);
    }
    return 0;
}
