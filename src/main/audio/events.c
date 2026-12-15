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

uint32_t snd_GetTick(void)
{
    extern uint32_t sf_sound_tick_word;
    return sf_sound_tick_word;
}

/* 989 Studios sound driver (989snd), timed sound events. Names from SYPHON.MAP. */
void snd_InitEventEngine(void)
{
    typedef struct SfSoundEvent36 {
        uint32_t word_00;
        uint32_t word_04;
        uint32_t word_08[3];
        uint16_t half_14;
        uint16_t half_16;
        uint32_t word_18[3];
    } SfSoundEvent36;
    extern SfSoundEvent36 gEventList[];
    extern SfAddress gEventListHead;
    int32_t i;
    gLockoutEventProcessing = 1;
    gEventListHead = 0;
    for (i = 0; i < 32; i++) {
        gEventList[i].half_14 = 0;
        gEventList[i].word_00 = 0;
        gEventList[i].word_04 = 0;
    }
    gSEventsPaused = 0;
    gLockoutEventProcessing = 0;
}

/* snd_ProcessEventList (SYPHON.MAP; 989snd, gcc-2.8.1-psx): runs the sound event list unless event processing is
 * locked out or paused. Each event with repeat mode 1 counts down; at zero its callback gets the value advanced by its
 * step, and a repeating event that is not finished reloads its countdown; finished events are removed. The step is
 * loaded into the result variable first (retail reuses that register). Field names authored. */
void snd_ProcessEventList(void)
{
    typedef struct SfSoundEvent36 {
        struct SfSoundEvent36 *prev_00;
        struct SfSoundEvent36 *next_04;
        uint32_t handle_08;
        uint32_t sound_0c;
        int32_t value_10;
        int16_t kind_14;
        int16_t reload_16;
        int16_t delta_18;
        int16_t countdown_1a;
        int16_t repeat_1c;
        int16_t pad_1e;
        int32_t (*proc_20)(struct SfSoundEvent36 *event, int32_t value);
    } SfSoundEvent36;

    extern SfSoundEvent36 *gEventListHead;

    

    

    void snd_RemoveEvent(SfSoundEvent36 *event);
    SfSoundEvent36 *event, *current;
    int32_t done;
    if (gLockoutEventProcessing || gSEventsPaused)
        return;
    event = gEventListHead;
    while (event) {
        done = 0;
        if (event->repeat_1c == 1)
            event->countdown_1a--;
        if (event->countdown_1a == 0) {
            done = event->delta_18;
            done = event->proc_20(event, event->value_10 += done);
            if (done == 0 && event->repeat_1c == 1)
                event->countdown_1a = event->reload_16;
        }
        current = event;
        event = event->next_04;
        if (done)
            snd_RemoveEvent(current);
    }
}

void snd_RemoveEvent(uint8_t *event)
{
    extern SfAddress gEventListHead;
    uint8_t *prev, *next;
    if (event && *(int16_t *)(event + 0x14)) {
        prev = (uint8_t *)(uintptr_t)*(SfAddress *)event;
        if (prev)
            *(SfAddress *)(prev + 4) = *(SfAddress *)(event + 4);
        else
            gEventListHead = *(SfAddress *)(event + 4);
        next = (uint8_t *)(uintptr_t)*(SfAddress *)(event + 4);
        if (next)
            *(SfAddress *)next = *(SfAddress *)event;
        *(int16_t *)(event + 0x14) = 0;
        *(SfAddress *)event = 0;
        *(SfAddress *)(event + 4) = 0;
    }
}

uint8_t *snd_GetFreeEvent(void)
{
    /* Byte view of gEventList (36-byte records). */
    extern uint8_t gEventListBytes[] __asm__("gEventList");
    uint8_t *event;
    int32_t i;
    if (gSEventsPaused)
        return 0;
    for (i = 0, event = gEventListBytes; i < 32; i++, event += 36) {
        if (*(int16_t *)(event + 0x14) == 0)
            return event;
    }
    return 0;
}

void snd_StartEvent(uint8_t *event)
{
    extern SfAddress gEventListHead;
    uint8_t *walk = (uint8_t *)(uintptr_t)gEventListHead;
    gLockoutEventProcessing = 1;
    if (walk != event && *(SfAddress *)event == 0) {
        *(SfAddress *)(event + 4) = 0;
        if (walk == 0) {
            gEventListHead = (SfAddress)(uintptr_t)event;
            *(SfAddress *)event = 0;
        } else {
            while (*(SfAddress *)(walk + 4))
                walk = (uint8_t *)(uintptr_t)*(SfAddress *)(walk + 4);
            *(SfAddress *)(walk + 4) = (SfAddress)(uintptr_t)event;
            *(SfAddress *)event = (SfAddress)(uintptr_t)walk;
        }
    }
    gLockoutEventProcessing = 0;
}

uint8_t *snd_FindMatchingEvent(uint32_t handle, uint32_t sound, int16_t kind)
{
    extern SfAddress gEventListHead;
    uint8_t *event;
    for (event = (uint8_t *)(uintptr_t)gEventListHead; event; event = (uint8_t *)(uintptr_t)*(SfAddress *)(event + 4)) {
        if (*(uint32_t *)(event + 8) == handle && *(uint32_t *)(event + 0x0c) == sound &&
            *(int16_t *)(event + 0x14) == kind) {
            gLockoutEventProcessing = 1;
            return event;
        }
    }
    return 0;
}

void snd_RemoveAllEventsForSound(uint32_t handle, uint32_t sound)
{
    extern SfAddress gEventListHead;
    void snd_RemoveEvent(uint8_t *event);
    uint8_t *event, *next;
    if (handle) {
        next = (uint8_t *)(uintptr_t)gEventListHead;
        gLockoutEventProcessing = 1;
        event = next;
        if (next) {
            do {
                next = (uint8_t *)(uintptr_t)*(SfAddress *)(next + 4);
                if (*(uint32_t *)(event + 8) == handle && *(uint32_t *)(event + 0x0c) == sound) {
                    snd_RemoveEvent(event);
                }
#ifdef SF_PS1_MATCHING
                __asm__ volatile ("");
#endif
                event = next;
            } while (next);
        }
        gLockoutEventProcessing = 0;
    }
}

extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;
void snd_UnlockEventProcessing(void)
{
    gLockoutEventProcessing = 0;
}

void snd_PauseAllSoundEvents(void)
{
    gSEventsPaused = 1;
}

void snd_UnpauseAllSoundEvents(void)
{
    gSEventsPaused = 0;
}
