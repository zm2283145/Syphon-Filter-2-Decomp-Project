#include "sf/recovered.h"

int LevelMissionCenterMsg(int text, int arg, unsigned char noshow)
{
    extern int TextAddString(int, int, int, int);
    extern void TextShowStringNow(int);
    extern void TextSetStringIntensity(int, int, int, int);
    extern void TextStringMakeNoise(int, int);
    int window;
    int string;
    window = TextAddWindow(-140, -6, 280, 25);
    TextSetWindowJustification(window, 0);
    string = TextAddString(window, text, arg, 0);
    if (!noshow)
        TextShowStringNow(string);
    TextSetStringIntensity(string, 255, 255, 255);
    TextStringMakeNoise(string, 1);
    return string;
}
