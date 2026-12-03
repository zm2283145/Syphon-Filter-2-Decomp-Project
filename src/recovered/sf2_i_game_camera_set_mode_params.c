#include "sf/recovered.h"

int iGameCameraSetModeParams(uint8_t *cam, int mode, int target, int move, int32_t *params, uint8_t flag)
{
    typedef struct {
        int32_t a, b, c, d;
        int16_t e;
        int16_t pad;
        int32_t f, g, h;
    } CamParams;
    typedef struct {
        uint8_t pad0[16];
        int32_t target;
        int32_t move;
        CamParams params;
        uint8_t flag;
    } CamMode;
    CamMode *m = (CamMode *)(cam + 3680 + mode * 60);
#define p ((CamParams *)params)
    int changed = 0;

    if (target != 0) {
        if (m->target != target) {
            m->target = target;
            changed = 1;
        }
    } else if (m->target == 0) {
        m->target = *(int32_t *)(cam + 220);
    }
    if (move != 0) {
        if (m->move != move) {
            m->move = move;
            changed = 1;
        }
    } else if (m->move == 0) {
        m->move = *(int32_t *)(cam + 224);
    }
    if (params != 0) {
        if (m->params.a != p->a || m->params.b != p->b || m->params.c != p->c || m->params.d != p->d
            || m->params.e != p->e || m->params.f != p->f || m->params.g != p->g || m->params.h != p->h) {
            m->params = *p;
            changed = 1;
        }
    }
    m->flag = flag;
    return changed;
}
