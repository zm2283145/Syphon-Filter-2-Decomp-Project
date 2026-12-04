#include "sf/recovered.h"

/* TextUpdate: SYPHON.MAP name by position (after iRunWindowBackground) with the same SF2 references (gSystemTick,
 * mWindowList, iTextUpdateWindow, SysIsPaused); re-arms itself through EGSDisplayQueueInterrupt. Port of SF3 main-b.
 * mLastTextTick (sdata 0x8011F2D8) is an authored name. Runs the window updates once per tick and re-arms
 * itself for the earliest tick any window needs. */

void TextUpdate(void)
{
    extern uint32_t mLastTextTick;
    extern uint32_t iTextUpdateWindow(SfTextWindowView *window);
    uint32_t next = (uint32_t)-1;
    uint32_t tick = gSystemTick[0];
    SfTextWindowView *window;
    uint32_t t;
    uint8_t i;

    if (tick != 0 && mLastTextTick == tick) {
        return;
    }
    mLastTextTick = tick;
    window = mWindowList;
    for (i = 0; i < 8; i++, window++) {
        if (*(uint32_t *)window != 0) {
            t = iTextUpdateWindow(window);
            if (t < next) {
                next = t;
            }
        }
    }
    t = iTextUpdateWindow(0);
    if (t < next) {
        next = t;
    }
    if (!(uint8_t)SysIsPaused()) {
        if (next == 0) {
            SysPostMessage(29, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
            mNextUpdate = gSystemTick[0] + 1;
        } else if (next != mNextUpdate) {
            if (next != (uint32_t)-1) {
                EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)TextUpdate, next - gSystemTick[0] + 1, 0);
            }
            mNextUpdate = next;
        }
    } else {
        mNextUpdate++;
    }
}