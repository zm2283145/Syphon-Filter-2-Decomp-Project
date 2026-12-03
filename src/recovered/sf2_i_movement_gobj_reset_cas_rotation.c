#include "sf/recovered.h"

void iMovementGobjResetCAS_Rotation(int gobj, char *cas)
{
    typedef struct {
        uint32_t pad0 : 2;
        uint32_t b2 : 1;
        uint32_t b3 : 1;
        uint32_t b4 : 1;
        uint32_t b5 : 1;
        uint32_t b6 : 1;
        uint32_t b7 : 1;
    } CasResetFlags;
    CasResetFlags *flags = (CasResetFlags *)(cas + 64);

    *(int32_t *)(cas + 56) = 6;
    *(int32_t *)(cas + 60) = 6;
    *(uint32_t *)(cas + 368) = 0x80000001;
    *(int32_t *)(cas + 8) = 0;
    *(int32_t *)(cas + 12) = 0;
    *(int32_t *)(cas + 16) = 0;
    *(int32_t *)(cas + 24) = 0;
    *(int32_t *)(cas + 28) = 0;
    *(int32_t *)(cas + 32) = 0;
    *(int32_t *)(cas + 40) = 0;
    *(int32_t *)(cas + 44) = 0;
    *(int32_t *)(cas + 48) = 0;
    *(int32_t *)(cas + 236) = 0;
    *(int32_t *)(cas + 240) = 0;
    *(int32_t *)(cas + 260) = 0;
    *(int32_t *)(cas + 264) = 0;
    *(int32_t *)(cas + 268) = 0;
    flags->b2 = 0;
    flags->b3 = 0;
    flags->b4 = 0;
    flags->b5 = 0;
    flags->b6 = 1;
    flags->b7 = 1;
}
