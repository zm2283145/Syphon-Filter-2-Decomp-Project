#include "sf/recovered.h"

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
