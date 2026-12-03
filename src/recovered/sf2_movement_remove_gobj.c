#include "sf/recovered.h"

int MovementRemoveGobj(void *gobj_arg)
{
    typedef struct MovementInfo MovementInfo;
    typedef struct MovementGobj {
        uint8_t pad[12];
        MovementInfo *move;
    } MovementGobj;
    struct MovementInfo {
        uint8_t pad0[260];
        int32_t flags;
        uint8_t pad1[132];
        MovementGobj *next;
    };
    extern MovementGobj *mMovementList;
    MovementGobj *gobj = gobj_arg;
    MovementGobj *cur;
    MovementGobj *prev;

    if (gobj == 0) {
        return 0;
    }
    if (gobj->move == 0) {
        return 0;
    }
    cur = mMovementList;
    prev = 0;
    while (cur != gobj) {
        if (cur == 0) {
            break;
        }
        prev = cur;
        cur = cur->move->next;
    }
    if (cur == 0) {
        return 0;
    }
    if (prev == 0) {
        mMovementList = gobj->move->next;
    } else {
        prev->move->next = gobj->move->next;
    }
    gobj->move->flags &= ~0x1000;
    return 1;
}
