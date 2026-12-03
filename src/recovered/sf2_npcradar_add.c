#include "sf/recovered.h"

/* NPCRadarAdd: SYPHON.MAP name (port of SF3's match; SF2 has no health or kind checks). Puts an NPC on the radar once
 * (AI flag 0x20000): tells the night-vision-strings object about it when that is on, adds its special-string marker on the player interface (gPlayerInfo +216)
 * (or turns its string on), adds the radar blip and posts message 0x29xxxx with the NPC's object id. */
void NPCRadarAdd(int id)
{
    extern int16_t gNPCNightVisionStringsGobjID;
    extern uint8_t gNPCNightVisionStringsOn;
    extern uint8_t gPlayerInfo_b[] __asm__("gPlayerInfo");
    extern int NPCGetSpecialString(int id, int which);
    extern void InterfaceAddMarker(uint32_t iface, uint8_t *gobj, int string, int time);
    extern void ObjectTurnOnString(uint8_t *gobj);
    extern void ObjectRadarAdd(int id);
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    uint8_t *npc = gGobjArray_l[0][id];
    uint32_t *ai = *(uint32_t **)(npc + 28);
    int string;

    if (ai == 0 || (ai[1] & 0x20000))
        return;
    ai[1] |= 0x20000;
    if (gNPCNightVisionStringsGobjID != -1 && gNPCNightVisionStringsOn)
        SysPostMessage(5, 5, id, gNPCNightVisionStringsGobjID, 0, 0, 0, 0);
    string = NPCGetSpecialString(id, 1);
    if (string)
        InterfaceAddMarker(*(uint32_t *)(gPlayerInfo_b + 216), npc, string, 60);
    else if (npc[39] & 0x40)
        ObjectTurnOnString(npc);
    ObjectRadarAdd(id);
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(npc + 2) | 0x290000, 0, 0, 0);
}

