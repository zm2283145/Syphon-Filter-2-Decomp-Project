#include "sf/recovered.h"

void MemCardInit(void)
{
    extern void InitCARD(void);
    extern void StartCARD(void);
    extern void movieCardInitCore(void);
    InitCARD();
    StartCARD();
    movieCardInitCore();
}
