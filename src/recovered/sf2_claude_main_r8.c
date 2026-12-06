#include "sf/recovered.h"

/* Claude MAIN matcher round 8: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* ssVarSetInfo: script command: stores an information value into a script variable (bit 15 selects the level script, low byte the slot): kind 0 copies the word at 0x8012A640, kind 1 / other take the magnitude of the current object's field +0x1C / +0x14 scaled down by 32 */
void ssVarSetInfo(uint16_t var, int32_t what)
{
    extern uint8_t *sf_level_serial_8012099c[];
    extern int32_t D_8012A640[];
    extern SfScriptVarView *info_level_script __asm__("ssLevelScript");
    extern SfScriptVarView *info_current_script __asm__("ssCurrentScript");
    uint8_t *gobj = *(uint8_t **)(sf_level_serial_8012099c[0] + 12);
    SfScriptVarView *script;
    uint16_t *slot;
    int32_t v;

    if (var & 0x8000) {
        script = info_level_script;
    } else {
        script = info_current_script;
    }
    slot = (uint16_t *)((uint8_t)var * 2 + (uintptr_t)script->vars_0c);
    if (what == 0) {
        *slot = D_8012A640[0];
    } else {
        if (what == 1) {
            v = *(int32_t *)(gobj + 0x1C);
        } else {
            v = *(int32_t *)(gobj + 0x14);
        }
        if (v < 0) {
            v = -v;
        }
        *slot = v >> 5;
    }
}
