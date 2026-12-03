#include "sf/recovered.h"

/* iFaceListCollectGameObjectPolys / iFaceListPrepare / iFaceListRevert: SYPHON.MAP names. The calls run on the
   scratchpad stack unless GetSp() says the stack is already there; whole-call asm blocks (SF_SCRATCHPAD_ASM_CALL1 and
   a local two-argument variant). Ported from SF3 main-b. gcc-2.7.2-psx. */

void iFaceListCollectGameObjectPolys(uint8_t *gobj)
{
    extern int32_t GetSp(void);
    extern void iFacelistTransformEmdGameObjectFaces(uint8_t *gobj);
    extern void GobjCollideLoop(uint8_t *gobj);
    if (gobj) {
        if (GetSp() > 0) {
            iFacelistTransformEmdGameObjectFaces(gobj);
        } else {
            SF_SCRATCHPAD_ASM_CALL1(iFacelistTransformEmdGameObjectFaces, gobj);
        }
        SF_SCRATCHPAD_ASM_CALL1(GobjCollideLoop, gobj);
    }
    SF_LOAD_DELAY();
}

void iFaceListPrepare(uint8_t *gobj)
{
#ifdef SF_PS1_MATCHING
#define FACE_SCRATCHPAD_CALL2(fn, a, b)                                      \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at\n\t" \
                      "move $4, %0\n\tmove $5, %1\n\tjal " #fn "\n\t"      \
                      "lui $29, 0x1f80\n\tlw $29, 1020($29)"               \
                      : : "r" (a), "r" (b)                                 \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",   \
                        "$25", "$31", "memory")
#else
#define FACE_SCRATCHPAD_CALL2(fn, a, b) fn(a, b)
#endif
    extern int32_t GetSp(void);
    extern void iFaceListNegateY(uint8_t *list, int32_t mode);
    uint8_t *camera;
    if (gobj) {
        camera = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xe0)) + 0x1a8;
        if (GetSp() > 0) {
            iFaceListNegateY(*(uint8_t **)(gobj + 8), 1);
        } else {
            gobj = *(uint8_t **)(gobj + 8);
            FACE_SCRATCHPAD_CALL2(iFaceListNegateY, gobj, 1);
        }
        if (GetSp() > 0) {
            iFaceListNegateY(camera, 1);
        } else {
            FACE_SCRATCHPAD_CALL2(iFaceListNegateY, camera, 1);
        }
    }
    SF_LOAD_DELAY();
#undef FACE_SCRATCHPAD_CALL2
}

void iFaceListRevert(uint8_t *gobj)
{
#ifdef SF_PS1_MATCHING
#define FACE_SCRATCHPAD_CALL2(fn, a, b)                                      \
    __asm__ volatile (".set noat\n\tlui $1, 0x1f80\n\tsw $29, 1020($1)\n\t" \
                      "lui $29, 0x1f80\n\tori $29, $29, 0x3dc\n\t.set at\n\t" \
                      "move $4, %0\n\tmove $5, %1\n\tjal " #fn "\n\t"      \
                      "lui $29, 0x1f80\n\tlw $29, 1020($29)"               \
                      : : "r" (a), "r" (b)                                 \
                      : "$1", "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", \
                        "$10", "$11", "$12", "$13", "$14", "$15", "$24",   \
                        "$25", "$31", "memory")
#else
#define FACE_SCRATCHPAD_CALL2(fn, a, b) fn(a, b)
#endif
    extern int32_t GetSp(void);
    extern void iFaceListNegateY(uint8_t *list, int32_t mode);
    uint8_t *camera;
    if (gobj) {
        camera = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xe0)) + 0x1a8;
        if (GetSp() > 0) {
            iFaceListNegateY(*(uint8_t **)(gobj + 8), 0);
        } else {
            gobj = *(uint8_t **)(gobj + 8);
            FACE_SCRATCHPAD_CALL2(iFaceListNegateY, gobj, 0);
        }
        if (GetSp() > 0) {
            iFaceListNegateY(camera, 0);
        } else {
            FACE_SCRATCHPAD_CALL2(iFaceListNegateY, camera, 0);
        }
    }
    SF_LOAD_DELAY();
#undef FACE_SCRATCHPAD_CALL2
}

