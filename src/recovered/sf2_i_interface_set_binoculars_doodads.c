#include "sf/recovered.h"

void iInterfaceSetBinocularsDoodads(char *iface, int angle, int range)
{
    extern char sf_binoculars_format_8010a5f4[];
    extern int TextReplaceString(int, char *);
    char text[24];
    int string = *(int *)(iface + 0x54);
    if (string != -1) {
        angle = angle * 360 / 4096;
        if (angle < 0)
            angle += 360;
        sprintf(text, sf_binoculars_format_8010a5f4, angle, range);
        *(int *)(iface + 0x54) = TextReplaceString(string, text);
    }
}
