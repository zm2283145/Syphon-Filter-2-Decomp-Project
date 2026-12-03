#include "sf/recovered.h"

/* ScriptRestore: SYPHON.MAP name; rebuilds the active script list and script variables from a saved -1 terminated record stream, then sends event 16 to every active script. Ported from SF3 main-b. gcc-2.7.2-psx. */

void ScriptRestore(int32_t *data)
{
    typedef struct SfScriptNode {
        uint8_t *data_00;
        uint32_t opaque_04;
        struct SfScriptNode *next_08;
    } SfScriptNode;
    extern uint8_t *ssScriptArray[];
    extern SfAddress ssScriptList;
    extern void ScriptFlush(void);
    extern void iScriptEvent(uint8_t *script, int32_t event, int32_t arg);
    uint8_t *script = 0;
    uint32_t w;
    SfScriptNode *node;

    ScriptFlush();
    while ((w = *data) != -1) {
        data++;
        if (w & 0x8000) {
            script = ssScriptArray[(w >> 8) & 0x7F];
            if (w & 1)
                EGSListAdd(&ssScriptList, (uint32_t)script);
        } else if (w & 0x4000) {
            (*(int16_t **)(script + 0x0c))[w & 0xFF] = *data++;
        } else if (w & 0x2000) {
            (*(int16_t **)(script + 0x10))[w & 0xFF] = *data++;
        }
    }
    for (node = (SfScriptNode *)ssScriptList; node; node = node->next_08)
        iScriptEvent(node->data_00, 16, 0);
}

/* ScriptReset: SYPHON.MAP name; clears every script variable and local and re-enables the LEVEL script. ssLevelScriptName (gp 0x8011F34C, the string LEVEL) is an authored name. gcc-2.7.2-psx. */
void ScriptReset(void)
{
    extern int16_t ssScriptCount;
    extern uint8_t *ssScriptArray[];
    extern uint8_t *ssLevelScript;
    extern char ssLevelScriptName[8];
    extern void ScriptFlush(void);
    extern uint8_t *FindScriptByName(char *name);
    extern void ScriptEnable(uint8_t *script);

    uint8_t *script;
    int32_t i, j;

    ScriptFlush();
    for (i = 0; i < ssScriptCount; i++) {
        script = ssScriptArray[i];
        for (j = script[2]; j < script[1]; j++)
            (*(int16_t **)(script + 0x0c))[j] = 0;
        for (j = 0; j < script[3]; j++)
            (*(int16_t **)(script + 0x10))[j] = 0;
    }
    script = FindScriptByName(ssLevelScriptName);
    ssLevelScript = script;
    if (script)
        ScriptEnable(script);
}
