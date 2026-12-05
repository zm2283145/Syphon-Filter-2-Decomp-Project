#include "sf/recovered.h"

/* Bulk-sweep MOVIE.OVL routine. No map symbol: runs the current user function
 * from the function table on its 16-byte argument block and pops it when done. */
void sf_movie_user_func_step_8014528C(void)
{
    extern uint8_t D_801477D0[];
    extern int32_t movieUserFuncStatus;
    extern int32_t (*D_80147810[])(uint8_t *);
    if (movieUserFuncStatus >= 0) {
        if (D_80147810[movieUserFuncStatus](&D_801477D0[movieUserFuncStatus * 0x10]) != 0) {
            movieUserFuncStatus--;
        }
    }
}
