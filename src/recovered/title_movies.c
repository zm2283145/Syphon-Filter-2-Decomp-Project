#include "sf/recovered.h"

/* The prototype MAP names this descriptor table and the three pointer owners.
 * The two control halfwords and three trailing words need further analysis. */
typedef struct TitleMovieDescriptor {
    uint16_t control_low;
    uint16_t control_high;
    uint16_t width;
    uint16_t height;
    uint16_t offset_x;
    uint16_t offset_y;
    uint32_t reserved[3];
} TitleMovieDescriptor;

TitleMovieDescriptor mTitleModeMovies[8] = {
    {0xFF, 0, 320, 240, 0, 0, {0, 0, 0}},
    {0xFF, 1, 320, 240, 0, 0, {0, 0, 0}},
    {0xFF, 1, 320, 240, 0, 0, {0, 0, 0}},
    {0xFF, 1, 512, 240, 0, 40, {0, 0, 0}},
    {0xFF, 0, 320, 240, 0, 0, {0, 0, 0}},
    {0xFF, 0, 320, 240, 0, 40, {0, 0, 0}},
    {0xFF, 0, 320, 240, 0, 0, {0, 0, 0}},
    {0xFF, 0, 320, 240, 0, 0, {0, 0, 0}},
};

TitleMovieDescriptor *mStartupMovies[4] = {
    &mTitleModeMovies[0],
    &mTitleModeMovies[1],
    &mTitleModeMovies[2],
    &mTitleModeMovies[3],
};

TitleMovieDescriptor *mTitleScreenMovie = &mTitleModeMovies[4];
TitleMovieDescriptor *mTitleDemoMovies = &mTitleModeMovies[6];
