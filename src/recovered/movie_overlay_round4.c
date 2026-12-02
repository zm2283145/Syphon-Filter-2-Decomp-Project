#include "sf/recovered.h"

int32_t funcEvSpIOE(void)
{
    extern int32_t movieEventSpIOE;
    movieEventSpIOE = 1;
    return 0;
}

int32_t funcEvSpError(void)
{
    extern int32_t movieEventSpError;
    movieEventSpError = 1;
    return 0;
}

int32_t funcEvSpTimeout(void)
{
    extern int32_t movieEventSpTimeout;
    movieEventSpTimeout = 1;
    return 0;
}

int32_t funcEvSpNewcard(void)
{
    extern int32_t movieEventSpNewcard;
    movieEventSpNewcard = 1;
    return 0;
}

int32_t funcEvSpIOEx(void)
{
    extern int32_t movieEventSpIOEx;
    movieEventSpIOEx = 1;
    return 0;
}

int32_t funcEvSpErrorx(void)
{
    extern int32_t movieEventSpErrorx;
    movieEventSpErrorx = 1;
    return 0;
}

int32_t funcEvSpTimeoutx(void)
{
    extern int32_t movieEventSpTimeoutx;
    movieEventSpTimeoutx = 1;
    return 0;
}

int32_t funcEvSpNewcardx(void)
{
    extern int32_t movieEventSpNewcardx;
    movieEventSpNewcardx = 1;
    return 0;
}
