#include "sf/recovered.h"

/* iScriptEvent (SYPHON.MAP; prototype 0x800B1A80, 588 bytes: PushScriptState, evgobjCheck, evgenCheck, ssBlockExecute,
 * PopScriptState, recursive call). Retail split the subtitle-stop code into the 92-byte helper at 0x800B3644
 * (iScriptEventSubtitle, authored name). SF2 port of the SF3 main-b source; SF2 packs event 6 as data >> 6 / data & 0x3F
 * and has no script-variable condition lookup.
 * Runs a script's event handlers: sets ssData/ssThis from the event argument, ticks the script timers for event 0
 * (firing event 8 for each timer reaching zero), then walks the handler list (type byte, length byte, condition word,
 * block) and executes the first block whose type matches and whose condition equals the argument or passes
 * evgobjCheck/evgenCheck.
 * Matching notes: the handler walk is a goto loop with the type test inside a do { } while (0) block; that block's loop
 * notes give 'event' exactly the register-allocation weight that puts it in s3 (above the timer count, below script). */

void iScriptEvent(uint8_t *script, uint32_t event_arg, int32_t data)
{
    extern void *ssLevelScript;
    extern void PushScriptState(void);
    extern void PopScriptState(void);
    extern void iScriptEventSubtitle(int32_t id);
    extern uint8_t evgobjCheck(int32_t data, int32_t cond);
    extern uint8_t evgenCheck(int32_t data, int32_t cond);
    extern void ssBlockExecute(uint16_t *block);
    uint16_t *pc = *(uint16_t **)(script + 8);
    int32_t event = event_arg & 0xFFFF;
    uint32_t head;
    uint32_t cond;
    int32_t count;
    int32_t i;
    int32_t type;

    PushScriptState();
    if (event == 5 && script == ssLevelScript) {
        iScriptEventSubtitle(data);
    } else if (event == 36) {
        ssData = data;
    } else if (event == 6) {
        ssThis = (uint32_t)data >> 6;
        data &= 0x3F;
        ssData = data;
    } else if (event == 9 || event == 25 || event == 29) {
        ssData = (uint32_t)data >> 9;
        data &= 0x1FF;
        ssThis = data;
    } else {
        ssThis = data;
        ssData = 0;
    }
    if (event == 0) {
        count = script[3];
        for (i = 0; i < count; i++) {
            int16_t *timer = (int16_t *)(i * 2 + *(uint32_t *)(script + 16));
            int32_t t = *timer - 1;
            if (t >= -1) {
                *timer = t;
            }
            if (t == 0) {
                iScriptEvent(script, 8, i);
            }
        }
    }
next:
    head = pc[0];
    cond = pc[1];
    type = head >> 8;
    if (cond == 0x3FFF) {
        cond = data;
    } else if (event == 5) {
        cond &= 0xFFF;
        data &= 0xFFF;
    }
    if (type == 255) {
        goto done;
    }
    do {
        if ((type & 0x3F) == event) {
            if (cond == data || ((cond & 0x8000) && evgobjCheck(data, cond))
                || ((cond & 0x4000) && evgenCheck(data, cond))) {
                ssBlockExecute(pc + 2);
                goto done;
            }
        }
    } while (0);
    pc += head & 0xFF;
    goto next;
done:
    PopScriptState();
}