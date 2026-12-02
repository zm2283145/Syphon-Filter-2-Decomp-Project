#include "sf/recovered.h"

void iInitializeIntro(void)
{
    struct TitleMovieDescriptor;
    extern int32_t mCurItem;
    extern struct TitleMovieDescriptor *mStartupMovies[];
    extern uint32_t mMovieInterruptTime;
    extern void UnpauseTerrainStream(void);
    extern void SysPlayMovie(struct TitleMovieDescriptor *movie);
    extern void iExecuteIntro(void);

    if (mCurItem == 0) {
        UnpauseTerrainStream();
        SysPlayMovie(mStartupMovies[mCurItem]);
        mMovieInterruptTime = gSystemTick[0] + 40;
    } else {
        iExecuteIntro();
    }
}
