#include "sf/recovered.h"

/* snd_SoundTickHandler (SYPHON.MAP name; 989snd tick handler): MyGP/TheirGP bracket, busy/lock guard, per-voice envelope
 * auto-free, event list, MIDI/XA tick procs, pending voice stop/start. gcc-2.8.1-psx with -fno-schedule-insns2
 * (compiler_extra_flags): retail keeps 'move v0,zero' right after the TheirGP call, before the register restores (same
 * finding as SF3 main-b). sf_sound_tick_busy (0x8011F474) is an authored name: the prototype global has no map symbol. */
int32_t snd_SoundTickHandler(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x44];
    } SfChannelStatus72;
    extern SfChannelStatus72 tick_channels[] __asm__("gChannelStatus");
    extern int16_t gEnvelopeStatus[];
    extern uint8_t gAutoFreeState[];
    extern uint32_t sf_sound_tick_word;
    extern uint32_t sf_sound_tick_busy;
    extern uint32_t gLockMasterTick;
    extern uint32_t gVoiceAllocatorInUse;
    extern uint32_t gTickAttentionNeeded;
    extern uint32_t gAwaitingKeyOn;
    extern uint32_t gKeyedOnVoices;
    extern uint32_t gKeyedOffVoices;
    extern SfAddress g_sndproc_MIDITickProc;
    extern SfAddress g_sndproc_XATickProc;
    void MyGP(void);
    void TheirGP(void);
    void snd_CheckStop(void);
    void SpuGetVoiceEnvelope(int32_t voice, int16_t *envelope);
    void snd_VoiceIsDone(int32_t voice);
    void snd_KeyOffVoice(int32_t voice);
    void snd_ProcessEventList(void);
    void snd_StopPendingVoices(void);
    void snd_StartPendingVoices(void);
    SfChannelStatus72 *ch;
    int16_t *envelope;
    uint8_t *auto_free;
    int32_t voice;
    uint32_t mask;
    int16_t env;
    MyGP();
    if (sf_sound_tick_busy == 0 && gLockMasterTick == 0) {
        sf_sound_tick_busy = 1;
        if (gVoiceAllocatorInUse) {
            gTickAttentionNeeded = 1;
        } else {
            sf_sound_tick_word++;
            snd_CheckStop();
            for (voice = 0, envelope = gEnvelopeStatus, auto_free = gAutoFreeState, ch = tick_channels; voice < 24;
                 envelope++, auto_free++, voice++, ch++) {
                if (ch->status_00 == 1 && !(gAwaitingKeyOn & (mask = 1 << voice))) {
                    SpuGetVoiceEnvelope(voice, &env);
                    if (env == 0) {
                        if (gKeyedOffVoices & mask) {
                            snd_VoiceIsDone(voice);
                        } else if (gKeyedOnVoices & mask) {
                            if (*envelope)
                                *auto_free = 8;
                            else if (--*auto_free == 0)
                                snd_KeyOffVoice(voice);
                            *envelope = env;
                        }
                    }
                }
            }
            snd_ProcessEventList();
            if (g_sndproc_MIDITickProc)
                ((void (*)(void))(uintptr_t)g_sndproc_MIDITickProc)();
            if (g_sndproc_XATickProc)
                ((void (*)(void))(uintptr_t)g_sndproc_XATickProc)();
            snd_StopPendingVoices();
            snd_StartPendingVoices();
        }
        sf_sound_tick_busy = 0;
    }
    TheirGP();
    return 0;
}
