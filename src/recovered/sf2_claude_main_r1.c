#include "sf/recovered.h"

/* Claude MAIN matcher round 1: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* ServiceCallbacks: root-counter interrupt service: advances the device tick; when a protected call (EGSDeviceProtectedCall) overruns its tick budget it runs the timeout callback once and redirects the interrupted thread (TCB at 0x110: +136 EPC, +132 saved word) to EGSDeviceProtectReturn; counts clock ticks while enabled; then runs the periodic counter callbacks whose countdown reaches 1. Ported from the SF3 decomp (service_callbacks.c) with SF2 gp globals; the empty memory barrier keeps retail's order (both callback fields read before the countdown reload) and emits no instructions */
void ServiceCallbacks(void)
{
    extern uint32_t D_8011EDF4;
    extern uint32_t D_8011EE04;
    extern uint32_t D_8011EE0C;
    extern SfAddress D_8011EE10;
    extern uint8_t D_8011EE16;
    extern uint8_t D_8011EDC4;
    extern uint32_t sf2_clock_counter_word;
    extern void EGSDeviceProtectReturn(void);
    typedef struct SfCounterCallback {
        void (*fn)(struct SfCounterCallback *self);
        uint32_t period;
        uint32_t countdown;
        struct SfCounterCallback *next;
    } SfCounterCallback;
    uint8_t *tcb = *(uint8_t **)0x110;
    SfCounterCallback *cb;
    SfCounterCallback *next;
    uint32_t ra;
    void (*fn)(SfCounterCallback *);

    D_8011EDF4++;
    if (D_8011EE04 != 0 && D_8011EE16 == 0 && D_8011EE04 + 1 < D_8011EDF4) {
        if (D_8011EE10 != 0)
            ((void (*)(void))D_8011EE10)();
        ra = D_8011EE0C;
        D_8011EE16 = 1;
        *(SfAddress *)(tcb + 136) = (SfAddress)EGSDeviceProtectReturn;
        *(uint32_t *)(tcb + 132) = ra;
    }
    if (D_8011EDC4 == 1)
        sf2_clock_counter_word++;
    cb = (SfCounterCallback *)gCounterCallbackList;
    if (cb != 0 && gIsCounterCallbackCodeInProgress != 1) {
        gIsCounterCallbackCodeInProgress = 1;
        do {
            next = cb->next;
            if (cb->countdown == 1) {
                uint32_t period = cb->period;
                fn = cb->fn;
#ifdef SF_PS1_MATCHING
                __asm__("" ::: "memory");
#endif
                cb->countdown = period;
                fn(cb);
            } else {
                cb->countdown--;
            }
            cb = next;
        } while (cb != 0);
        gIsCounterCallbackCodeInProgress = 0;
    }
}

/* EGSFileStreamPause: stops a running stream: removes the stream-ready and end-of-stream counter callbacks, clears the streaming flag, runs and clears the end-of-stream callback, then sends CdlPause (mode 1) or CdlSetmode (up to 10 tries); on success copies three bytes of the local CD block into the stream file record (+12..+14) and forgets the stream, on failure reports error 37. Ported from the SF3 decomp (egs_file_stream_pause.c) with SF2 globals and the recovered.h prototype */
int32_t EGSFileStreamPause(int32_t mode)
{
    extern void (*gEndOfStreamCallback)(void);
    extern int32_t D_8011EE58;
    extern int32_t gCheckStreamReadyCallbackID;
    extern int EGSDeviceCounterUnsetPeriodicCallback(int32_t id);
    uint8_t loc[8];
    uint8_t param[8];
    int ok = 0;
    int i;
    uint8_t cmd;
    uint8_t *arg;

    param[0] = 0x80;
    if (!gIsStreamingFlag)
        return 0;
    if (gCheckStreamReadyCallbackID)
        EGSDeviceCounterUnsetPeriodicCallback(gCheckStreamReadyCallbackID);
    gCheckStreamReadyCallbackID = 0;
    if (D_8011EE58)
        EGSDeviceCounterUnsetPeriodicCallback(D_8011EE58);
    D_8011EE58 = 0;
    if (!gIsStreamingFlag)
        return 0;
    gIsStreamingFlag = 0;
    if (gEndOfStreamCallback)
        gEndOfStreamCallback();
    gEndOfStreamCallback = 0;
    i = 0;
    while (ok == 0) {
        if (++i > 10)
            break;
        if ((uint8_t)mode == 1) {
            cmd = 9;
            arg = 0;
        } else {
            cmd = 14;
            arg = param;
        }
        ok = CdControl(cmd, (const SfCdLocation *)arg, 0);
    }
    if (!ok) {
        fileCallErrorCallback(37);
        return 37;
    }
    ((uint8_t *)gStreamFilePointer)[12] = loc[0];
    ((uint8_t *)gStreamFilePointer)[13] = loc[1];
    ((uint8_t *)gStreamFilePointer)[14] = loc[2];
    gStreamFilePointer = 0;
    return 0;
}

/* WeaponGetNextID: walks the mWeaponNext successor table from id until an owned weapon bit is set (bit array at info+60, unaligned base folded into the index), the search returns to the start id, or the current weapon (info+204) is reached. Ported from the SF3 decomp (weapon_get_next_id.c) with SF2's 204-byte current-weapon offset */
int WeaponGetNextID(uint8_t *gobj, int id)
{
    extern uint8_t mWeaponNext[];
    uint8_t *info = *(uint8_t **)(gobj + 32);
    int start = id;

    if ((int32_t)WeaponNumAvailable(gobj) > 0) {
        int current;
        id = mWeaponNext[id];
        current = *(int32_t *)(info + 204);
        if (id != current) {
            uint32_t *bits = (uint32_t *)(*(uint8_t **)(gobj + 32) + 60);
            uintptr_t alignMask = ~(uintptr_t)3;
            uint32_t lowBit = 1;
            int stop = current;

            do {
                uint32_t *bits_ = bits;
                int32_t index_ = id;
                uint32_t tag_ = (uintptr_t)bits_ & 3;
                int32_t word_;
                uint32_t mask_;
                if (tag_) {
                    index_ += tag_ << 3;
                    bits_ = (uint32_t *)((uintptr_t)bits_ & alignMask);
                }
                word_ = index_ >> 5;
                mask_ = lowBit << (index_ & 0x1f);
                if ((bits_[word_] & mask_) != 0)
                    break;
                if (id == start)
                    break;
                id = mWeaponNext[id];
            } while (id != stop);
        }
    }
    return id;
}
