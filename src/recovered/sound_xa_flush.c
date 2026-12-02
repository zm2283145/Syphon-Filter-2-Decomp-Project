#include "sf/recovered.h"

extern void sf_unprepare_xa_call_view(void);

void SysFlushXA(void)
{
    sf_unprepare_xa_call_view();
    UnpauseTerrainStream();
}
