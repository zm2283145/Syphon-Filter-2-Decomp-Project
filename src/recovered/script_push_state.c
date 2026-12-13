#include "sf/recovered.h"

void PushScriptState(uint8_t *script, int32_t event)
{
    extern int32_t ssScriptStackDepth;
    extern uint8_t *ssCurrentScript;
    extern uint16_t ssCurrentEvent;
    extern uint16_t ssEventStack[];
    extern uint8_t *ssScriptStack[];
    int32_t depth = ssScriptStackDepth;
    uint8_t *previous = ssCurrentScript;
    uint16_t previousEvent = ssCurrentEvent;
    register uint32_t scriptOffset __asm__("$4");
    register uint32_t eventOffset __asm__("$5");

    ssCurrentScript = script;
    scriptOffset = depth * sizeof(*ssScriptStack);
    eventOffset = depth * sizeof(*ssEventStack);
    __asm__("" : : "r"(scriptOffset), "r"(eventOffset));
    *(uint16_t *)((uint8_t *)ssEventStack + eventOffset) = previousEvent;
    ssScriptStackDepth = depth + 1;
    *(uint8_t **)((uint8_t *)ssScriptStack + scriptOffset) = previous;
    if ((uint16_t)event != 11)
        ssCurrentEvent = event;
}
