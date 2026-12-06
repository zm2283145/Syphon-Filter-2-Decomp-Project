#include "sf/recovered.h"

/* Claude MAIN matcher round 2: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* ssBlockExecute: level-script block interpreter: runs commands until the 0xFF terminator; 0xFD/0xFA skip, 0xFC posts an interface message, 0xF9 starts a subtitle (SF2 Subtitle takes text and 80 frames), 0xFE evaluates an if-block; other opcodes look up ssCmdArray, decode the immediate or inline target and argument (resolving script variables and 0x1FFF = ssThis), run ssDo through the script-event dispatcher (event 11), and expand multi-object targets (all type-2 objects, active NPCs of a generator, or a script-variable list). Ported from the SF3 decomp (script_block_execute.c) with SF2 symbols */
void ssBlockExecute(uint16_t *pc)
{
    typedef struct SfCmdEntry {
        void (*func_00)(uint32_t target, uint16_t arg);
        int16_t target_04;
        int16_t arg_06;
    } SfCmdEntry;
    extern SfCmdEntry ssCmdArray[] __asm__("D_8011527C");
    extern uint32_t ssExecuteTime;
    extern SfScriptVarView *iSsLevelScriptView __asm__("ssLevelScript");
    extern SfScriptVarView *iSsCurrentScriptView __asm__("ssCurrentScript");
    extern int32_t gLevelGameObjCount_far[] __asm__("gLevelGameObjCount");
    extern SfAddress *gGobjArray_far[] __asm__("gGobjArray");
    extern uint32_t InterfaceMessage(uint32_t a, SfAddress message, uint32_t c);
    extern void Subtitle(char *text, uint32_t frames);
    extern uint8_t ssEvaluateIf(uint16_t *pc);
    extern void ssDo(void);
    struct SfScriptRunView;
    extern void sf_func_800B36A0(struct SfScriptRunView *script, uint32_t event, int32_t arg);
    extern int32_t npcGetActive(int32_t start, int32_t kind);
    extern int32_t NPCGetGeneratorIndex(int32_t npc);
    #define SS_RESOLVE_VAR(v) \
        if ((v) & 0x2000) { \
            SfScriptVarView *script_; \
            if ((v) & 0x8000) { \
                script_ = iSsLevelScriptView; \
            } else { \
                script_ = iSsCurrentScriptView; \
            } \
            (v) = script_->vars_0c[(v) & 0xff]; \
        }
    for (;;) {
        uint16_t op = *pc;
        uint32_t kind;
        uint32_t cmd;

        kind = ((uint32_t)op << 16) & 0xFF000000;
        cmd = op >> 8;
        if (((uint32_t)op << 16) == 0xFF000000)
            return;
        if (kind == 0xFD000000) {
            pc += op & 0xff;
        } else if (kind == 0xFC000000) {
            InterfaceMessage(0, (SfAddress)(uintptr_t)(pc + 1), 0);
            pc += op & 0xff;
        } else if (kind == 0xF9000000) {
            Subtitle((char *)(pc + 1), 80);
            pc += op & 0xff;
        } else if (kind == 0xFA000000) {
            pc += op & 0xff;
        } else if (kind == 0xFE000000) {
            if (ssEvaluateIf(pc + 2))
                pc += pc[1];
            else
                pc += op & 0xff;
        } else {
            SfCmdEntry *entry = &ssCmdArray[cmd & 0x7f];
            uint8_t multi = entry->target_04 == 0;
            int32_t argType = entry->arg_06;
            uint8_t imm = 0;
            int32_t target;
            uint16_t arg;

            if (op & 0x80) {
                target = op & 0x7f;
                imm = 1;
            } else {
                target = pc[1];
                pc++;
            }
            if (argType == 255) {
                arg = 0;
            } else {
                if (imm || !(op & 0x40)) {
                    arg = pc[1];
                    pc++;
                } else {
                    arg = op & 0x3f;
                }
                if (argType == 254 || argType == 0) {
                    if (arg & 0x2000) {
                        SS_RESOLVE_VAR(arg);
                    } else if (arg == 0x1FFF) {
                        arg = ssThis;
                    }
                }
            }
            if (entry->target_04 == 254 || multi) {
                SS_RESOLVE_VAR(target);
            }
            if ((void (*)(void))entry->func_00 == ssDo) {
                sf_func_800B36A0((struct SfScriptRunView *)iSsCurrentScriptView, 11, target);
            } else if (multi) {
                if (target == 0x1FFF) {
                    entry->func_00((uint16_t)ssThis, arg);
                } else if (target == 0x1FFE) {
                    int32_t i;

                    for (i = 0; i < gLevelGameObjCount_far[0]; i++) {
                        if (*(uint8_t *)(uintptr_t)(gGobjArray_far[0][i] + 38) == 2)
                            entry->func_00((uint16_t)i, arg);
                    }
                } else if (target & 0x4000) {
                    int32_t npc;

                    target &= 0xff;
                    for (npc = npcGetActive(0, 5); npc >= 0; npc = npcGetActive(-1, 5)) {
                        if ((**(uint32_t **)(uintptr_t)(gGobjArray_far[0][npc] + 28) & 4)
                            && NPCGetGeneratorIndex(npc) == target)
                            entry->func_00((uint16_t)npc, arg);
                    }
                } else if (target & 0x8000) {
                    int32_t base = target & 0xff;
                    uint32_t count = (target >> 8) & 0x7f;
                    uint32_t i;

                    for (i = 0; i < count; i++)
                        entry->func_00(iSsCurrentScriptView->vars_0c[base++], arg);
                } else {
                    goto plain;
                }
            } else {
            plain:
                entry->func_00(target, arg);
            }
            pc++;
        }
        ssExecuteTime++;
    }
}
