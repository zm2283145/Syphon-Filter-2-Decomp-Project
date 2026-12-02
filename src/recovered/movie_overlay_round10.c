#include "sf/recovered.h"

void MovieResync(void)
{
    extern void movieResyncStream(void);
    movieResyncStream();
}
