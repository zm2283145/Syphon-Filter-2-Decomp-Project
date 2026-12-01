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
