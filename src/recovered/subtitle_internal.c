#include "sf/recovered.h"

/* iSubtitle (SYPHON.MAP): parses a subtitle line - '/NNN/' sets the delay of the queued SubtitleStart/SubtitleContinue
 * interrupt - and shows it: SF2 replaces the text of a still-showing subtitle (TextReplaceString, then
 * TextChangeStringDuration or TextRemoveString) before falling back to a new 200x32 window string. Adapted from the
 * SF3 main-b source (SF3 lacks the replace path). ssSubtitlePacket is an authored name. */

/* ssSubtitleString is the SF2 prototype SYPHON.MAP name; ssSubtitlePacket is a guess. */

void iSubtitle(uint8_t *text, uint32_t frames)
{
    extern int32_t ssSubtitleString;
    extern uint8_t ssSubtitlePacket[];
    void SubtitleStart(void);
    void SubtitleContinue(void);
    int32_t TextAddString(int32_t window, char *text, uint32_t frames, uint32_t flags);
    uint32_t TextIsStringShowing(uint32_t id);
    int32_t TextReplaceString(int32_t id, char *text);
    void TextChangeStringDuration(int32_t id, uint32_t frames);
    void TextRemoveString(int32_t id);
    void TextShowStringNow(uint32_t id);
    void TextSetStringIntensity(uint32_t id, uint8_t red, uint8_t green, uint8_t blue);
    char line[100];
    char *out;
    int32_t delay;
    int32_t i;
    uint8_t c;
    uint8_t end;
    int32_t window;

    out = line;
    delay = 0;
    if (frames) {
        EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0);
        EGSDisplayQueueInterrupt((SfAddress)SubtitleStart, 0, 0);
    }
    for (i = 0; i < 100; i++, text++, out++) {
        c = *text;
        if (c == 0) {
            goto terminate;
        }
        if (c == '/') {
            for (;;) {
                text++;
                c = *text;
                if (c >= '0' && c <= '9') {
                    delay = (c - '0') + delay * 10;
                    continue;
                }
                end = c;
                if (end == 0) {
                    break;
                }
                if (end == '/') {
                    break;
                }
            }
            EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0x7fffffff);
            if (delay != 0 && delay < 666) {
                EGSDisplayQueueInterrupt(line[0] ? (SfAddress)SubtitleContinue : (SfAddress)SubtitleStart,
                                         delay, end ? (uint32_t)text : 0);
            }
terminate:
            *out = 0;
            break;
        }
        *out = c;
    }
    if (TextIsStringShowing(ssSubtitleString)) {
        ssSubtitleString = TextReplaceString(ssSubtitleString, line);
        if (line[0]) {
            uint32_t d = 80;
            if (frames)
                d = frames;
            TextChangeStringDuration(ssSubtitleString, d);
        } else {
            TextRemoveString(ssSubtitleString);
            ssSubtitleString = -1;
        }
    } else if (line[0]) {
        window = TextAddWindow(-100, 42, 200, 32);
        TextSetWindowJustification(window, 0);
        TextSetWindowBackground(window, ssSubtitlePacket);
        EGSDisplayBuildPoly4FTrans(ssSubtitlePacket, 0x281814, 0, 0, 0, 0, 2);
        ssSubtitleString = TextAddString(window, line, frames ? frames : 120, 0);
        TextSetStringIntensity(ssSubtitleString, 255, 255, 0);
        TextShowStringNow(ssSubtitleString);
    } else {
        ssSubtitleString = -1;
    }
}
