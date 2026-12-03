#include "sf/recovered.h"

/* SF2 mission overlay routines (agent ovl-b), round 3. Function and global
 * names are the January 2000 prototype SYPHON.MAP names; struct tags and
 * field names are authored observations only. */

void iHwayDamageDestroyedCallback(int16_t index, int16_t killer)
{
    extern int32_t gLevelGameObjCount;
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 93) {
        int32_t group = ((SF2MissionEntry76 *)gameObjectsInfo)[index].group;
        int32_t i;
        for (i = 0; i < gLevelGameObjCount; i++) {
            SF2MissionActor *actor = (SF2MissionActor *)gGobjArray[i];
            if (actor == 0)
                continue;
            if (actor->kind == 4 && actor->health->current > 0
                && (actor->flags & 2)
                && ((SF2MissionEntry76 *)gameObjectsInfo)[i].group == group) {
                actor->health->current = -1;
                SysPostMessage(12, 5, killer, i, 0, 0, 0, 0);
            } else if (actor->kind == 5
                       && ((SF2MissionEntry76 *)gameObjectsInfo)[i].group == group) {
                actor->flags_27 &= ~2;
                actor->health->current = actor->health->maximum;
            } else if (((SF2MissionEntry76 *)gameObjectsInfo)[i].kind == 93
                       && actor->health->current > 0) {
                actor->health->current = -1;
                SysPostMessage(12, 5, killer, i, 0, 0, 0, 0);
            }
        }
        ((SF2MissionActor *)gGobjArray[index])->flags_27 |= 2;
    }
}
