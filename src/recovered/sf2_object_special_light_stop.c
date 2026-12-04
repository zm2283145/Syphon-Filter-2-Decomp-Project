#include "sf/recovered.h"

/* ObjectSpecialLightStop: SYPHON.MAP name (SF2 0x800431D0, 380 bytes in both games). Removes object 'data' (id at +2)
 * from the special-light list (count +0, up to 12 ids from +4, current id +52, hide callback +60, may-hide check +64).
 * The current light is then hidden (when the removed one was not the current light, only if there is one and the
 * may-hide check allows it) and the light timer is restarted with no current light. */
void ObjectSpecialLightStop(void *light_, short *data)
{
    typedef struct {
        int count;
        int ids[12];
        int current;
        int pad[1];
        void (*hide)(uint32_t gobj);
        unsigned char (*mayHide)(short *data, int current);
    } SfSpecialLight;
#define light ((SfSpecialLight *)light_)
    extern void iObjectSpecialLightCallback();
    extern void SysExeTickQueueTimer(void *, int, SfSpecialLight *);
    extern uint32_t *gGobjArray;
    unsigned char wasCurrent = 0;
    unsigned char found = 0;
    int n;
    int i;
    int j;
    int k;

    n = light->count;
    for (i = 0; i < n; i++) {
        if (light->ids[i] == data[1]) {
            found = 1;
            wasCurrent = light->ids[i] == light->current;
            break;
        }
    }
    if (!found)
        return;
    if (--light->count < 0)
        light->count = 0;
    n = light->count;
    for (j = i, k = i + 1; j < n; j++, k++)
        light->ids[j] = light->ids[k];
    light->ids[n] = -1;
    if (!wasCurrent) {
        if (light->current == -1)
            return;
        if (light->mayHide == 0)
            return;
        if (!light->mayHide(data, light->current))
            return;
    }
    light->hide(gGobjArray[light->current]);
    light->current = -1;
    SysExeTickQueueTimer(iObjectSpecialLightCallback, 1, light);
#undef light
}