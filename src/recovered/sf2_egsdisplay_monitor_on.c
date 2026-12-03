#include "sf/recovered.h"

/* EGSDisplayMonitorOn: SYPHON.MAP name. Turns the monitor camera (gMonitorCam) on for 'anim': screen rectangle
 * (sf_egs_display_monitor_rect_8011ed6c, AUTHORED name), mode 3, size 140, the animation and its frame, flag bit 0 and the
 * current level serial (sf_level_serial_8012099c, AUTHORED name). */
void EGSDisplayMonitorOn(uint8_t *anim)
{
    typedef struct {
        int32_t frame;
        int16_t size;
        uint16_t flags;
        uint8_t mode;
        uint8_t pad9[3];
        void *rect;
        uint8_t pad16[4];
        int32_t active;
        uint8_t pad24[132];
        int32_t serial;
        uint8_t *anim;
    } EGSMonitor;
    extern EGSMonitor *gMonitorCam;
    extern uint8_t sf_egs_display_monitor_rect_8011ed6c[8];
    extern int32_t sf_level_serial_8012099c[];
    EGSMonitor *m = gMonitorCam;

    m->rect = sf_egs_display_monitor_rect_8011ed6c;
    m->active = 1;
    m->mode = 3;
    m->size = 140;
    m->frame = *(int32_t *)(anim + 8);
    m->anim = anim;
    m->serial = sf_level_serial_8012099c[0];
    m->flags |= 1;
}