#include "sf/recovered.h"

/* CASInit: SYPHON.MAP name (port of SF3's match). Allocates an object's CAS state (20 bytes) and CAS data (172 bytes,
 * numAnims animation slots, three blend channels at weight 255), clears the state bits and allocates the shared CAS
 * runtime buffer (mCASRtBuf) on first use. */
void CASInit(int id, SfAddress a1, SfAddress a2, int numAnims)
{
    typedef struct {
        uint8_t state;
        uint8_t numAnims;
        uint8_t pad2[2];
        SfAddress anims;
        int32_t current;
        int32_t weight[3];
        int32_t time[3];
        uint8_t pad36[72];
        int16_t flags108;
        uint8_t pad110[62];
    } CASData;
    typedef struct {
        uint8_t bits[12];
        uint8_t active;
        uint8_t visible;
        uint8_t pad14[2];
        CASData *data;
    } CASState;
    typedef struct {
        uint8_t count;
        uint8_t size;
        uint8_t pad[2];
        SfAddress buffer;
    } CASRtBuf;
    extern CASRtBuf mCASRtBuf_l[] __asm__("mCASRtBuf");
    extern void BFClear(void *bits, int first, int count);
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    uint8_t *gobj = gGobjArray_l[0][id];
    CASState *cas = (CASState *)EGSMemMalloc(20);
    CASData *data = (CASData *)EGSMemMalloc(172);
    SfAddress *buffer;
    int i;

    data->anims = EGSMemMalloc(numAnims * 4);
    data->state = 0;
    data->numAnims = numAnims;
    data->current = -1;
    data->flags108 = 0;
    for (i = 0; i < 3; i++) {
        data->weight[i] = 255;
        data->time[i] = 0;
    }
    cas->active = 1;
    cas->visible = 1;
    cas->data = data;
    *(CASState **)(gobj + 16) = cas;
    BFClear(cas, 0, 43);
    *(int32_t *)(*(uint8_t **)(gobj + 16) + 8) = 0;
    {
        extern SfAddress mCASRtBuf_buffer[] __asm__("mCASRtBuf+4");
        buffer = mCASRtBuf_buffer;
    }
    if (*buffer == 0) {
        mCASRtBuf_l[0].count = 0;
        mCASRtBuf_l[0].size = 20;
        *buffer = EGSMemMalloc(172);
    }
}



