#include "sf/recovered.h"

void InterfaceCountdownAbort(char *iface)
{
    extern char *gInterface[];
    extern int TextIsStringShowing(int);
    extern void TextRemoveString(int);
    int i;
    if (iface == 0) {
        for (i = 0; i < 2; i++) {
            if (gInterface[i])
                InterfaceCountdownAbort(gInterface[i]);
        }
        return;
    }
    if (TextIsStringShowing(*(int *)(iface + 0xc44)))
        TextRemoveString(*(int *)(iface + 0xc44));
    *(int *)(iface + 0xc44) = -1;
    *(int *)(iface + 0xc48) = -1;
    *(int *)(iface + 0xc4c) = -1;
    *(int *)(iface + 0xc50) = 0;
    *(int *)(iface + 0xc54) = 0;
}
