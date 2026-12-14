#ifndef SF2_PSX_INLINE_H
#define SF2_PSX_INLINE_H

/* Instruction-emitting inline assembly the original source used for things C
 * cannot express (user decision 2026-12-03 10:44). Every function using these
 * macros is listed in agents/_claims/INLINE-ASM-FUNCTIONS.txt.
 *
 * Scratchpad stack switch: the game runs some heavy routines with SP moved to
 * the PlayStation scratchpad (0x1F8003DC), saving the caller's SP in the last
 * scratchpad word (0x1F8003FC). SF_SCRATCHPAD_ENTER/SF_SCRATCHPAD_LEAVE are
 * the pair; SF_SCRATCHPAD_CALL wraps one call. Host builds run the call on the
 * normal stack. */
#ifdef SF_PS1_MATCHING
#define SF_SCRATCHPAD_ENTER()                                                \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at")
#define SF_SCRATCHPAD_LEAVE()                                                \
    __asm__ volatile ("lui $29, 0x1f80\n\tlw $29, 1020($29)")
/* Load-delay slot after the SP reload: the original assembler (reorder mode)
 * filled it with a nop when the next instruction reads SP, e.g. the epilogue's
 * "lw ra". Inline asm is not reordered by our toolchain, so the last call of a
 * function spells the fill out with SF_SCRATCHPAD_CALL_LAST. */
#define SF_LOAD_DELAY() __asm__ volatile ("nop")
#else
#define SF_SCRATCHPAD_ENTER() ((void)0)
#define SF_SCRATCHPAD_LEAVE() ((void)0)
#define SF_LOAD_DELAY() ((void)0)
#endif

#define SF_SCRATCHPAD_CALL(call) \
    do {                         \
        SF_SCRATCHPAD_ENTER();   \
        call;                    \
        SF_SCRATCHPAD_LEAVE();   \
    } while (0)

#define SF_SCRATCHPAD_CALL_LAST(call) \
    do {                              \
        SF_SCRATCHPAD_CALL(call);     \
        SF_LOAD_DELAY();              \
    } while (0)

/* Whole call on the scratchpad stack inside one asm block (switch, argument,
 * jal, restore). Retail iGameCameraModeUpdateDisplay has an 8-byte frame with
 * no outgoing-argument area, which gcc only produces when the call itself is
 * not visible to it. */
#ifdef SF_PS1_MATCHING
#define SF_SCRATCHPAD_ASM_CALL1(fn, arg)                                     \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at\n\t" \
                      "move $4, %0\n\tjal " #fn "\n\t"                     \
                      "lui $29, 0x1f80\n\tlw $29, 1020($29)"               \
                      : : "r" (arg)                                        \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",   \
                        "$25", "$31", "memory")
#else
#define SF_SCRATCHPAD_ASM_CALL1(fn, arg) fn(arg)
#endif

/* Call through a function pointer with two arguments on the scratchpad stack,
 * all inside one asm block (switch, arguments, jalr, restore). Retail
 * MovementGobjMoveCAS passes its arguments unconverted here. The nop is the
 * jalr delay slot the original assembler filled. */
#ifdef SF_PS1_MATCHING
#define SF_SCRATCHPAD_ASM_CALLR2(fn, arg0, arg1)                             \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at\n\t" \
                      "move $4, %1\n\tmove $5, %2\n\tjalr %0\n\tnop\n\t"  \
                      "lui $29, 0x1f80\n\tlw $29, 1020($29)"               \
                      : : "r" (fn), "r" (arg0), "r" (arg1)                 \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",   \
                        "$25", "$31", "memory")
#else
#define SF_SCRATCHPAD_ASM_CALLR2(fn, arg0, arg1) (fn)(arg0, arg1)
#endif

/* Two-argument variant (FriendlyGobjEdgeProcess). */
#ifdef SF_PS1_MATCHING
#define SF_SCRATCHPAD_ASM_CALL2(fn, a, b)                                    \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at\n\t" \
                      "move $4, %0\n\tmove $5, %1\n\tjal " #fn "\n\t"       \
                      "lui $29, 0x1f80\n\tlw $29, 1020($29)"               \
                      : : "r" (a), "r" (b)                                 \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",   \
                        "$25", "$31", "memory")
#else
#define SF_SCRATCHPAD_ASM_CALL2(fn, a, b) fn(a, b)
#endif

/* Four-argument variant (SortHMDs' DoSortHMD). */
#ifdef SF_PS1_MATCHING
#define SF_SCRATCHPAD_ASM_CALL4(fn, a, b, c, d)                              \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at\n\t" \
                      "move $4, %0\n\tmove $5, %1\n\tmove $6, %2\n\t"     \
                      "move $7, %3\n\tjal " #fn "\n\t"                     \
                      "lui $29, 0x1f80\n\tlw $29, 1020($29)"               \
                      : : "r" (a), "r" (b), "r" (c), "r" (d)               \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",   \
                        "$25", "$31", "memory")
#else
#define SF_SCRATCHPAD_ASM_CALL4(fn, a, b, c, d) fn(a, b, c, d)
#endif
/* GTE (coprocessor 2) operations, using the macro names of Sony's PsyQ
 * inline_c.h. Only the macros a matched function needs are defined. */
#ifdef SF_PS1_MATCHING
#define gte_ldbkdir(r0, r1, r2)                                  \
    __asm__ volatile ("ctc2 %0, $13\n\tctc2 %1, $14\n\tctc2 %2, $15" \
                      : : "r" (r0), "r" (r1), "r" (r2))
#else
#define gte_ldbkdir(r0, r1, r2) ((void)(r0), (void)(r1), (void)(r2))
#endif

/* GTE leading-zero count: LZCS (data register 30) in, LZCR (data register 31) out.
 * 'out' is an in/out operand: callers that clear it first keep that store. */
#ifdef SF_PS1_MATCHING
#define gte_lzc(out, in)                                                     \
    __asm__ volatile ("mtc2 %1, $30\n\tnop\n\tnop\n\tmfc2 %0, $31"            \
                      : "=r" (out) : "r" (in), "0" (out))
#else
#define gte_lzc(out, in)                                                     \
    do {                                                                     \
        unsigned long lzc_v_ = (unsigned long)(in);                          \
        int lzc_n_ = 0;                                                      \
        while (lzc_n_ < 32 && !(lzc_v_ & 0x80000000UL)) {                    \
            lzc_v_ <<= 1;                                                    \
            lzc_n_++;                                                        \
        }                                                                    \
        (out) = lzc_n_;                                                      \
    } while (0)
#endif
#endif
