#include "sf/recovered.h"

void Subtitle(char *text, int32_t frames)
{
    extern int32_t ssExecuteTime, ssThisXATime, ssSubtitleXAPlaying, ssSubtitleFrames;
    extern int16_t ssThisXA;
    extern char ssSubtitleText[];
    extern char *ssQueuedSubtitleText;
    extern void iSubtitle(char *, int32_t);
    if (ssThisXATime == ssExecuteTime - 1) {
        if (ssThisXA >= 0 && ssSubtitleXAPlaying == ssThisXA) {
            strcpy(ssSubtitleText, text);
            iSubtitle(ssSubtitleText, frames);
        } else {
            ssQueuedSubtitleText = text;
            ssSubtitleFrames = frames;
        }
    }
}

void iScriptEventSubtitle(int32_t id)
{
    extern int32_t ssSubtitleXAPlaying;
    extern void SubtitleContinue();
    if (id == ssSubtitleXAPlaying) {
        ssSubtitleXAPlaying = -1;
        EGSDisplayQueueInterrupt((SfAddress)SubtitleContinue, 0, 0x7FFFFFFF);
        TextRemoveWindowNow(TextAddWindow(-100, 42, 200, 32));
    }
}

void ScriptFlush(void)
{
    extern SfAddress ssScriptList;
    extern int32_t ssCurrentScript;
    SfListNode *node = (SfListNode *)ssScriptList;
    SfListNode *next;
    ssCurrentScript = 0;
    while (node != 0) {
        next = *(SfListNode **)((uint8_t *)node + 8);
        EGSListRemove(&ssScriptList, node);
        node = next;
    }
}
