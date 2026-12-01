#include "sf/recovered.h"

uint32_t SysGetMovieStatus(void)
{
    return sf2_movie_status_bytes[3];
}
