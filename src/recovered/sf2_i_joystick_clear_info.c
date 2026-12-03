#include "sf/recovered.h"

void iJoystickClearInfo(int joystick, int player)
{
    struct button { int a; int b; char c; char pad[3]; int d; int e; short f; short g; };
    extern struct button mJoyBtnInfo[][8][16];
    unsigned int i;
    struct button *buttons = mJoyBtnInfo[player][joystick];
    for (i = 9; i < 16; i++) {
        buttons[i].a = 0;
        buttons[i].b = 0;
        buttons[i].c = 0;
        buttons[i].d = 0;
        buttons[i].f = 0;
        buttons[i].g = -1;
    }
}
