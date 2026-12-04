#include "sf/recovered.h"

/* ScriptSave: SYPHON.MAP name by position (between ScriptFlush and ScriptRestore) with the same SF2 references; SF3 drops SF2's EGSDebugAssert. */

/* ScriptSave: SYPHON.MAP name by position (between ScriptFlush and ScriptRestore) with the same SF2 references
 * (ssScriptCount, ssScriptArray, FindScriptEntry); SF3 drops SF2's EGSDebugAssert. Writes, per script, a header word
 * (0x8000 | index << 8, +1 when the script is active) followed by (0x4000 + n, variable) pairs for the variables
 * and (0x2000 + n, local) pairs for the locals, then a -1 terminator; returns the byte size written. */
int16_t ScriptSave(int32_t *buffer)
{
    extern int16_t ssScriptCount;
    extern uint8_t *ssScriptArray[];
    extern int32_t FindScriptEntry(uint8_t *script);

    int32_t *out = buffer;
    uint8_t *script;
    int32_t *head;
    int32_t header;
    int32_t i, j;

    for (i = 0; i < ssScriptCount; i++) {
        head = out++;
        script = ssScriptArray[i];
        header = (i << 8) + 0x8000;
        *head = FindScriptEntry(script) ? header + 1 : header;
        for (j = script[2]; j < script[1]; j++) {
            *out++ = j + 0x4000;
            *out++ = (*(uint16_t **)(script + 0x0c))[j];
        }
        for (j = 0; j < script[3]; j++) {
            *out++ = j + 0x2000;
            *out++ = (*(int16_t **)(script + 0x10))[j];
        }
    }
    *out++ = -1;
    return (uint8_t *)out - (uint8_t *)buffer;
}