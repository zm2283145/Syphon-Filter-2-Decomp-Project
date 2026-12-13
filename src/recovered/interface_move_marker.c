#include "sf/recovered.h"

/* Project an object marker, attach the two leader segments and clamp
 * the caption to the HUD. Layouts describe only the fields used here. */
void iInterfaceMoveMarker(uint8_t *hud, uint8_t *marker)
{
    typedef struct {
        int32_t x, y, z, pad;
    } V;
    typedef struct {
        int16_t rotation[9], pad;
        int32_t x, y, z;
    } Mat;
    typedef struct {
        void *first;
        uint8_t pad[8];
        Mat *frame;
        V *box;
        int32_t pad2;
        Mat **bones;
    } Anim;
    typedef struct {
        int16_t pad, id;
        int32_t ref;
        Anim *anim;
        uint8_t pad2[16];
        int32_t *flags;
        uint8_t pad3[6];
        uint8_t type;
    } Obj;
    typedef struct {
        int32_t id;
        Obj *object;
        uint32_t lines[12];
    } Marker;
    typedef struct {
        int32_t pad, x, y, left, top, right, bottom;
        void *display;
        uint8_t *player;
        uint8_t data[3136];
        uint8_t r, g, b;
    } Hud;
    extern Obj *firstPlayer __asm__("gPlayerInfo"), *secondPlayer __asm__("sf_gPlayer2Info");
    extern uint8_t *models __asm__("gameObjectsModelInfo"), *infos __asm__("gameObjectsInfo");
    extern void intensity(int32_t, int32_t, int32_t, int32_t) __asm__("TextSetStringIntensity");
    extern int16_t *rect(int32_t, int32_t) __asm__("TextStringRect");
    extern void duration(int32_t, int32_t) __asm__("TextChangeStringDuration");
    extern void transform(V *, Mat *, int32_t, V *) __asm__("EGSFrameTransformVector");
    extern void setup(void *) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void project(V *, V *) __asm__("EGSDisplayTransformWorldToScreen");
    extern void position(int32_t, V *) __asm__("ObjectIDGetPosition");
    extern void justify(int32_t, int32_t) __asm__("TextSetStringJustification");
    extern void add(void *, void *) __asm__("EGSDisplayAddPoly");
    extern void del(void *, void *) __asm__("EGSDisplayDeletePoly");
    extern void moveText(int32_t, int32_t, int32_t) __asm__("TextMoveString");
#define h ((Hud *)hud)
#define m ((Marker *)marker)
#define PACK(x, y) (((x) & 65535) | ((uint32_t)(-(y)) << 16))
    V a, b, c, label;
    Obj *obj = m->object;
    int32_t human = 0;
    int16_t *r;
    int32_t w, height;
    int32_t line, offset;
    uint32_t *p, *q;
    intensity(m->id, h->r, h->g, h->b);
    r = rect(m->id, 0);
    w = r[2];
    height = r[3];
    /* Keep the comparisons on one line for the GCC 2.7 branch layout. */
    {
        int isPlayer;
#define PLAYER_MATCH() { isPlayer = 1; __asm__("" : "=r"(isPlayer) : "0"(isPlayer)); }
        if (obj == firstPlayer) PLAYER_MATCH() else { if (obj == secondPlayer) PLAYER_MATCH() else { isPlayer = 0; } }
#undef PLAYER_MATCH
        if (isPlayer)
            goto actor;
    }
    if (**(uint8_t **)(models + 20 * *(int32_t *)(infos + obj->id * 76) + 4)) {
        if (obj->type == 2) {
            if (!(*obj->flags & 128)) {
                duration(m->id, 0);
                return;
            }
        actor:
            {
                Mat *frame = obj->anim->bones[14];
                b.x = frame->x;
                b.y = frame->y;
                b.z = frame->z;
                b.y = -b.y;
                frame = obj->anim->bones[0];
                a.x = frame->x;
                a.y = frame->y;
                a.z = frame->z;
                a.y = -a.y;
                a.x -= frame->rotation[1] / 128;
                a.y += frame->rotation[4] / 128;
                a.z -= frame->rotation[7] / 128;
                human = 1;
            }
        } else {
            Anim *anim = obj->anim;
            void *camera = **(void ***)(h->player + 224);
            V *box;
            Mat *frame;
            if (!anim->first) {
                m->lines[4] = m->lines[5] = 0x04000400;
                m->lines[10] = m->lines[11] = 0x04000400;
                return;
            }
            box = anim->box;
            a.x = b.x = (box[0].x + box[1].x) / 2;
            a.y = -box[0].y;
            b.y = -box[1].y;
            a.z = b.z = (box[0].z + box[1].z) / 2;
            transform(&a, obj->anim->frame, 0, &a);
            transform(&b, obj->anim->frame, 0, &b);
            setup(camera);
            frame = obj->anim->frame;
            c.x = frame->x;
            c.y = frame->y;
            c.z = frame->z;
            c.y = -c.y;
            a.x = c.x + a.x;
            a.y = c.y + a.y;
            a.z = c.z + a.z;
            b.x = c.x + b.x;
            b.y = c.y + b.y;
            b.z = c.z + b.z;
        }
        project(&a, &a);
        project(&b, &b);
    } else {
        position(obj->id, &a);
        project(&a, &a);
        b.x = a.x;
        b.y = a.y;
        b.z = a.z;
    }
    /* Model the incoming stack word without initializing it. */
    __asm__("" : "=m"(label.x));
    if (a.z > 0 || b.z > 0) {
        int32_t depth = b.z;
        if (depth < a.z)
            depth = a.z;
        a.z = b.z = depth;
        if (human) {
            c.x = a.x;
            c.y = a.y;
            c.z = a.z;
        } else {
            c.x = a.x + b.x;
            c.y = a.y + b.y;
            c.z = a.z + b.z;
            c.x /= 2;
            c.y /= 2;
            c.z /= 2;
        }
        label.y = c.y + 8;
        label.y = label.y > h->top ? label.y : h->top;
        label.y = label.y < h->bottom ? label.y : h->bottom;
        {
            register int32_t span __asm__("$2") = w + 8;
            if (h->right < c.x + span) {
                register int32_t space __asm__("$16");
                register int32_t start __asm__("$2") = c.x - 8;
                label.x = h->right;
                space = h->right - start;
                offset = 6 * space / (w + 16);
                if (offset < 0)
                    offset = 0;
                line = w * space / (w + 16);
                if (line < 0)
                    line = 0;
                line = h->right - line;
                justify(m->id, 1);
            } else {
                justify(m->id, -1);
                if (c.x + 8 < h->left)
                    label.x = h->left;
                else
                    label.x = c.x + 8;
                line = label.x;
                offset = 6;
            }
        }
        m->lines[3] = m->lines[9] = ((uint32_t)h->b << 16) | (h->g << 8) | h->r | 0x40000000;
        m->lines[4] = PACK(c.x, c.y);
        m->lines[5] = PACK(line, label.y);
        m->lines[10] = PACK(line + offset, label.y);
        {
            int32_t endX = line - 6;
            m->lines[11] = PACK(endX + offset, label.y);
        }
        p = m->lines;
        q = p + 6;
        if (!*p) {
            add(h->display, p);
            add(h->display, q);
        }
        label.y += height;
    } else {
        /* Retail leaves the horizontal coordinate in its stack slot
         * when moving the caption below the screen. */
        label.y = 300;
        p = m->lines;
        if (*p) {
            del(h->display, p);
            del(h->display, p + 6);
        }
    }
    moveText(m->id, (uint32_t)label.x + h->x, -label.y + h->y);
#undef PACK
#undef m
#undef h
}
