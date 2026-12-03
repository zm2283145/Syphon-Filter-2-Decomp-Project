#include "sf/recovered.h"

/* Ported from the SF2 repository source (src/recovered/script_subtitle.c, SF2 retail 0x800B3644); names from the SF2 SYPHON.MAP. */

void iScriptEvent(int32_t id)
{
    extern int32_t ssSubtitleXAPlaying;
    extern void SubtitleContinue();
    if (id == ssSubtitleXAPlaying) {
        ssSubtitleXAPlaying = -1;
        EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0x7FFFFFFF);
        TextRemoveWindowNow(TextAddWindow(-100, 42, 200, 32));
    }
}
