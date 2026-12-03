#include "sf/recovered.h"

void LevelMissionStatusMsg(char *text)
{
    extern unsigned int gExeTick_l[] __asm__("gExeTick");
    extern unsigned int gExeTick_m[] __asm__("gExeTick+0");
    extern unsigned int mNextTickAllowMsgIncompleteObjectives;
    extern int strlen(const char *text) __asm__("strlen");
    extern void SetNextTickAllowMsgLongText(unsigned int tick);
    extern int InterfaceMessage(char *iface, char *text, int width);
    if (gExeTick_l[0] > mNextTickAllowMsgIncompleteObjectives) {
        int width = strlen(text) * 2 + 24;
        SetNextTickAllowMsgLongText(mNextTickAllowMsgIncompleteObjectives = gExeTick_m[0] + width + 16);
        InterfaceMessage(0, text, width);
    }
}
