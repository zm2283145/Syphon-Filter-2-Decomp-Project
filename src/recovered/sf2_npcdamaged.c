#include "sf/recovered.h"

void NPCDamaged(int npc, int attacker)
{
    extern void NPCChangingTarget(int, int, int);
    char *gobj;
    char *other;
    if (npc >= 0 && attacker >= 0) {
        gobj = (char *)gGobjArray[npc];
        other = (char *)gGobjArray[attacker];
        if (gobj[38] == 2 && (unsigned char)(other[38] - 1) < 2) {
            NPCChangingTarget(npc, attacker, **(short **)(gobj + 20));
            **(short **)(gobj + 20) = attacker;
            **(int **)(gobj + 28) |= 0x40000;
        }
    }
}
