#include "sf/recovered.h"

void snd_InitVoiceAllocator(void)
{
    extern uint8_t gChannelStatus[];
    extern uint32_t gNeedsAllocator, gVoiceAllocationBlocked, gTickAttentionNeeded;
    extern uint32_t gAwaitingKeyOn, gAwaitingKeyOff;
    extern uint32_t gKeyedOnVoices, gKeyedOffVoices, gReverbVoices;
    int32_t voice;
    gNeedsAllocator = 0;
    gVoiceAllocationBlocked = 0;
    gTickAttentionNeeded = 0;
    for (voice = 23; voice >= 0; --voice)
        *(uint32_t *)(gChannelStatus + voice * 72) = 0;
    gAwaitingKeyOn = 0;
    gAwaitingKeyOff = 0;
    gKeyedOnVoices = 0;
    gKeyedOffVoices = 0;
    gReverbVoices = 0;
}

/* 989 Studios sound driver (989snd), voice allocator. Names from SYPHON.MAP. */
int32_t snd_LockVoiceAllocator(int32_t needs)
{
    extern uint32_t gVoiceAllocatorInUse;
    extern SfAddress gNeedsAllocator;
    if (gVoiceAllocatorInUse) {
        if (needs)
            gNeedsAllocator = needs;
        return 0;
    }
    gVoiceAllocatorInUse = 1;
    return 1;
}

void snd_UnlockVoiceAllocator(void)
{
    extern uint32_t gVoiceAllocatorInUse;
    extern SfAddress gNeedsAllocator;
    extern uint32_t gTickAttentionNeeded;
    void snd_SoundTickHandler(void);
    SfAddress needs = gNeedsAllocator;
    gVoiceAllocatorInUse = 0;
    if (needs) {
        gNeedsAllocator = 0;
        ((void (*)(void))(uintptr_t)needs)();
    }
    if (gTickAttentionNeeded) {
        snd_SoundTickHandler();
        gTickAttentionNeeded = 0;
    }
}

/* snd_StartVoiceAllocation: 989snd voice allocator: the first free voice of gChannelStatus (24 records of 72 bytes) is taken; otherwise the lowest-priority voice (oldest tick on ties) is stolen when the new priority is at least its priority and it is not locked (127), calling its owner proc with event 1. The voice is marked 2, stamped with snd_GetTick() and given priority, owner and owner proc; returns the voice or -1. The free-voice path is a goto target after the steal path (retail block order). Fresh C */
int32_t snd_StartVoiceAllocation(int32_t priority, uint32_t owner, SfAddress proc)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint32_t tick_04;
        uint8_t opaque_08[0x20];
        int32_t priority_28;
        uint8_t opaque_2c[0x14];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 alloc_channels[] __asm__("gChannelStatus");
    extern uint32_t snd_GetTick(void);
    int32_t voice;
    int32_t best;

    for (voice = 0; voice < 24; voice++) {
        if (alloc_channels[voice].status_00 == 0)
            goto found;
    }
    best = 0;
    for (voice = 1; voice < 24; voice++) {
        if (alloc_channels[voice].priority_28 < alloc_channels[best].priority_28 ||
            (alloc_channels[voice].priority_28 == alloc_channels[best].priority_28 &&
             alloc_channels[voice].tick_04 < alloc_channels[best].tick_04))
            best = voice;
    }
    if (priority < alloc_channels[best].priority_28 || alloc_channels[best].priority_28 == 127)
        return -1;
    if (alloc_channels[best].owner_proc_44)
        ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)alloc_channels[best].owner_proc_44)(best, alloc_channels[best].owner_40, 1);
    alloc_channels[best].status_00 = 2;
    alloc_channels[best].tick_04 = snd_GetTick();
    alloc_channels[best].priority_28 = priority;
    alloc_channels[best].owner_40 = owner;
    alloc_channels[best].owner_proc_44 = proc;
    return best;
found:
    alloc_channels[voice].status_00 = 2;
    alloc_channels[voice].tick_04 = snd_GetTick();
    alloc_channels[voice].priority_28 = priority;
    alloc_channels[voice].owner_40 = owner;
    alloc_channels[voice].owner_proc_44 = proc;
    return voice;
}

void snd_FinishVoiceAllocation(int32_t voice, uint8_t *info, int32_t key_on)
{
    typedef struct SfVoiceInfo52 {
        int16_t left_00;
        int16_t right_02;
        int16_t pan_04;
        uint8_t opaque_06[6];
        uint16_t note_0c;
        uint16_t fine_0e;
        uint32_t addr_10;
        uint32_t flags_14;
        uint16_t adsr1_18;
        uint16_t adsr2_1a;
        uint8_t opaque_1c[4];
        uint32_t owner_20;
        int32_t group_24;
        uint8_t opaque_28[12];
    } SfVoiceInfo52;
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint32_t tick_04;
        uint32_t owner_08;
        SfVoiceInfo52 info_0c;
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    typedef struct SfSpuVoiceAttr {
        uint32_t voice;
        uint32_t mask;
        int16_t volume_left;
        int16_t volume_right;
        int16_t volmode_left;
        int16_t volmode_right;
        int16_t volumex_left;
        int16_t volumex_right;
        uint16_t pitch;
        uint16_t note;
        uint16_t sample_note;
        int16_t envx;
        uint32_t addr;
        uint32_t loop_addr;
        int32_t a_mode;
        int32_t s_mode;
        int32_t r_mode;
        uint16_t ar;
        uint16_t dr;
        uint16_t sr;
        uint16_t rr;
        uint16_t sl;
        uint16_t adsr1;
        uint16_t adsr2;
    } SfSpuVoiceAttr;
    extern SfChannelStatus72 finish_channels[] __asm__("gChannelStatus");
    extern uint32_t gReverbVoices;
    extern uint32_t gAwaitingKeyOn;
    uint32_t snd_GetTick(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceAttr(SfSpuVoiceAttr *attr);
    SfSpuVoiceAttr attr;
    uint32_t mask;
    finish_channels[voice].status_00 = 1;
    finish_channels[voice].tick_04 = snd_GetTick();
    finish_channels[voice].owner_08 = ((SfVoiceInfo52 *)info)->owner_20;
    finish_channels[voice].info_0c = *(SfVoiceInfo52 *)info;
    if (((SfVoiceInfo52 *)info)->pan_04 < 17) {
        mask = 1 << voice;
        attr.voice = mask;
        attr.mask = 0x600ef;
        attr.volume_left = snd_AdjustVolToGroup(finish_channels[voice].info_0c.left_00, finish_channels[voice].info_0c.group_24);
        attr.volume_right = snd_AdjustVolToGroup(finish_channels[voice].info_0c.right_02, finish_channels[voice].info_0c.group_24);
        attr.volmode_left = 0;
        attr.volmode_right = 0;
        attr.note = finish_channels[voice].info_0c.note_0c;
        attr.sample_note = finish_channels[voice].info_0c.fine_0e;
        attr.addr = finish_channels[voice].info_0c.addr_10;
        attr.adsr1 = finish_channels[voice].info_0c.adsr1_18;
        attr.adsr2 = finish_channels[voice].info_0c.adsr2_1a;
        SpuSetVoiceAttr(&attr);
        if (finish_channels[voice].info_0c.flags_14 & 1)
            gReverbVoices |= mask;
        else
            gReverbVoices &= ~mask;
        if (key_on)
            gAwaitingKeyOn |= 1 << voice;
    }
}

void snd_StartPendingVoices(void)
{
    extern uint32_t gAwaitingKeyOn;
    extern uint32_t gReverbVoices;
    extern uint32_t gKeyedOnVoices;
    extern uint32_t gKeyedOffVoices;
    extern uint32_t gAwaitingReverbChange;
    extern int16_t gReverbDepthL;
    extern int16_t gReverbDepthR;
    void SpuSetKey(int32_t on, uint32_t voices);
    void SpuSetReverbVoice(int32_t on, uint32_t voices);
    void SpuSetReverbModeDepth(int16_t left, int16_t right);
    uint32_t voices;
    if (gAwaitingKeyOn) {
        SpuSetReverbVoice(8, gReverbVoices);
        SpuSetKey(1, gAwaitingKeyOn);
        voices = gAwaitingKeyOn;
        gAwaitingKeyOn = 0;
        gKeyedOffVoices &= ~voices;
        gKeyedOnVoices |= voices;
        if (gAwaitingReverbChange) {
            SpuSetReverbModeDepth(gReverbDepthL, gReverbDepthR);
            gAwaitingReverbChange = 0;
        }
    }
}

void snd_StopPendingVoices(void)
{
    extern uint32_t gAwaitingKeyOff;
    extern uint32_t gKeyedOnVoices;
    extern uint32_t gKeyedOffVoices;
    void SpuSetKey(int32_t on, uint32_t voices);
    uint32_t voices;
    if (gAwaitingKeyOff) {
        SpuSetKey(0, gAwaitingKeyOff);
        voices = gAwaitingKeyOff;
        gAwaitingKeyOff = 0;
        gKeyedOnVoices &= ~voices;
        gKeyedOffVoices |= voices;
    }
}

void snd_StopAndFreeVoice(int32_t voice)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x3c];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 gChannelStatus[];
    void SpuSetKey(int32_t on, uint32_t voices);
    SpuSetKey(0, 1 << voice);
    gChannelStatus[voice].status_00 = 0;
    if (gChannelStatus[voice].owner_proc_44)
        ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)gChannelStatus[voice].owner_proc_44)(voice, gChannelStatus[voice].owner_40, 4);
}

/* 989 Studios sound driver (989snd), voice completion. Names from SYPHON.MAP. */
void snd_VoiceIsDone(int32_t voice)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x24];
        uint32_t word_28;
        uint8_t opaque_2c[0x14];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 gChannelStatus[];
    extern uint32_t gKeyedOffVoices;
    if (gChannelStatus[voice].word_28 != 127)
        gChannelStatus[voice].status_00 = 0;
    if (gChannelStatus[voice].owner_proc_44)
        ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)gChannelStatus[voice].owner_proc_44)(voice, gChannelStatus[voice].owner_40, 2);
    gKeyedOffVoices &= ~(1 << voice);
}

void snd_CheckStop(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint32_t word_04;
        int32_t countdown_08;
        uint8_t opaque_0c[0x34];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 channels[] __asm__("gChannelStatus");
    extern uint32_t gAwaitingKeyOff;
    uint32_t stopped = 0;
    int32_t voice;
    for (voice = 0; voice < 24; voice++) {
        if (channels[voice].status_00 == 1 && channels[voice].countdown_08) {
            if (--channels[voice].countdown_08 == 0) {
                stopped |= 1 << voice;
                if (channels[voice].owner_proc_44)
                    ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)channels[voice].owner_proc_44)(voice, channels[voice].owner_40, 3);
            }
        }
    }
    gAwaitingKeyOff |= stopped;
}

void snd_KeyOffVoice(int32_t voice)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x3c];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    /* gChannelStatus through a per-function view type */
    extern SfChannelStatus72 key_off_channels[] __asm__("gChannelStatus");
    extern uint32_t gAwaitingKeyOn;
    extern uint32_t gAwaitingKeyOff;
    uint32_t mask;
    if (key_off_channels[voice].status_00 == 1) {
        if (key_off_channels[voice].owner_proc_44)
            ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)key_off_channels[voice].owner_proc_44)(voice, key_off_channels[voice].owner_40, 3);
    }
    mask = 1 << voice;
    if (gAwaitingKeyOn & mask)
        gAwaitingKeyOn &= ~mask;
    gAwaitingKeyOff |= mask;
}

void snd_KeyOffVoices(uint32_t voices)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x3c];
        uint32_t owner_40;
        SfAddress owner_proc_44;
    } SfChannelStatus72;
    extern SfChannelStatus72 key_off_channels[] __asm__("gChannelStatus");
    extern uint32_t gAwaitingKeyOn;
    extern uint32_t gAwaitingKeyOff;
    uint32_t mask;
    int32_t voice;
    for (voice = 0; voice < 24; voice++) {
        mask = 1 << voice;
        if ((voices & mask) && key_off_channels[voice].status_00 == 1) {
            if (key_off_channels[voice].owner_proc_44)
                ((void (*)(int32_t, uint32_t, int32_t))(uintptr_t)key_off_channels[voice].owner_proc_44)(voice, key_off_channels[voice].owner_40, 3);
            if (gAwaitingKeyOn & mask)
                gAwaitingKeyOn &= ~mask;
        }
    }
    gAwaitingKeyOff |= voices;
}

SfAddress snd_GetVoiceStatusPtr(uint32_t voice)
{
    extern uint8_t gChannelStatus[];
    return (SfAddress)(uintptr_t)gChannelStatus + voice * 72u;
}

void snd_PauseAllSound(void)
{
    extern SfAddress g_sndproc_PauseAllMIDIStreams;
    void snd_PauseAllMIDIVoices(void);
    void snd_PauseAllSFX(void);
    if (g_sndproc_PauseAllMIDIStreams)
        ((void (*)(void))(uintptr_t)g_sndproc_PauseAllMIDIStreams)();
    snd_PauseAllMIDIVoices();
    snd_PauseAllSFX();
}

void snd_UnpauseAllSound(void)
{
    extern SfAddress g_sndproc_UnpauseAllMIDIStreams;
    void snd_UnpauseAllMIDIVoices(void);
    void snd_UnpauseAllSFX(void);
    if (g_sndproc_UnpauseAllMIDIStreams)
        ((void (*)(void))(uintptr_t)g_sndproc_UnpauseAllMIDIStreams)();
    snd_UnpauseAllMIDIVoices();
    snd_UnpauseAllSFX();
}

void snd_PauseAllSFX(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x0c];
        int16_t half_10;
        uint8_t opaque_12[0x0e];
        uint32_t flags_20;
        uint8_t opaque_24[0x24];
    } SfChannelStatus72;
    extern SfChannelStatus72 sfx_pause_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_PauseAllSoundEvents();
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if (sfx_pause_channels[voice].status_00 == 1 && sfx_pause_channels[voice].half_10 >= 16) {
            SpuSetVoiceVolume(voice, 0, 0);
            sfx_pause_channels[voice].flags_20 |= 2;
        }
    }
    snd_UnlockVoiceAllocator();
}

void snd_UnpauseAllSFX(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x08];
        int16_t left_0c;
        int16_t right_0e;
        int16_t half_10;
        uint8_t opaque_12[0x0e];
        uint32_t flags_20;
        uint8_t opaque_24[0x0c];
        int32_t group_30;
        uint8_t opaque_34[0x14];
    } SfChannelStatus72;
    extern SfChannelStatus72 snd_unpauseallsfx_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if ((snd_unpauseallsfx_channels[voice].flags_20 & 2) && snd_unpauseallsfx_channels[voice].half_10 >= 16) {
            SpuSetVoiceVolume(voice,
                snd_AdjustVolToGroup(snd_unpauseallsfx_channels[voice].left_0c, snd_unpauseallsfx_channels[voice].group_30),
                snd_AdjustVolToGroup(snd_unpauseallsfx_channels[voice].right_0e, snd_unpauseallsfx_channels[voice].group_30));
            snd_unpauseallsfx_channels[voice].flags_20 &= ~2;
        }
    }
    snd_UnlockVoiceAllocator();
    snd_UnpauseAllSoundEvents();
}

void snd_PauseAllMIDIVoices(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x0c];
        int16_t half_10;
        uint8_t opaque_12[0x0e];
        uint32_t flags_20;
        uint8_t opaque_24[0x24];
    } SfChannelStatus72;
    extern SfChannelStatus72 pause_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if (pause_channels[voice].status_00 == 1 && pause_channels[voice].half_10 < 16) {
            SpuSetVoiceVolume(voice, 0, 0);
            pause_channels[voice].flags_20 |= 2;
        }
    }
    snd_UnlockVoiceAllocator();
}

void snd_UnpauseAllMIDIVoices(void)
{
    typedef struct SfChannelStatus72 {
        uint32_t status_00;
        uint8_t opaque_04[0x08];
        int16_t left_0c;
        int16_t right_0e;
        int16_t half_10;
        uint8_t opaque_12[0x0e];
        uint32_t flags_20;
        uint8_t opaque_24[0x0c];
        int32_t group_30;
        uint8_t opaque_34[0x14];
    } SfChannelStatus72;
    extern SfChannelStatus72 snd_unpauseallmidivoices_channels[] __asm__("gChannelStatus");
    int32_t snd_LockVoiceAllocator(int32_t needs);
    void snd_UnlockVoiceAllocator(void);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetVoiceVolume(int32_t voice, int16_t left, int16_t right);
    int32_t voice;
    snd_LockVoiceAllocator(0);
    for (voice = 0; voice < 24; voice++) {
        if ((snd_unpauseallmidivoices_channels[voice].flags_20 & 2) && snd_unpauseallmidivoices_channels[voice].half_10 < 16) {
            SpuSetVoiceVolume(voice,
                snd_AdjustVolToGroup(snd_unpauseallmidivoices_channels[voice].left_0c, snd_unpauseallmidivoices_channels[voice].group_30),
                snd_AdjustVolToGroup(snd_unpauseallmidivoices_channels[voice].right_0e, snd_unpauseallmidivoices_channels[voice].group_30));
            snd_unpauseallmidivoices_channels[voice].flags_20 &= ~2;
        }
    }
    snd_UnlockVoiceAllocator();
}

void snd_SetXAVolPan(int32_t volume, int32_t pan)
{
    extern int32_t gCurrentXAVolGroup;
    extern int32_t gCurrentXAVol;
    extern int32_t gCurrentXAPan;
    void snd_MakeVolumes(int32_t a, int32_t volume, int32_t pan, int32_t b, int32_t c,
                         int32_t d, int32_t e, int16_t *out);
    int16_t snd_AdjustVolToGroup(int16_t volume, int32_t group);
    void SpuSetCommonCDVolume(int16_t left, int16_t right);
    int16_t level[2];
    if (pan == -2)
        pan = gCurrentXAPan;
    if (volume == -2)
        volume = gCurrentXAVol;
    level[1] = 0;
    level[0] = 0;
    snd_MakeVolumes(127, volume, pan, 127, 0, 127, 0, level);
    level[0] = snd_AdjustVolToGroup(level[0], gCurrentXAVolGroup) * 2;
    level[1] = snd_AdjustVolToGroup(level[1], gCurrentXAVolGroup) * 2;
    SpuSetCommonCDVolume(level[0], level[1]);
    gCurrentXAVol = volume;
    gCurrentXAPan = pan;
}
