#include "sf/recovered.h"

void iInitializeDemo(void)
{
    typedef struct TitleMovieDescriptor {
        uint16_t control_low;
        uint16_t control_high;
        uint16_t width;
        uint16_t height;
        uint16_t offset_x;
        uint16_t offset_y;
        uint32_t reserved[3];
    } TitleMovieDescriptor;
    extern uint32_t titleDemoMovieIndex;
    extern TitleMovieDescriptor *mTitleDemoMovies;
    extern void SysPlayMovie(TitleMovieDescriptor *descriptor);

    titleDemoMovieIndex++;
    if (titleDemoMovieIndex >= 2)
        titleDemoMovieIndex = 0;
    SysPlayMovie(mTitleDemoMovies + titleDemoMovieIndex);
}
