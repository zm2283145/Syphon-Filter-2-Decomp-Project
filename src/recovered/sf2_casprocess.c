#include "sf/recovered.h"

void CASProcess(void)
{
    typedef struct CASNode {
        uint8_t *gobj;
        struct CASNode *prev;
        struct CASNode *next;
    } CASNode;
    extern CASNode *mCASGobjList;
    extern uint8_t gPlayerInfo[];
    extern uint8_t mCASRtBuf[];
    extern void EGSListRemove_l(CASNode **list, CASNode *node) __asm__("EGSListRemove");
    extern void iCASProcessAnimDep(uint8_t *gobj, int32_t req);
    extern void iCASCopyRequestList(int32_t req);
    extern void iProcessActionReqList(uint8_t *gobj, uint8_t *buf);
    CASNode *node = mCASGobjList;
    uint8_t *gobj;
    int32_t req;

    while (node != 0) {
        CASNode *next;
        gobj = node->gobj;
        req = *(int32_t *)(*(uint8_t **)(gobj + 16) + 16);
        next = node->next;
        EGSListRemove_l(&mCASGobjList, node);
        node = next;
        if (gobj == *(uint8_t **)gPlayerInfo || gobj == *(uint8_t **)(gPlayerInfo + 1372) ||
            (**(int32_t **)(gobj + 28) & 0x80)) {
            iCASProcessAnimDep(gobj, req);
            iCASCopyRequestList(req);
            iProcessActionReqList(gobj, mCASRtBuf);
        }
    }
}
