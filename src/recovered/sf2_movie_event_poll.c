#include "sf/recovered.h"

/* MOVIE.OVL +0x34F0: poll the eight stream events and clear the associated
 * status words. Volatile preserves the retail load after each chained store. */
void MovieFunction_34F0(void)
{
    extern int32_t D_80147820;
    extern int32_t D_80147824;
    extern int32_t D_80147828;
    extern int32_t D_8014782C;
    extern int32_t D_80147830;
    extern int32_t D_80147834;
    extern int32_t D_80147838;
    extern int32_t D_8014783C;
    extern volatile int32_t movieEventSpError;
    extern volatile int32_t movieEventSpErrorx;
    extern volatile int32_t movieEventSpIOE;
    extern volatile int32_t movieEventSpIOEx;
    extern volatile int32_t movieEventSpNewcard;
    extern volatile int32_t movieEventSpNewcardx;
    extern volatile int32_t movieEventSpTimeout;
    extern volatile int32_t movieEventSpTimeoutx;

    TestEvent(D_80147820);
    TestEvent(D_80147824);
    TestEvent(D_80147828);
    TestEvent(D_8014782C);
    TestEvent(D_80147830);
    TestEvent(D_80147834);
    TestEvent(D_80147838);
    TestEvent(D_8014783C);

    movieEventSpNewcard = 0;
    movieEventSpTimeout = movieEventSpNewcard;
    movieEventSpError = movieEventSpTimeout;
    movieEventSpIOE = movieEventSpError;
    movieEventSpNewcardx = 0;
    movieEventSpTimeoutx = movieEventSpNewcardx;
    movieEventSpErrorx = movieEventSpTimeoutx;
    movieEventSpIOEx = movieEventSpErrorx;
}
