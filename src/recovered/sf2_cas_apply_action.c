#include "sf/recovered.h"

/* Based on SF1 sub_80029048 (3def13d, demo_map_matches.c).
 * SF2 looks up animation event data by action and supports both players. */
void iCASApplyAction_80042DC8(void *rtArg, void *set, uint8_t *req, int32_t sub)
{
    typedef struct { uint8_t pad00[4]; uint8_t needFlags2; uint8_t blockFlags2; uint8_t actions[3]; int8_t frames[3]; uint8_t pad0C; uint8_t active; uint8_t mode; uint8_t nextAction; int16_t onStart; uint8_t startMsg; } SfCsSeq;
    typedef struct { int32_t id; int32_t action; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; void *set; } SfCsEvt;
    typedef struct { int32_t id; uint8_t pad04[4]; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; void *set; } SfCsDef;
    typedef struct { int32_t current; int32_t action[3]; int32_t state[3]; uint8_t pad1C[32]; SfCsEvt events[2]; int16_t numDeferred; uint8_t pad66[2]; SfCsDef deferred[1]; } SfCsSlots;
    typedef struct { uint8_t pad00[8]; SfCsSlots slots; } SfCsQueue;
    typedef struct { int16_t pad00, events; uint32_t doneEvent; } SfCsAction;
    typedef struct { uint8_t pad00[8]; uint32_t flags2; uint8_t active; uint8_t mode; uint8_t pad0A[2]; SfCsQueue *queue; } SfCsCas;
    typedef struct { uint8_t pad00[4]; int16_t anim; uint8_t pad06[22]; void *handler; uint32_t eventMask; void *handlerArg; uint8_t pad28[4]; int32_t frame; } SfCsHa;
    typedef struct { void *first; uint8_t pad04[4]; uint8_t flags; uint8_t pad09[3]; void *frame; } SfCsAnim;
    typedef struct { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; SfCsAnim *anim; uint8_t pad0C[4]; SfCsCas *cas; } SfCsRt;
    extern SfCsRt *sfCsPlayer __asm__("gPlayerInfo");
    extern SfCsRt *sfCsPlayer2 __asm__("sf_gPlayer2Info");
    extern SfCsAction *sfCsData[] __asm__("gCASAnimDataList");
    extern uint8_t *sfCsEventList[] __asm__("D_80113230");
    extern SfCsSeq *sfCsSequence(void *, int32_t, int32_t) __asm__("CASGetAnimSequence");
    extern void sfCsRequest(int32_t, int32_t) __asm__("CASRequestAction");
    extern uint8_t sfCsPrepare(SfCsRt *, void *, uint8_t *, int32_t) __asm__("iCASIsAnimValid");
    extern void sfCsEvents(SfCsRt *, int32_t, int32_t) __asm__("iCASUpdateAnimData");
    extern SfCsHa *sfCsGetHa(SfCsAnim *, int32_t) __asm__("EGSDisplayGetHAWithType");
    extern void sfCsHaStop(SfCsAnim *, int32_t) __asm__("EGSDisplayHAStop");
    extern void sfCsHaStart(SfCsAnim *, int32_t, int32_t, int32_t, int32_t) __asm__("EGSDisplayHAStart3");
    extern void sfCsAnimate(SfCsAnim *) __asm__("EGSDisplayAnimateHMD");
    extern void sfCsHierarchy(void *) __asm__("EGSFrameUpdateHierarchy");
    extern void sfCsCallback(void) __asm__("sf_func_80041DE4");
#define rt ((SfCsRt *)rtArg)
    uint8_t r[2];
    int16_t idx;
    int16_t lower;
    SfCsAction *table;
    uint8_t keep;
    uint8_t started;
    SfCsQueue *queue;
    SfCsSlots *t;
    SfCsSeq *seq;
    SfCsHa *ha;
    int32_t layer;
    uint32_t mask;
    int16_t action;
    int32_t frame;
    int16_t upper;
    int32_t i;

    idx = 0;
    lower = 0xFF;
    queue = rt->cas->queue;
    frame = 0;
    r[0] = req[0];
    action = 0xFF;
    r[1] = req[1];
    upper = 0xFF;
    keep = 0;
    started = 0;
    seq = sfCsSequence(set, req[1], sub);
    t = &queue->slots;
    if (!seq) return;
    if (seq->active != 0) {
        rt->cas->active = seq->active;
        rt->cas->mode = seq->mode;
    }
    if (*(uint16_t *)seq->actions == 0xFFFF && seq->actions[2] == 0xFF) {
        if (seq->nextAction != 0) {
            sfCsRequest(rt->id, seq->nextAction);
        }
        if (seq->onStart != -1 || seq->startMsg != 0) {
            i = queue->slots.numDeferred;
            t->deferred[i].id = rt->id;
            t->deferred[i].req0 = r[0];
            t->deferred[i].mode = r[1];
            t->deferred[i].sub = sub;
            t->deferred[i].set = set;
            queue->slots.numDeferred++;
        }
    } else if (sfCsPrepare(rt, set, r, sub)
               && (rt->anim->first != 0 || rt == sfCsPlayer || rt == sfCsPlayer2)) {
        layer = 0;
        do {
            mask = 0;
            if (layer == 0) {
                idx = 0;
                action = seq->actions[2];
                frame = seq->frames[2];
            } else if (layer == 0x4000) {
                if (upper != 0xFF && upper != -666) {
                    action = upper;
                    keep = 1;
                } else {
                    action = seq->actions[1];
                    frame = seq->frames[1];
                }
                idx = 1;
            } else if (layer == 0x8000) {
                if (lower != 0xFF && lower != -666) {
                    action = lower;
                    keep = 1;
                } else {
                    action = seq->actions[0];
                    frame = seq->frames[0];
                }
                idx = 0;
            }
            table = sfCsData[action];
            if (((layer == 0 || layer == 0x8000) && (rt->cas->flags2 & seq->needFlags2))
                || (layer == 0x4000 && (rt->cas->flags2 & seq->blockFlags2))) {
                action = 0xFF;
            }
            if (action != 0xFF) {
                ha = sfCsGetHa(rt->anim, layer);
                if (ha == 0 || ha->anim != action || frame == -2 || lower != 0xFF || upper != 0xFF
                    || frame == -3) {
                    if (frame == -3) {
                        frame = 0;
                    }
                    if (ha != 0) {
                        if (keep) {
                            frame = ha->frame;
                        }
                        sfCsHaStop(rt->anim, ha->anim);
                    }
                    if (frame != -2) {
                        sfCsHaStart(rt->anim, action, frame, layer, 20);
                        started = 1;
                        if (layer == 0x8000 && lower == 0xFF) {
                            if (seq->actions[1] == 0xFF) {
                                ha = sfCsGetHa(rt->anim, 0x4000);
                                if (ha != 0) {
                                    upper = ha->anim;
                                }
                            } else {
                                upper = -666;
                            }
                        } else if (layer == 0x4000 && upper == 0xFF) {
                            if (seq->actions[0] == 0xFF) {
                                ha = sfCsGetHa(rt->anim, 0x8000);
                                if (ha != 0) {
                                    lower = ha->anim;
                                }
                            } else {
                                lower = -666;
                            }
                        }
                        if (table) {
                            sfCsEvents(rt, -1, action);
                            if (table->doneEvent != 0) {
                                if (t->current == -1) {
                                    int32_t j;

                                    for (j = 0; j < 3; j++) {
                                        if (t->state[j] == 0) {
                                            t->current = j;
                                            break;
                                        }
                                    }
                                }
                                t->state[t->current] = 1;
                                t->action[t->current] = action;
                                {
                                    register uint32_t flags __asm__("$3") = table->doneEvent;
                                    register uint32_t done __asm__("$2") = 0;
                                    if (flags)
                                        done = (uint32_t)((flags & 4) != 0) << 31;
                                    mask |= done;
                                }
                            }
                            if (table->events != -1) {
                                mask |= 0x04000000 | sfCsEventList[table->events][0];
                            }
                        }
                        mask |= 0x80000000;
                        if (!keep) {
                            t->events[idx].id = rt->id;
                            t->events[idx].action = action;
                            t->events[idx].set = set;
                            t->events[idx].req0 = r[0];
                            t->events[idx].mode = r[1];
                            t->events[idx].sub = sub;
                        }
                        ha = sfCsGetHa(rt->anim, layer);
                        ha->handler = sfCsCallback;
                        ha->eventMask = mask;
                        ha->handlerArg = &t->events[idx];
                    }
                }
            }
            if (keep || (layer == 0x8000 && lower == -666) || (layer == 0x4000 && upper == -666)) {
                layer = -1;
            } else if (layer == 0) {
                layer = 0x4000;
            } else if (layer == 0x4000 || lower != 0xFF) {
                layer = 0x8000;
            } else if (upper != lower) {
                layer = 0x4000;
            } else {
                layer = -1;
            }
        } while (layer != -1);
        if (started && (rt->anim->flags & 0x10)) {
            sfCsAnimate(rt->anim);
            sfCsHierarchy(rt->anim->frame);
            rt->anim->flags |= 4;
            rt->anim->flags &= ~0x10;
        }
    }
#undef rt
}
