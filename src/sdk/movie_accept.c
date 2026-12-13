#include "sf/recovered.h"

int32_t MemCardAcceptCallback(int32_t *sequence)
{
    typedef struct {
        int32_t command, result, step, channels, channel;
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
    extern int32_t mcAcceptRetry, mcAcceptUnknown, mcAcceptCount, mcNew, mcAcceptEvent;
    extern void UserFuncOpen(int32_t (*)(int32_t *));
    extern int32_t MemCardExistCallback(int32_t *);
    extern void _card_load(int32_t);

    /* Keep the SDK calling convention and temporaries with empty constraints. */
    register CardState *state __asm__("$4");
    register CardState *card __asm__("$2");
    register CardState *owner __asm__("$3");
    register int32_t result __asm__("$4");
    register int32_t event __asm__("$3");
    register int32_t done __asm__("$2");
    register int32_t mask __asm__("$3");
    register int32_t channel __asm__("$2");
    int32_t fresh;
    register int32_t *code __asm__("$17");
    register int32_t *step __asm__("$16") = sequence;
    __asm__("" : "=r"(step) : "0"(step));
    switch (*step) {
    case 0:
        mcAcceptRetry = 0;
        mcAcceptUnknown = 0;
        mcAcceptCount = 0;
        mcNew = 0;
        mcAcceptEvent = 0;
        ++*step;
        /* fall through */
    case 1:
        UserFuncOpen(MemCardExistCallback);
        *step = 10;
        break;
    case 10:
        /* The nested existence check has filled in the result. */
        code = &mcState.result;
        __asm__("" : "=r"(code) : "0"(code));
        switch (*code) {
        case 1:
            return 1;
        case 3:
            channel = ((CardState *)((char *)code - sizeof(int32_t)))->channel;
            mask = ((CardState *)((char *)code - sizeof(int32_t)))->channels;
            __asm__("" : : "r"(channel), "r"(mask));
            state = (CardState *)((char *)code - sizeof(int32_t));
            mcNew = 1;
            __asm__("" : "=r"(state) : "0"(state), "m"(mcNew) : "memory");
            state->channels = mask | (1 << channel);
            _clr_card_event();
            _card_clear(((CardState *)((char *)code - sizeof(int32_t)))->channel);
            *step = 21;
            break;
        case 0:
            *step = 30;
            break;
        default:
            return 1;
        }
        break;
    case 21:
        if (!_chk_card_event_x())
            break;
        _get_card_event_x();
        *step = 30;
        /* fall through */
    case 30:
        _clr_card_event();
        _card_load(mcState.channel);
        ++*step;
        break;
    case 31:
        if (!_chk_card_event())
            return 0;
        mcAcceptEvent = _get_card_event();
        switch (mcAcceptEvent) {
        case 0:
            fresh = mcNew ? 3 : 0;
            card = &mcState;
            __asm__("" : "=r"(card) : "0"(card));
            card->result = fresh;
            return 1;
        case 4:
            _clr_card_event();
            _card_info(mcState.channel);
            *step = 50;
            break;
        case 2:
            *step = 1;
            break;
        case 1:
            /* US retail allows 17 attempts, compared with 9 in PsyQ 4.4. */
            if (++mcAcceptRetry < 17) {
                *step = 30;
                break;
            }
            /* fall through */
        default:
            result = mcError(mcAcceptEvent);
            done = 1;
            owner = &mcState;
            __asm__("" : "=r"(owner) : "0"(owner), "r"(result), "r"(done));
            owner->result = result;
            return done;
        }
        break;
    case 50:
        if (!_chk_card_event())
            return 0;
        event = _get_card_event();
        mcAcceptEvent = event;
        __asm__("" : "=r"(event) : "0"(event));
        if (!event) {
            owner = &mcState;
            __asm__("" : "=r"(owner) : "0"(owner));
            owner->result = 4;
            __asm__("" : : "m"(owner->result));
            return 1;
        }
        *step = 1;
        break;
    }
    return 0;
}
