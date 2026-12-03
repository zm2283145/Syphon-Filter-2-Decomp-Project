#include "sf/recovered.h"

int InterfaceMessage(char *iface, char *text, int width)
{
    extern char *gInterface;
    extern int iInterfaceAddMessageWindow(char *);
    extern int strlen();
    extern int TextAddString(int, char *, int, int);
    int window;
    if (iface == 0)
        iface = gInterface;
    window = *(int *)(iface + 0x2bc);
    if (window == -1)
        window = iInterfaceAddMessageWindow(iface);
    if (width == 0)
        width = strlen(text) * 2 + 24;
    return TextAddString(window, text, width, 0);
}
