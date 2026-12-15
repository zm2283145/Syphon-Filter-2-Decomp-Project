#include "sf/recovered.h"

void InitStreamRequests(void)
{
    int32_t index;
    gTextureCache[0] = (SfAddress)(uintptr_t)sf2_texture_cache_base;
    gCurrentStreamReq = 0;
    gStreamReqListRun = 0;
    gStreamReqListPause = 0;
    for (index = 0; index < 30; ++index) {
        gStreamReqs[index].request.marker_1c = -1;
        gStreamReqs[index].index_20 = index;
    }
}

SfStreamRequestView *StreamRequest(SfAddress destination, uint32_t sector,
                                   uint32_t sectors, uint32_t kind,
                                   void (*done)(SfStreamRequestView *),
                                   uint32_t context)
{
    SfListNode *node = (SfListNode *)(uintptr_t)(gSystemState[0] == 0 ?
        gStreamReqListRun : gStreamReqListPause);
    SfListNode *last = 0;
    SfStreamRequestView *request;
    int32_t index;
    while (node) {
        SfStreamRequestView *existing =
            (SfStreamRequestView *)(uintptr_t)node->value;
        last = node;
        if (existing->destination == destination && existing->context == context)
            return 0;
        node = (SfListNode *)(uintptr_t)last->next;
    }
    request = 0;
    for (index = 0; index < 30; ++index) {
        if (gStreamReqs[index].request.marker_1c != 0) {
            request = &gStreamReqs[index].request;
            request->destination = destination;
            request->sector = sector;
            request->sectors = sectors;
            request->context = context;
            request->dispatch = (SfAddress)(uintptr_t)done;
            request->completion = 0;
            request->marker_1c = 0;
            request->kind = kind;
            break;
        }
    }
    if (gSystemState[0] == 0)
        EGSListAddToEnd(&gStreamReqListRun, last, (SfAddress)(uintptr_t)request);
    else
        EGSListAddToEnd(&gStreamReqListPause, last, (SfAddress)(uintptr_t)request);
    if (request->kind != 0)
        CheckStreamRequests(0);
    return request;
}

/* Run the client's callback before publishing the texture-cache name.
 * The callback can change the context, so read it again afterwards. */
void DataStreamCallback(SfStreamRequestView *request)
{
    enum { TEXTURE_TAG = 0xff };
    uint32_t context;
    if (request->completion != 0)
        ((void (*)(uint32_t))(uintptr_t)request->completion)(request->context);
    context = request->context;
    if ((context >> 24) == TEXTURE_TAG)
        tcOverlay = (uint8_t)context;
}

SfStreamRequestView *DataStream(SfAddress destination, uint32_t sector,
                                uint32_t sectors, uint32_t context,
                                SfAddress completion)
{
    SfStreamRequestView *request;
    request = StreamRequest(destination, sector, sectors, 0,
                            DataStreamCallback, context);
    request->completion = completion;
    return request;
}

/* The CD transfers whole sectors. The final sector must fit too. */
int32_t StreamOverlay(const char *name, SfAddress destination, uint32_t capacity,
                      uint32_t context, SfAddress completion)
{
    SfCdFileInfo entry;
    enum { SECTOR_SHIFT = 11, SECTOR_BYTES = 1 << SECTOR_SHIFT };
    uint32_t transferBytes;

    if (EGSFileSearchCD(&entry, name) == 0)
        return 0;
    transferBytes = entry.size;
    transferBytes = ((transferBytes + SECTOR_BYTES - 1u) >> SECTOR_SHIFT) << SECTOR_SHIFT;
    if (capacity < transferBytes)
        return 0;
    DataStream(destination, (uint32_t)CdPosToInt(entry.location.byte),
               transferBytes / SECTOR_BYTES, context, completion);
    return 1;
}

int32_t StreamLock(void)
{
    if (!gTerrainStreamPause) {
        if (!(gSystemState[0] == 0 ?
              gStreamReqListRun : gStreamReqListPause)) {
            PauseTerrainStream();
            return 1;
        }
    }
    return 0;
}

void StreamSynchronous(void)
{
    while (gSystemState[0] == 0 ? gStreamReqListRun : gStreamReqListPause) {
        CheckStreamRequests(0);
        CheckStreamRequests(0);
    }
}

int32_t OpenHogForStreaming(const char *name, SfHogSectorHeaderView *header)
{
    SfCdFileInfo entry;
    register int32_t status __asm__("$2");
    if (EGSFileSearchCD(&entry, name) != 0) {
        gHogHeader = (SfAddress)(uintptr_t)header;
        gHogPos = (uint32_t)CdPosToInt((const uint8_t *)&entry);
        status = 0;
    } else
        status = 5;
    __asm__("" : "=r"(status) : "0"(status));
    return status;
}

int32_t StreamHogBlock(const char *name, SfAddress destination, uint32_t capacity,
                       uint32_t context, SfAddress completion)
{
    uint32_t offset;
    uint32_t size;
    if ((uint8_t)EGSHogGetBlockInfoFromHeader(
            (SfHogSectorHeaderView *)(uintptr_t)gHogHeader,
            name, &offset, &size) == 0)
        return 5;
    if (context == 0xcd00cd00u)
        size = capacity;
    else if (capacity < size)
        return 31;
    DataStream(destination, gHogPos + (offset >> 11), size >> 11,
               context, completion);
    return 0;
}

void FlushStreamReqList(SfAddress *list)
{
    SfListNode *node = (SfListNode *)(uintptr_t)*list;
    while (node) {
        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
        SfStreamRequestView *request =
            (SfStreamRequestView *)(uintptr_t)node->value;
        EGSListRemove(list, node);
        request->marker_1c = -1;
        node = next;
    }
}

void FlushAllStreamRequests(void)
{
    CdControlF(9, 0);
    FlushStreamReqList(gSystemState[0] == 0 ?
                      &gStreamReqListRun : &gStreamReqListPause);
    gCurrentStreamReq = 0;
    gTerrainStreamPause = 0;
}

void iStopCD(void)
{
    uint8_t parameter = 0;
    CdControlB(14, &parameter, cdResult);
    CdControlB(8, &parameter, cdResult);
    CdSync(0, cdResult);
}

/* SwapCancel: SYPHON.MAP name (gInterface, gSystemState from the same map); ported from SF3 main-b. gcc-2.7.2-psx. */
void SwapCancel(void)
{
    typedef struct SfInterfaceView {
        int32_t word_00[4];
        int32_t swap_window_10;
    } SfInterfaceView;
    extern SfInterfaceView gInterface;
    extern int32_t sf_system_state __asm__("gSystemState");
    TextRemoveWindowNow(gInterface.swap_window_10);
    gInterface.swap_window_10 = -1;
    if (sf_system_state == 13)
        SysStatePop();
}

/* SwapExec (SYPHON.MAP name by position: SwapCancel, SwapExec, SwapStart). Polls the CD shell during a disc swap: lid-
 * open / insert-disc messages (gStringTable[30]/[31]), CdControl standby, then on a data disc CdSearchFile of the swap
 * disc's key file (gCdKeyFile[disc]); on success records gCurrentDisc, clears gMovieCount, FileCloseFog and
 * SwapCancel, else iStopCD. While started it shows gStringTable[28 + disc] (or the 'error' string, authored name
 * mSwapErrorText) in the swap window. Adapted from the SF3 main-b source. */
void SwapExec(void)
{
    typedef struct SfSwapState {
        uint8_t disc : 1;
        uint8_t busy : 1;
        uint8_t started : 1;
        uint8_t opened : 1;
    } SfSwapState;
    typedef struct SfInterfaceView {
        int32_t word_00[4];
        int32_t swap_window_10;
    } SfInterfaceView;
    extern SfSwapState mSwapState;
    extern int8_t gCurrentDisc;
    extern uint8_t gMovieCount;
    extern SfInterfaceView gInterface;
    extern char *gStringTable[];
    extern char *gCdKeyFile[];
    extern char mSwapErrorText[8];
    extern int32_t CdGetDiskType(void);
    extern void SwapCancel(void);
    extern void FileCloseFog(void);
    extern void TextAddString(int32_t window, char *text, int32_t time, int32_t flags);
    SfCdLocation param[2];
    SfCdFileInfo file;
    uint8_t status;
    int32_t opened;

    param[0].byte[0] = 0;
    if (CdSync(1, 0) != 2) {
        return;
    }
    CdControl(1, param, cdResult);
    status = cdResult[0];
    opened = status & 0x10;
    if (opened) {
        if (!mSwapState.opened) {
            mSwapState.busy = 0;
            mSwapState.opened = 1;
            gCurrentDisc = -1;
        }
    } else {
        if (!(status & 2) && !mSwapState.busy) {
            CdControl(7, param, 0);
        }
        if (mSwapState.opened) {
            mSwapState.opened = 0;
            TextAddString(gInterface.swap_window_10, gStringTable[30], 160, 0);
        }
    }
    if (!mSwapState.busy && !opened && (status & 2)) {
        if (CdGetDiskType() == 2 && CdSearchFile(&file, gCdKeyFile[mSwapState.disc])) {
            if (gCurrentDisc != mSwapState.disc) {
                gCurrentDisc = mSwapState.disc;
                gMovieCount = 0;
                FileCloseFog();
            }
            SwapCancel();
        } else {
            int32_t w = gInterface.swap_window_10;
            if (!mSwapState.started) {
                TextAddString(w, gStringTable[31], 80, 0);
            }
            mSwapState.busy = 1;
            iStopCD();
        }
    }
    if (mSwapState.started && (opened || mSwapState.busy)) {
        char *text;
        int32_t cur;
        int32_t window;
        switch (mSwapState.disc) {
        case 0:
            text = gStringTable[28];
            break;
        case 1:
            text = gStringTable[29];
            break;
        default:
            text = mSwapErrorText;
            break;
        }
        cur = gInterface.swap_window_10;
        if (cur == -1) {
            window = TextAddWindow(-140, -6, 280, 25);
            gInterface.swap_window_10 = window;
        } else {
            window = cur;
        }
        TextSetWindowJustification(window, 0);
        TextAddString(window, text, -1, 0);
        mSwapState.started = 0;
    }
}

/* SwapStart (SYPHON.MAP name by position, between SwapExec and CheckStreamRequests; port of SF3 main-b). Asks the CD
 * drive (CdSync / CdlNop status) whether the shell was opened and compares the requested disc with the current one;
 * when a swap is needed it records the disc in mSwapState and optionally pushes system state 13. mSwapState, gCurrentDisc
 * and cdResult are SF2 MAP names (the prototype body opened a text window instead). */
int32_t SwapStart(int32_t disc, int32_t push)
{
    extern SfSwapState mSwapState;
    extern int8_t gCurrentDisc;
    SfCdLocation param;
    int32_t changed = 0;
    int32_t opened = 0;

    param.byte[0] = 0;
    if (CdSync(0, 0) == 5) {
        changed = 1;
        opened = 1;
    }
    CdControl(1, &param, cdResult);
    if (cdResult[0] & 0x10) {
        changed = 1;
        opened = 1;
    }
    if (gCurrentDisc != disc) {
        changed = 1;
    }
    if (changed || push) {
        mSwapState.disc = disc;
        mSwapState.busy = 0;
        mSwapState.started = 1;
        if (opened) {
            gCurrentDisc = -1;
            mSwapState.opened = 1;
        } else {
            mSwapState.opened = 0;
        }
        if (push) {
            SysStatePush(13);
        }
    }
    return changed;
}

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

void PauseTerrainStream(void)
{
    SfAddress current = gCurrentStreamReq;
    if (!gTerrainStreamPause && current != 0xcacacacau) {
        if (current) {
            do {
                CheckStreamRequests(1);
            } while (gCurrentStreamReq == current);
        }
        gTerrainStreamPause = 1;
    }
}

void UnpauseTerrainStream(void)
{
    gTerrainStreamPause = 0;
    __asm__ volatile ("" : : : "memory");
    cdError[0] = 0;
    __asm__ volatile ("" : : : "memory");
}

void FlushStreamRequests(uint32_t context)
{
    SfListNode *node = (SfListNode *)(uintptr_t)(gSystemState[0] == 0 ?
        gStreamReqListRun : gStreamReqListPause);
    SfListNode *current = (SfListNode *)(uintptr_t)gCurrentStreamReq;
    if (current) {
        SfStreamRequestView *request =
            (SfStreamRequestView *)(uintptr_t)current->value;
        if (request->context == context && request->dispatch !=
            (SfAddress)(uintptr_t)sf2_ack_vram_identity) {
            request->dispatch = (SfAddress)(uintptr_t)FlushedStreamCallback;
            request->marker_1c = -1;
            gCurrentStreamReq = 0;
        }
    }
    while (node) {
        SfStreamRequestView *request =
            (SfStreamRequestView *)(uintptr_t)node->value;
        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
        if (request->context == context) {
            EGSListRemove(gSystemState[0] == 0 ?
                          &gStreamReqListRun : &gStreamReqListPause, node);
            request->marker_1c = -1;
        }
        node = next;
    }
}
