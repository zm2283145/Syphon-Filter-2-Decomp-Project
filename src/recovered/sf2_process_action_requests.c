#include "sf/recovered.h"

void iProcessActionReqList(uint8_t *gobj, uint8_t *requests)
{
    typedef struct {
        int16_t objectId, animation, callback, message;
    } Action;
    typedef struct {
        uint8_t pad[6], slots[3], pad09[7];
        int16_t callback;
        uint8_t message;
    } Sequence;
    typedef struct {
        int16_t objectId;
        uint8_t pad02[7], sequence, pad0a[2];
        int32_t state;
        Action *action;
    } Pending;
    typedef struct {
        int32_t slot, sequences[3], ready[3];
        uint8_t pad1c[72];
        int16_t count, pad66;
        Pending pending[1];
    } ActionState;
    typedef struct {
        uint8_t count, pad[3];
        int32_t *actions;
    } RequestList;
    extern Action *gCASActionDataList[];
    extern uint8_t casPendingFlags[];
    extern void (*gCASFuncList[])(int32_t, int32_t);
    extern Sequence *CASGetAnimSequence(Action *, uint8_t, int32_t);
    extern int32_t iCASGetAnimSeqState(uint8_t *, Action *, uint8_t *);
    extern uint8_t iCASIsActionValid(uint8_t *, Action *, uint8_t *);
    extern void iCASApplyAction_80042DC8(uint8_t *, Action *, uint8_t *, int32_t);
    extern void iCASUpdateActionData(uint8_t *, Action *, uint8_t *, int32_t);
    typedef void (*Callback)(int32_t, int32_t);
    struct {
        RequestList *volatile list;
        int32_t pad04;
        volatile uint8_t processed, pad09[7];
        volatile uint8_t callback, pad11[7];
        volatile uint8_t message, pad19[7];
    } scratch;
    register uint8_t *object __asm__("$23") = gobj;
    register ActionState *state __asm__("$22");
    register int32_t actionId __asm__("$21");
    register int32_t animState __asm__("$20");
    register uint8_t *animation __asm__("$19");
    register int32_t i __asm__("$18");
    register Action *action __asm__("$17");
    register int32_t invalid __asm__("$8");
    register RequestList *list __asm__("$8");
    register int32_t flag __asm__("$8");
    register const uint8_t *cas __asm__("$2");
    register Callback *callbacks __asm__("$8");
    int32_t request;

    scratch.list = (RequestList *)requests;
    cas = *(uint8_t **)(*(uint8_t **)(object + 16) + 16);
    __asm__ ("" : "=r"(cas) : "0"(cas));
    state = (ActionState *)(cas + 8);
    do {
        list = scratch.list;
        scratch.processed = 0;
        __asm__ ("" : "=r"(list) : "0"(list));
        request = 0;
        if (request < list->count) {
            list = scratch.list;
            __asm__ ("" : "=r"(list) : "0"(list));
            do {
                register int32_t *slotBase __asm__("$16");
                register uint8_t *animData __asm__("$3");
                register uint32_t actionOffset __asm__("$2");
                scratch.callback = 0;
                actionId = list->actions[request];
                *(uint8_t *)&scratch.message = 0;
                if (!actionId)
                    goto next_request;
                actionOffset = (uint32_t)actionId * sizeof(Action *);
                __asm__ ("" : "=r"(actionOffset) : "0"(actionOffset));
                animState = 0;
                __asm__ ("" : "=r"(animState) : "0"(animState) : "memory");
                animData = *(uint8_t **)(object + 16);
                __asm__ ("" : "=r"(animData) : "0"(animData));
                action = *(Action **)((uint8_t *)gCASActionDataList + actionOffset);
                __asm__ ("" : "=r"(action) : "0"(action) : "$8");
                invalid = -1;
                __asm__ ("" : "=r"(invalid) : "0"(invalid));
                casPendingFlags[actionId] = 0;
                animation = animData + 12;
                if (action->animation != invalid) {
                    animState = iCASGetAnimSeqState(object, action, animation);
                    invalid = -1;
                    __asm__ ("" : "=r"(invalid) : "0"(invalid));
                }
                state->slot = invalid;
                for (i = 0, slotBase = &state->slot; i < 3; ++i, ++slotBase) {
                    int32_t candidate;
                    if (*(volatile int32_t *)(slotBase + 1) == 255)
                        continue;
                    candidate = CASGetAnimSequence(action, animation[1], animState)->slots[0];
                    if (*(volatile int32_t *)(slotBase + 1) == candidate)
                        goto found_slot;
                    candidate = CASGetAnimSequence(action, animation[1], animState)->slots[1];
                    if (*(volatile int32_t *)(slotBase + 1) == candidate)
                        goto found_slot;
                    candidate = CASGetAnimSequence(action, animation[1], animState)->slots[2];
                    if (*(volatile int32_t *)(slotBase + 1) != candidate)
                        continue;
found_slot:
                    state->slot = i;
                    break;
                }
                if (iCASIsActionValid(object, action, animation)) {
                    register int32_t slot __asm__("$2");
                    iCASApplyAction_80042DC8(object, action, animation, animState);
                    iCASUpdateActionData(object, action, animation, animState);
                    slot = state->slot;
                    invalid = -1;
                    __asm__ ("" : "=r"(invalid), "=r"(slot) : "0"(invalid), "1"(slot));
                    if (slot == invalid || state->ready[slot] != 1) {
                        flag = 1;
                        __asm__ ("" : "=r"(flag) : "0"(flag));
                        scratch.callback = flag;
                        scratch.message = flag;
                    }
                    if (scratch.callback) {
                        register int32_t index __asm__("$2");
                        invalid = -1;
                        __asm__ ("" : "=r"(invalid) : "0"(invalid));
                        index = action->callback;
                        if (index != invalid) {
                            index *= sizeof(Callback);
                            __asm__ ("" : "=r"(index) : "0"(index));
                            callbacks = gCASFuncList;
                            __asm__ ("" : "=r"(callbacks) : "0"(callbacks));
                            index = (uint32_t)index + (uintptr_t)callbacks;
                            (*(Callback *)(uintptr_t)index)(*(int16_t *)(object + 2), action->objectId);
                        }
                    }
                    if (scratch.message) {
                        invalid = -1;
                        __asm__ ("" : "=r"(invalid) : "0"(invalid));
                        if (action->message != invalid) {
                            int32_t id = *(int16_t *)(object + 2);
                            SysPostMessage(action->message, 2, id, id, 0, 0, 0, 0);
                        }
                    }
                    flag = 1;
                    __asm__ ("" : "=r"(flag) : "0"(flag));
                    scratch.processed = flag;
                    list = scratch.list;
                    __asm__ ("" : "=r"(list) : "0"(list));
                    list->actions[request] = 0;
                } else {
                    uint8_t *link = *(uint8_t **)(object + 28);
                    if (link) {
                        int32_t *active = *(int32_t **)(link + 8);
                        if (active && active[12] == actionId)
                            active[12] = 0;
                    }
                }
                if (state->count != 0) {
                    i = 0;
                    if (i < state->count) {
                        register int32_t offset __asm__("$19") = 104;
                        __asm__ ("" : "=r"(offset) : "0"(offset));
                        do {
                            register Pending *pending __asm__("$16") = (Pending *)((uint8_t *)state + offset);
                            register Sequence *sequence __asm__("$17");
                            register int32_t callback __asm__("$3");
                            register int32_t count __asm__("$2");
                            __asm__ ("" : "=r"(pending) : "0"(pending));
                            sequence = CASGetAnimSequence(pending->action, pending->sequence, pending->state);
                            callback = sequence->callback;
                            __asm__ ("" : "=r"(callback) : "0"(callback) : "$8");
                            invalid = -1;
                            __asm__ ("" : "=r"(invalid) : "0"(invalid));
                            if (callback != invalid) {
                                register int32_t owner __asm__("$4");
                                register int32_t actionOwner __asm__("$5");
                                register uint32_t index __asm__("$2");
                                register Action *pendingAction __asm__("$2");
                                callbacks = gCASFuncList;
                                __asm__ ("" : "=r"(callbacks) : "0"(callbacks));
                                pendingAction = *(Action *volatile *)&pending->action;
                                owner = pending->objectId;
                                __asm__ ("" : "=r"(pendingAction), "=r"(owner) : "0"(pendingAction), "1"(owner));
                                actionOwner = pendingAction->objectId;
                                __asm__ ("" : "=r"(owner), "=r"(actionOwner) : "0"(owner), "1"(actionOwner));
                                index = (uint32_t)callback * sizeof(Callback);
                                __asm__ ("" : "=r"(index) : "0"(index));
                                index += (uintptr_t)callbacks;
                                (*(Callback *)(uintptr_t)index)(owner, actionOwner);
                            }
                            if (sequence->message != 0) {
                                int32_t id = *(int16_t *)(object + 2);
                                SysPostMessage(sequence->message, 5, id, id, 0, 0, 0, 0);
                            }
                            count = state->count;
                            __asm__ ("" : "=r"(count) : "0"(count));
                            ++i;
                            offset += sizeof(Pending);
                            if (i >= count)
                                break;
                        } while (1);
                    }
                    state->count = 0;
                }
next_request:
                list = scratch.list;
                __asm__ ("" : "=r"(list) : "0"(list));
                ++request;
            } while (request < list->count);
        }
    } while (scratch.processed);
    list = scratch.list;
    __asm__ ("" : "=r"(list) : "0"(list));
    list->count = 0;
}
