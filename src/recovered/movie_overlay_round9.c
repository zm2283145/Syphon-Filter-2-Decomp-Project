#include "sf/recovered.h"

int32_t MemCardEventStatusPrimary(void)
{
    extern int32_t movieEventSpIOE;
    extern int32_t movieEventSpError;
    extern int32_t movieEventSpTimeout;
    extern int32_t movieEventSpNewcard;
    return movieEventSpIOE + (movieEventSpError << 1) +
           (movieEventSpTimeout << 2) + (movieEventSpNewcard << 3);
}

int32_t MemCardEventStatusSecondary(void)
{
    extern int32_t movieEventSpIOEx;
    extern int32_t movieEventSpErrorx;
    extern int32_t movieEventSpTimeoutx;
    extern int32_t movieEventSpNewcardx;
    return movieEventSpIOEx + (movieEventSpErrorx << 1) +
           (movieEventSpTimeoutx << 2) + (movieEventSpNewcardx << 3);
}
