#include "sf/recovered.h"

/* EGSDeviceControllerVibrate (SYPHON.MAP name): queues a vibration instruction for the controller group of 'port'
 * (commands 0/1, when the group's actuator is enabled), clears the group's motors (2), or enables/disables the
 * group's actuator (3/4); returns 7 when the group's actuator is enabled, else 6. The parameters keep the
 * shared header's 32-bit prototype and are narrowed to the retail widths on entry. Found by the Claude MAIN
 * matcher (claude/sf2-match-main, candidate 2428_a.c); the header prototype's return type was corrected from
 * void to int32_t, which leaves every matched caller byte-identical. */
int32_t EGSDeviceControllerVibrate(uint32_t command_, uint32_t port_, uint32_t value_, uint32_t ticks_)
{
    int32_t command = command_;
    uint16_t port = port_;
    uint8_t value = value_;
    uint8_t ticks = ticks_;
    typedef struct SfVibrateSlot { int32_t command; int32_t port; int32_t value; int32_t ticks; } SfVibrateSlot;
    extern uint8_t D_8011F50C[];
    extern uint8_t D_8011F508[][2];
    extern SfVibrateSlot D_8012321C[6];
    extern void iControllerResetVibrationInstructions(void);
    int32_t pad = port >= 4;
    int32_t i;

    switch (command) {
    case 0:
    case 1:
        if (D_8011F50C[pad]) {
            for (i = 0; i < 6; i++) {
                if (!D_8012321C[i].ticks)
                    break;
            }
            if (i < 6) {
                D_8012321C[i].port = pad;
                D_8012321C[i].command = command;
                D_8012321C[i].value = command ? value : value != 0;
                D_8012321C[i].ticks = ticks;
            }
        }
        break;
    case 2:
        D_8011F508[pad][0] = 0;
        D_8011F508[pad][1] = 0;
        iControllerResetVibrationInstructions();
        break;
    case 3:
        D_8011F50C[pad] = 1;
        break;
    case 4:
        D_8011F50C[pad] = 0;
        D_8011F508[pad][0] = 0;
        D_8011F508[pad][1] = 0;
        iControllerResetVibrationInstructions();
        break;
    }
    return D_8011F50C[pad] ? 7 : 6;
}
