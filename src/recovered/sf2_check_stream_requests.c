#include "sf/recovered.h"

void CheckStreamRequests(int32_t mode)
{
    typedef struct {
        uint32_t first;
        int16_t second;
    } ErrorText;
    typedef struct {
        uint32_t first;
        int16_t second;
        int8_t last;
    } LongErrorText;
    extern uint32_t VSync(int32_t);
    extern void SwapStart(int32_t, int32_t);
    extern void SysStopXA(void);
    /* The stop-read command is zero-extended in the full O32 argument slot. */
    extern int32_t cdControlWord(uint32_t, const void *) __asm__("CdControlF");
    extern int8_t streamDisc;
    extern uint8_t streamSuppressErrors[];
    extern uint32_t streamSyncDeadline;
    extern uint32_t streamStartSector;
    extern int32_t streamPauseTicks, streamPreviousState;
    extern const char streamPauseFormat[8];
    extern const ErrorText streamBadPosition, streamBadSync;
    extern const LongErrorText streamStartError;
    extern uint32_t streamCdPosition;
    register int32_t state __asm__("$16");
    register int32_t active __asm__("$18");
    register int32_t requestMode __asm__("$21");
    register uint8_t *error __asm__("$19");
    register uint8_t *sameError __asm__("$20");
    uint8_t cdLocation[4];
    SfStreamRequestView *request;
    register int32_t previous __asm__("$2");

#define SYSTEM_STATE() \
    ({ int32_t n_; __asm__ volatile ("lw %0,gSystemState" : "=r"(n_) : : "memory"); n_; })
#define BIND1(v) __asm__ ("" : "=r"(v) : "0"(v))
    __asm__ ("lw %0,gSystemState" : "=r"(state));
    BIND1(state);
    previous = streamPreviousState;
    BIND1(previous);
    requestMode = mode;
    active = 1;
    __asm__ ("" : "=r"(requestMode), "=r"(active) : "0"(requestMode), "1"(active));
    if (state != previous) {
        register int32_t next __asm__("$2");
        CdControlF(9, 0);
        if (state == 0)
            FlushStreamReqList(&gStreamReqListPause);
        gCurrentStreamReq = 0;
        /* gTerrainStreamPause is at 0x5a8 relative to the pinned MAIN GP. */
        __asm__ volatile ("sb $0,0x5a8($gp)" : : : "memory");
        __asm__ volatile ("lw %0,gSystemState\n\tnop" : "=r"(next) : : "memory");
        BIND1(next);
        streamPreviousState = next;
    }

#define CURRENT_REQUEST ((SfStreamRequestView *)(uintptr_t)((SfListNode *)(uintptr_t)gCurrentStreamReq)->value)
#define SELECT_QUEUE (SYSTEM_STATE() == 0 ? &gStreamReqListRun : &gStreamReqListPause)
#define COPY_ERROR(destination, source) \
    do { register int32_t lo_ __asm__("$2") = (source).first; \
         register int32_t hi_ __asm__("$3") = (source).second; \
         __asm__ ("" : "=r"(lo_), "=r"(hi_) : "0"(lo_), "1"(hi_)); \
         *(uint32_t *)(destination) = lo_; \
         __asm__ volatile ("sh %1,%0" : "=m"(*(uint16_t *)((destination) + 4)) : "r"(hi_)); } while (0)
    if (gCurrentStreamReq && !CURRENT_REQUEST) {
clear:
        gCurrentStreamReq = 0;
        return;
    }
    {
        int32_t paused;
        __asm__ volatile ("lbu %0,0x5a8($gp)" : "=r"(paused) : : "memory");
        if (!paused)
            goto unpaused;
        if (SYSTEM_STATE() == 0) {
            if (!gStreamReqListRun)
                return;
            __asm__ volatile ("" : : : "memory");
        } else if (!gStreamReqListPause)
            return;
        if (streamSuppressErrors[0])
            return;
        sprintf((char *)cdError, streamPauseFormat, (streamPauseTicks >> 3) + 1);
        if (++streamPauseTicks == 61) {
            SysStopXA();
            streamPauseTicks = 0;
        }
        return;
    }
swap:
    SwapStart(streamDisc, 1);
    goto clear;
past_end:
    COPY_ERROR(sameError, streamBadPosition);
    SysStopXA();
    goto clear;
start_watchdog:
    {
        register int32_t lo __asm__("$2");
        register int32_t hi __asm__("$3");
        register int32_t last __asm__("$4");
        register uint32_t deadline __asm__("$2") = VSync(-1) + 120;
        BIND1(deadline);
        streamSyncDeadline = deadline;
        __asm__ volatile ("" : : : "memory");
        lo = streamStartError.first;
        hi = streamStartError.second;
        last = streamStartError.last;
        __asm__ ("" : "=r"(lo), "=r"(hi), "=r"(last)
                  : "0"(lo), "1"(hi), "2"(last));
        *(uint32_t *)error = lo;
        *(uint16_t *)(error + 4) = hi;
        __asm__ volatile ("sb %1,%0" : "=m"(error[6]) : "r"(last));
    }
    return;

unpaused:
    streamPauseTicks = 0;
    if (!(uint8_t)active)
        return;
    error = cdError;
    sameError = error;
    do {
        if (gCurrentStreamReq) {
            register int32_t readStatus __asm__("$17") = CdReadSync(1, cdResult);
            register uint32_t position __asm__("$2");
            register uint32_t flags __asm__("$3");
            position = CdPosToInt(CdLastPos());
            flags = cdResult[0];
            __asm__ ("" : "=r"(position), "=r"(flags), "=r"(readStatus)
                      : "0"(position), "1"(flags), "2"(readStatus));
            streamCdPosition = position;
            __asm__ volatile ("" : : : "memory");
            if (flags & 16)
                goto swap;
            request = CURRENT_REQUEST;
            if (!request)
                goto clear;
            if (readStatus == 0) {
                register uint32_t sector __asm__("$3");
                register uint32_t cdPosition __asm__("$2");
                register int32_t stopRead __asm__("$4") = 9;
                __asm__ ("" : "=r"(stopRead) : "0"(stopRead) : "$17");
                sameError[0] = 0;
                cdControlWord(stopRead, 0);
                sector = request->sector;
                BIND1(sector);
                cdPosition = streamCdPosition;
                BIND1(cdPosition);
                if (cdPosition < sector)
                    goto past_end;
                if (sector == streamStartSector) {
                    if (request->dispatch)
                        ((void (*)(SfStreamRequestView *))(uintptr_t)request->dispatch)(request);
                    goto dispatch_complete;
                } else {
                    register int32_t clearedMarker __asm__("$2") = -1;
                    register SfAddress *removalQueue __asm__("$4") = &gStreamReqListPause;
                    register int32_t currentState __asm__("$3");
                    BIND1(clearedMarker);
                    BIND1(removalQueue);
                    request->kind = 0;
                    currentState = SYSTEM_STATE();
                    BIND1(currentState);
                    request->marker_1c = clearedMarker;
                    if (!currentState)
                        removalQueue = &gStreamReqListRun;
                    EGSListRemove(removalQueue, (SfListNode *)(uintptr_t)gCurrentStreamReq);
                    goto clear;
                }
dispatch_complete:
                {
                    EGSListRemove(SELECT_QUEUE, (SfListNode *)(uintptr_t)gCurrentStreamReq);
                    gCurrentStreamReq = 0;
                    request->marker_1c = -1;
                    request->kind = 0;
                }
            } else {
                if (readStatus < 0)
                    goto clear;
                if (request->kind)
                    continue;
                return;
            }
            if (gCurrentStreamReq && !CURRENT_REQUEST->kind)
                return;
        }
        if (SYSTEM_STATE() == 0) {
            if (gStreamReqListRun)
                goto start_next;
            return;
        } else if (!gStreamReqListPause)
            return;
start_next:
        if ((uint8_t)requestMode)
            return;
        {
            register int32_t syncStatus __asm__("$3") = CdSync(1, cdResult);
            BIND1(syncStatus);
            error[0] = 0;
            if (syncStatus == 0) {
                if (!streamSyncDeadline)
                    goto start_watchdog;
                if (VSync(-1) < streamSyncDeadline)
                    return;
                syncStatus = 5;
                BIND1(syncStatus);
            }
            if (syncStatus == 5) {
                COPY_ERROR(cdError, streamBadSync);
                CdControlF(9, 0);
            }
        }
        streamSyncDeadline = 0;
        if (!gCurrentStreamReq) {
            register SfAddress head __asm__("$2");
            if (SYSTEM_STATE() == 0)
                head = gStreamReqListRun;
            else
                head = gStreamReqListPause;
            __asm__ volatile ("nop" : : "r"(head));
            gCurrentStreamReq = head;
        }
        request = CURRENT_REQUEST;
        CdIntToPos(request->sector, cdLocation);
        CdControl(2, (const SfCdLocation *)cdLocation, 0);
        CdRead(request->sectors, (void *)(uintptr_t)request->destination, 128);
        {
            register uint32_t sector __asm__("$2") = request->sector;
            __asm__ volatile ("nop" : : "r"(sector));
            streamStartSector = sector;
        }
        if (!request->kind)
            active = 0;
    } while ((uint8_t)active);

#undef COPY_ERROR
#undef SELECT_QUEUE
#undef CURRENT_REQUEST
#undef BIND1
#undef SYSTEM_STATE
}
