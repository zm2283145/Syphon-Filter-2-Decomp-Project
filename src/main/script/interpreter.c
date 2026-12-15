#include "sf/recovered.h"

void BuildOpcodeDictionaries(void)
{
}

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

void PopScriptState(void)
{
    typedef struct SfScriptView SfScriptView;
    extern int32_t ssScriptStackDepth;
    extern uint16_t ssCurrentEvent;
    extern uint16_t ssEventStack[];
    extern SfScriptView *ssScriptStack[];
    extern SfScriptView *pop_current_script __asm__("ssCurrentScript");
    int32_t d = ssScriptStackDepth - 1;
    *(volatile int32_t *)&ssScriptStackDepth = d;
    *(volatile int32_t *)&ssScriptStackDepth = d;
    pop_current_script = ssScriptStack[d];
    ssCurrentEvent = ssEventStack[d];
}

/* ssEvaluateIf: Evaluates a level script IF condition against the script condition table. */
uint8_t ssEvaluateIf(uint16_t *pc)
{
    typedef struct SfScriptView {
        uint8_t pad_00[12];
        uint16_t *vars_0c;
        int16_t *timers_10;
    } SfScriptView;
    typedef struct SfCondEntry {
        uint8_t (*func_00)(uint32_t arg, uint32_t param);
        int16_t pad_04;
        int16_t param_06;
    } SfCondEntry;
    extern SfScriptView *ssLevelScript;
    extern SfScriptView *ssCurrentScript;
    extern SfCondEntry ssCondArray[];
#define SS_RESOLVE_VAR(v) \
    if ((v) & 0x2000) { \
        SfScriptView *script_; \
        if ((v) & 0x8000) { \
            script_ = ssLevelScript; \
        } else { \
            script_ = ssCurrentScript; \
        } \
        (v) = script_->vars_0c[(v) & 0xff]; \
    }
#define SS_EVAL_ARG(value) do { result = cond->func_00((value), param); } while (0)
    uint8_t result = 0;
    uint32_t param;

    for (;;) {
        uint32_t arg;
        uint32_t op;
        uint32_t flags;
        uint8_t isAnd;
        uint8_t isOr;
        uint32_t cmd;
        SfCondEntry *cond;

        param = 0;
        arg = pc[1];
        op = pc[0];
        pc += 2;
        flags = op << 16;
        isAnd = (flags >> 22) & 1;
        isOr = (flags >> 21) & 1;
        cmd = op >> 8;
        if (isOr && result)
            return 1;
        if (isAnd && !result)
            return 0;
        if (!(cmd & 0x80) || cmd >= 249)
            break;
        cond = &ssCondArray[cmd & 0x3f];
        if (cond->param_06 != 255)
            param = *pc++;
        SS_RESOLVE_VAR(param);
        if (flags & 0xC0000) {
            uint32_t any = flags & 0x40000;
            uint32_t base;
            uint32_t count;
            uint32_t i;

            SS_RESOLVE_VAR(arg);
            base = arg & 0xff;
            result = 0;
            count = (arg >> 8) & 0x7f;
            for (i = 0; i < count; i++) {
                SS_EVAL_ARG(ssCurrentScript->vars_0c[base++]);
                if (result) {
                    if (any)
                        break;
                } else if (!any) {
                    break;
                }
            }
        } else {
            SS_RESOLVE_VAR(arg);
            SS_EVAL_ARG(arg);
        }
        if (flags & 0x800000)
            result = !result;
    }
    return result;
}

void SubtitleStart(int32_t subtitle)
{
    extern int32_t ssSubtitleXAPlaying;
    extern void iSubtitle(int32_t subtitle, int32_t duration);
    if (ssSubtitleXAPlaying != -1 && subtitle != 0) {
        iSubtitle(subtitle + 1, 0x50);
    }
}

void SubtitleContinue(uint8_t *subtitle)
{
    extern int32_t ssSubtitleXAPlaying;
    extern void sf_iSubtitle_alias(uint8_t *subtitle, int32_t duration) __asm__("iSubtitle");
    if (ssSubtitleXAPlaying != -1 && subtitle && subtitle[1]) {
        sf_iSubtitle_alias(subtitle + 1, 0);
    }
}

void Subtitle(char *text, int32_t frames)
{
    extern int32_t ssExecuteTime, ssThisXATime, ssSubtitleXAPlaying, ssSubtitleFrames;
    extern int16_t ssThisXA;
    extern char ssSubtitleText[];
    extern char *ssQueuedSubtitleText;
    extern void iSubtitle(char *, int32_t);
    if (ssThisXATime == ssExecuteTime - 1) {
        if (ssThisXA >= 0 && ssSubtitleXAPlaying == ssThisXA) {
            strcpy(ssSubtitleText, text);
            iSubtitle(ssSubtitleText, frames);
        } else {
            ssQueuedSubtitleText = text;
            ssSubtitleFrames = frames;
        }
    }
}

/* iSubtitle (SYPHON.MAP): parses a subtitle line - '/NNN/' sets the delay of the queued SubtitleStart/SubtitleContinue
 * interrupt - and shows it: SF2 replaces the text of a still-showing subtitle (TextReplaceString, then
 * TextChangeStringDuration or TextRemoveString) before falling back to a new 200x32 window string. Adapted from the
 * SF3 main-b source (SF3 lacks the replace path). ssSubtitlePacket is an authored name. */

/* ssSubtitleString is the SF2 prototype SYPHON.MAP name; ssSubtitlePacket is a guess. */
void iSubtitle(uint8_t *text, uint32_t frames)
{
    extern int32_t ssSubtitleString;
    extern uint8_t ssSubtitlePacket[];
    void SubtitleStart(void);
    void SubtitleContinue(void);
    int32_t TextAddString(int32_t window, char *text, uint32_t frames, uint32_t flags);
    uint32_t TextIsStringShowing(uint32_t id);
    int32_t TextReplaceString(int32_t id, char *text);
    void TextChangeStringDuration(int32_t id, uint32_t frames);
    void TextRemoveString(int32_t id);
    void TextShowStringNow(uint32_t id);
    void TextSetStringIntensity(uint32_t id, uint8_t red, uint8_t green, uint8_t blue);
    char line[100];
    char *out;
    int32_t delay;
    int32_t i;
    uint8_t c;
    uint8_t end;
    int32_t window;

    out = line;
    delay = 0;
    if (frames) {
        EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0);
        EGSDisplayQueueInterrupt((SfAddress)SubtitleStart, 0, 0);
    }
    for (i = 0; i < 100; i++, text++, out++) {
        c = *text;
        if (c == 0) {
            goto terminate;
        }
        if (c == '/') {
            for (;;) {
                text++;
                c = *text;
                if (c >= '0' && c <= '9') {
                    delay = (c - '0') + delay * 10;
                    continue;
                }
                end = c;
                if (end == 0) {
                    break;
                }
                if (end == '/') {
                    break;
                }
            }
            EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0x7fffffff);
            if (delay != 0 && delay < 666) {
                EGSDisplayQueueInterrupt(line[0] ? (SfAddress)SubtitleContinue : (SfAddress)SubtitleStart,
                                         delay, end ? (uint32_t)text : 0);
            }
terminate:
            *out = 0;
            break;
        }
        *out = c;
    }
    if (TextIsStringShowing(ssSubtitleString)) {
        ssSubtitleString = TextReplaceString(ssSubtitleString, line);
        if (line[0]) {
            uint32_t d = 80;
            if (frames)
                d = frames;
            TextChangeStringDuration(ssSubtitleString, d);
        } else {
            TextRemoveString(ssSubtitleString);
            ssSubtitleString = -1;
        }
    } else if (line[0]) {
        window = TextAddWindow(-100, 42, 200, 32);
        TextSetWindowJustification(window, 0);
        TextSetWindowBackground(window, ssSubtitlePacket);
        EGSDisplayBuildPoly4FTrans(ssSubtitlePacket, 0x281814, 0, 0, 0, 0, 2);
        ssSubtitleString = TextAddString(window, line, frames ? frames : 120, 0);
        TextSetStringIntensity(ssSubtitleString, 255, 255, 0);
        TextShowStringNow(ssSubtitleString);
    } else {
        ssSubtitleString = -1;
    }
}

void SubtitleXAStart(int16_t xa)
{
    extern char *ssQueuedSubtitleText;
    extern int32_t ssSubtitleXAPlaying;
    extern int16_t ssThisXA;
    extern char ssSubtitleText[];
    extern int32_t ssSubtitleFrames;
    extern char *strcpy(char *dest, const char *source);
    extern void sf_iSubtitle_alias_252(char *text, int32_t frames) __asm__("iSubtitle");
    ssSubtitleXAPlaying = xa;
    if (ssQueuedSubtitleText && xa == ssThisXA) {
        strcpy(ssSubtitleText, ssQueuedSubtitleText);
        ssQueuedSubtitleText = 0;
        sf_iSubtitle_alias_252(ssSubtitleText, ssSubtitleFrames);
    }
}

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

/* Script event checks (SYPHON.MAP names evgobjCheck, evgenCheck); ported from SF3 main-b. */
uint32_t evgobjCheck(uint32_t gobj, int32_t data)
{
    extern uint8_t *ssCurrentScript;
    int32_t unused[2];
    uint32_t first = data & 0xff;
    int32_t count = (data >> 8) & 0x7f;
    uint32_t i = 0;
    uint16_t *list;

    if (count != 0) {
        list = (uint16_t *)(first * 2 + *(uint32_t *)(ssCurrentScript + 12));
        do {
            if (gobj == *list++)
                return 1;
            i++;
        } while (i < count);
    }
    return 0;
}

int32_t evgenCheck(int32_t index, uint32_t generator)
{
    extern int32_t NPCGetGeneratorIndex(int32_t index);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    generator &= 0xFF;
    if (object[0x26] == 2) {
        if ((**(uint32_t **)(object + 0x1C) & 4) && NPCGetGeneratorIndex(index) == generator)
            return 1;
        return 0;
    }
    return 0;
}

void iScriptEvent(int32_t id)
{
    extern int32_t ssSubtitleXAPlaying;
    extern void SubtitleContinue();
    if (id == ssSubtitleXAPlaying) {
        ssSubtitleXAPlaying = -1;
        EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0x7FFFFFFF);
        TextRemoveWindowNow(TextAddWindow(-100, 42, 200, 32));
    }
}

/* sf_func_800B36A0: script event dispatcher (other rows link it as iScriptEvent; that name is
 * already taken by the published 0x800B3644 row). Sets ssThis/ssData from the event payload,
 * ticks script timers on event 0 (re-dispatching event 8 on expiry), then scans the script's
 * trigger list and runs the first matching handler. gcc-2.7.2-psx, --dont-force-G0. */
void sf_func_800B36A0(uint8_t *script, int32_t event, uint32_t data) {
    extern uint8_t *ssLevelScript;
    extern void PushScriptState(uint8_t *, int32_t);
    extern void iScriptEvent(uint32_t);
    extern uint8_t evgobjCheck(uint32_t, uint32_t);
    extern uint8_t evgenCheck(uint32_t, uint32_t);
    extern void func_800B3158(uint16_t *);
    extern void PopScriptState(void);
    uint16_t *p;
    int32_t kind;
    uint32_t hdr;
    uint32_t key;
    uint32_t type;
    int32_t i;
    int32_t n;
    int16_t *t;
    int32_t v;

    p = *(uint16_t **)(script + 8);
    kind = event & 0xFFFF;
    PushScriptState(script, event);

    if (kind == 5 && script == ssLevelScript) {
        iScriptEvent(data);
    } else if (kind == 0x24) {
        ssData = data;
    } else if (kind == 6) {
        ssThis = data >> 6;
        data &= 0x3F;
        ssData = data;
    } else if (kind == 9 || kind == 0x19 || kind == 0x1D) {
        ssData = data >> 9;
        data &= 0x1FF;
        ssThis = data;
    } else {
        ssThis = data;
        ssData = 0;
    }
    if (kind == 0) {
        n = script[3];
        for (i = 0; i < n; i++) {
            t = (int16_t *)(i * 2 + *(int32_t *)(script + 0x10));
            v = *t - 1;
            if (v >= -1) {
                *t = v;
            }
            if (v == 0) {
                sf_func_800B36A0(script, 8, i);
            }
        }
    }
    for (;; p += hdr & 0xFF) {
        hdr = p[0];
        key = p[1];
        type = hdr >> 8;
        if (key == 0x3FFF) {
            key = data;
        } else if (kind == 5) {
            key &= 0xFFF;
            data &= 0xFFF;
        }
        if (type == 0xFF) {
            break;
        }
        if ((type & 0x3F) != kind) {
            continue;
        }
        if (key == data || ((key & 0x8000) && evgobjCheck(data, key)) || ((key & 0x4000) && evgenCheck(data, key))) {
            func_800B3158(p + 2);
            break;
        }
    }
    PopScriptState();
}

void ScriptEvent(uint32_t event, uint32_t argument)
{
    extern uint8_t *ssScriptList;
    extern uint8_t ssScriptListChanged;
    extern void iScriptEvent(SfAddress script, uint32_t event, uint32_t argument);
    uint8_t *entry = ssScriptList;
    uint8_t *next;
    ssScriptListChanged = 0;
    while (entry) {
        next = *(uint8_t **)(entry + 8);
        iScriptEvent(*(SfAddress *)entry, event, argument);
        if (ssScriptListChanged) {
            break;
        }
        entry = next;
    }
}

uint8_t *FindScriptByName(const char *name)
{
    extern int16_t ssScriptCount;
    extern uint8_t *sf_ssScriptArray_alias[] __asm__("ssScriptArray");
    extern int strcmp(const char *a, const char *b);
    int32_t i;
    uint8_t *script;
    for (i = 0; i < ssScriptCount; i++) {
        script = sf_ssScriptArray_alias[i];
        if (strcmp(*(const char **)(script + 0x14), name) == 0) {
            return script;
        }
    }
    return 0;
}

uint8_t *FindScriptEntry(int32_t id)
{
    extern uint8_t *ssScriptList;
    uint8_t *entry = ssScriptList;
    while (entry) {
        if (*(int32_t *)entry == id) {
            return entry;
        }
        entry = *(uint8_t **)(entry + 8);
    }
    return 0;
}

void ScriptEnable(SfAddress script)
{
    extern SfAddress sf_ssScriptList_alias __asm__("ssScriptList");
    extern uint8_t *sf_findScriptEntry_alias(SfAddress script) __asm__("FindScriptEntry");
    extern void iScriptEvent(SfAddress script, uint32_t event, uint32_t argument);
    if (!sf_findScriptEntry_alias(script)) {
        EGSListAdd(&sf_ssScriptList_alias, script);
        iScriptEvent(script, 1, 0);
    }
}

void ScriptDisable(SfAddress script)
{
    extern SfAddress sf_ssScriptList_232 __asm__("ssScriptList");
    extern uint8_t ssScriptListChanged;
    extern uint8_t *sf_FindScriptEntry_234(SfAddress script) __asm__("FindScriptEntry");
    extern void iScriptEvent(SfAddress script, uint32_t event, uint32_t argument);
    uint8_t *entry = sf_FindScriptEntry_234(script);
    if (entry) {
        EGSListRemove(&sf_ssScriptList_232, (SfListNode *)entry);
        ssScriptListChanged = 1;
        iScriptEvent(script, 2, 0);
    }
}

void ScriptFlush(void)
{
    extern SfAddress ssScriptList;
    extern int32_t ssCurrentScript;
    SfListNode *node = (SfListNode *)ssScriptList;
    SfListNode *next;
    ssCurrentScript = 0;
    while (node != 0) {
        next = *(SfListNode **)((uint8_t *)node + 8);
        EGSListRemove(&ssScriptList, node);
        node = next;
    }
}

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
