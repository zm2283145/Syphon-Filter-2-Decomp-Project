#include "sf/recovered.h"

int32_t iCollisionGobjUpdateModeGrab(uint8_t *input)
{
#define WORD(base, offset) (*(int32_t *)((base) + (offset)))
#define POINTER(base, offset) (*(uint8_t **)((base) + (offset)))
#define VECTOR(base, offset) (*(GrabVector *)((base) + (offset)))
#define PHYS() (*(uint8_t *volatile *)(gobj + 12))
#define FRAME(base, offset) (*(SfFrame **)((base) + (offset)))
#define TRANSFORM(vector, frame, relative, out) \
    EGSFrameTransformPoint((const uint32_t *)(vector), (frame), (relative), (uint32_t *)(out))

    typedef struct {
        int32_t x, y, z;
        uint32_t opaque;
    } GrabVector;
    typedef void (*GrabStart)(uint8_t *, void *);
    extern void iCollisionGobjUpdateDetectorsInfo(uint8_t *);
    extern void iCollisionGobjUpdateStiffDetectorInfo(uint8_t *, int32_t);
    extern void CollisionGobjSetPushDetector(uint8_t *, int32_t);
    extern int32_t CollisionGobjSetModeGrab(uint8_t *, uint32_t);
    extern void MovementGobjUpdateVelocity(char *, unsigned char, unsigned char);
    extern uint8_t *EdgeGobjGetUpdatedGrabEdge(uint8_t *);
    extern void CollisionGobj2ConstrainingEdge(uint8_t *, int32_t, int32_t, int32_t *,
                                             int32_t *, int32_t *, uint8_t *, uint8_t *, int32_t *);
    extern void EGSMathINT_VectorClipToLength(int32_t *, int32_t, int32_t *);
    extern GrabVector sf_grab_mode_zero[];
    struct {
        GrabVector hand, target, request, push, delta, correction;
        GrabVector rotation;
        volatile int32_t angle;
    } scratch;
    register uint8_t *gobj __asm__("$18") = input;
    register uint8_t *grab __asm__("$16");
    register uint8_t *item __asm__("$17");
    uint8_t *physics;
    uint8_t *bone;
    uint8_t *detector;
    GrabStart on_start;
    int32_t tick, limit, gain, maximum, y, z, angle, yaw;
    uint8_t use_normal;
    SfFrame *relative;

    __asm__("" : "=r"(gobj) : "0"(gobj));
    if (!gobj)
        goto no_grab;
    {
        register uint8_t *initial __asm__("$2") = PHYS();
        __asm__("" : "=r"(initial) : "0"(initial));
        if (!initial)
            goto no_grab;
        grab = POINTER(initial, 352);
    }
    if (!grab)
        return 0;

    item = POINTER(grab, 296);
    iCollisionGobjUpdateDetectorsInfo(gobj);
    iCollisionGobjUpdateStiffDetectorInfo(gobj, 1);
    if (!POINTER(grab, 292))
        CollisionGobjSetPushDetector(gobj, -1);
    POINTER(grab, 288) = POINTER(grab, 292);
    CollisionGobjSetPushDetector(gobj, 0);
    iCollisionGobjUpdateStiffDetectorInfo(gobj, 0);
    WORD(item, 304) = WORD(PHYS(), 0) + WORD(item, 48);
    WORD(item, 308) = WORD(PHYS(), 4) + WORD(item, 52);
    {
        register uintptr_t source __asm__("$2") = (uintptr_t)PHYS();
        register int32_t item_z __asm__("$3");
        __asm__ volatile("lw %1,56(%2)\n\tlw %0,8(%0)\n\tsw $0,352(%2)"
                         : "=r"(source), "=&r"(item_z)
                         : "r"(item), "0"(source) : "memory");
        WORD(item, 312) = (int32_t)source + item_z;
    }
    grab = POINTER(POINTER(PHYS(), 352), 280);
    if (grab)
        goto update_grab;
no_grab:
    __asm__ volatile("" : : "r"(gobj));
    return 0;

update_grab:
    limit = WORD(grab, 20);
    if (limit >= 0 && WORD(grab, 72) >= limit) {
        CollisionGobjSetModeGrab(gobj, 0);
        return 1;
    }
    if (WORD(grab, 72) == 0) {
        on_start = *(GrabStart *)(grab + 24);
        if (on_start)
            on_start(gobj, POINTER(grab, 28));
    }
    {
        register char *move_object __asm__("$4");
        register int32_t keep_velocity __asm__("$2");
        physics = PHYS();
        keep_velocity = WORD(physics, 388);
        move_object = (char *)gobj;
        if (!keep_velocity) {
            __asm__ volatile("" : "=r"(keep_velocity) : "0"(keep_velocity));
            WORD(physics, 32) = 0;
            WORD(PHYS(), 36) = 0;
            WORD(PHYS(), 40) = 0;
            WORD(PHYS(), 96) = 0;
            WORD(PHYS(), 100) = 0;
            WORD(PHYS(), 104) = 0;
            WORD(PHYS(), 48) = 0;
            WORD(PHYS(), 52) = 0;
            WORD(PHYS(), 56) = 0;
            WORD(PHYS(), 112) = 0;
            WORD(PHYS(), 116) = 0;
            WORD(PHYS(), 120) = 0;
        }
        __asm__("" : "=r"(move_object) : "0"(move_object));
        MovementGobjUpdateVelocity(move_object, 1, 0);
    }

    bone = ((uint8_t **)POINTER(POINTER(gobj, 8), 24))[(int8_t)grab[49]];
    scratch.hand.x = WORD(bone, 20);
    y = WORD(bone, 24);
    scratch.hand.y = y;
    __asm__ volatile("" : : "m"(scratch.hand.y));
    z = WORD(bone, 28);
    scratch.hand.y = -y;
    scratch.hand.z = z;
    if (WORD(grab, 72) == 0 && (WORD(grab, 48) & 1) == 0) {
        VECTOR(grab, 32) = scratch.hand;
        WORD(grab, 48) |= 1;
        VECTOR(grab, 52) = scratch.hand;
        relative = FRAME(grab, 68);
        if (!relative)
            goto local_target_ready;
        TRANSFORM(&VECTOR(grab, 32), 0, relative, &VECTOR(grab, 76));
        VECTOR(grab, 92) = VECTOR(grab, 76);
    }
    {
        register SfFrame *current __asm__("$5") = FRAME(grab, 68);
        __asm__("" : "=r"(current) : "0"(current));
        if (current) {
            TRANSFORM(&VECTOR(grab, 76), current, 0, &VECTOR(grab, 32));
            TRANSFORM(&VECTOR(grab, 92), FRAME(grab, 68), 0, &VECTOR(grab, 52));
        }
    }

local_target_ready:
    scratch.target = VECTOR(grab, 32);
    if (WORD(grab, 0) & 512) {
        register uint8_t *edge __asm__("$2");
        register uint8_t *actor __asm__("$4");
        register int32_t extent __asm__("$5");
        register int32_t scale __asm__("$6");
        register int32_t *request __asm__("$7");
        register int32_t *end __asm__("$2");
        register int32_t first __asm__("$3");
        register int32_t second __asm__("$8");
        register int32_t x __asm__("$8");
        register int32_t y __asm__("$9");
        register int32_t z __asm__("$10");
        edge = EdgeGobjGetUpdatedGrabEdge(gobj);
        __asm__ volatile("" : "=r"(edge) : "0"(edge));
        actor = gobj;
        extent = 32;
        scale = 4;
        request = &scratch.request.x;
        __asm__ volatile("" : "=r"(actor), "=r"(extent), "=r"(scale), "=r"(request)
                         : "0"(actor), "1"(extent), "2"(scale), "3"(request));
        item = edge;
        __asm__ volatile("" : "=r"(item) : "0"(item));
        end = (int32_t *)(item + 16);
        __asm__ volatile("" : "=r"(end) : "0"(end));
        first = scratch.target.x;
        __asm__ volatile("" : "=r"(first) : "0"(first));
        x = scratch.hand.x;
        y = scratch.hand.y;
        z = scratch.hand.z;
        __asm__ volatile("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z));
        scratch.request.x = first - x;
        __asm__ volatile("" : : "m"(scratch.request.x));
        first = scratch.target.y;
        second = scratch.target.z;
        __asm__ volatile("" : "=r"(first), "=r"(second) : "0"(first), "1"(second));
        scratch.request.y = first - y;
        scratch.request.z = second - z;
        CollisionGobj2ConstrainingEdge(actor, extent, scale, request,
                                     (int32_t *)item, end, 0, 0, &scratch.push.x);
        scratch.target.x += scratch.push.x;
        scratch.target.y += scratch.push.y;
        scratch.target.z += scratch.push.z;
        detector = POINTER(grab, 28);
        scratch.delta = sf_grab_mode_zero[0];
        use_normal = detector[125];
        if (use_normal) {
            if (use_normal == 1) {
                scratch.delta.x = -WORD(item, 32);
                scratch.delta.y = -WORD(item, 36);
                scratch.delta.z = -WORD(item, 40);
            } else {
                scratch.delta = VECTOR(item, 32);
            }
            VECTOR(POINTER(PHYS(), 344), 24) = scratch.delta;
        } else {
            scratch.delta = VECTOR(POINTER(PHYS(), 344), 24);
        }
        scratch.rotation = sf_grab_mode_zero[0];
        scratch.correction = VECTOR(PHYS(), 128);
        angle = ratan2(scratch.delta.x, scratch.delta.z);
        scratch.angle = angle;
        yaw = (angle - scratch.correction.y) & 4095;
        scratch.rotation.y = yaw;
        if (yaw > 2048)
            scratch.rotation.y = yaw - 4096;
        if (POINTER(gobj, 16)[12] == 8) {
            gain = 3481;
            maximum = 0x11C71C;
        } else {
            gain = 1024;
            maximum = 0x38E38;
        }
        scratch.rotation.y *= gain;
        if (scratch.rotation.y > maximum)
            scratch.rotation.y = maximum;
        else if (scratch.rotation.y < -maximum)
            scratch.rotation.y = -maximum;
        WORD(PHYS(), 208) += scratch.rotation.x;
        WORD(PHYS(), 212) += scratch.rotation.y;
        WORD(PHYS(), 216) += scratch.rotation.z;
    }

    scratch.delta.x = scratch.target.x - WORD(grab, 52);
    scratch.delta.y = scratch.target.y - WORD(grab, 56);
    scratch.delta.z = scratch.target.z - WORD(grab, 60);
    if (POINTER(gobj, 16)[12] == 8) {
        scratch.delta.x /= 2;
        scratch.delta.y /= 2;
        scratch.delta.z /= 2;
    } else {
        EGSMathINT_VectorClipToLength(&scratch.delta.x, 11, &scratch.delta.x);
    }
    {
        register int32_t updated_x __asm__("$2") = WORD(grab, 52);
        register int32_t delta_x __asm__("$3") = scratch.delta.x;
        __asm__ volatile("" : "=r"(delta_x) : "0"(delta_x));
        updated_x += delta_x;
        __asm__ volatile("" : "=r"(updated_x) : "0"(updated_x));
        WORD(grab, 52) = updated_x;
    }
    {
        register int32_t updated_y __asm__("$2") = WORD(grab, 56);
        register int32_t delta_y __asm__("$3") = scratch.delta.y;
        __asm__ volatile("" : "=r"(delta_y) : "0"(delta_y));
        updated_y += delta_y;
        __asm__ volatile("" : "=r"(updated_y) : "0"(updated_y));
        WORD(grab, 56) = updated_y;
    }
    {
        register int32_t updated_z __asm__("$2") = WORD(grab, 60);
        register int32_t delta_z __asm__("$3") = scratch.delta.z;
        __asm__ volatile("" : "=r"(delta_z) : "0"(delta_z));
        updated_z += delta_z;
        __asm__ volatile("" : "=r"(updated_z) : "0"(updated_z));
        WORD(grab, 60) = updated_z;
    }
    {
        register uint32_t first __asm__("$3") = WORD(grab, 52);
        register uint32_t hand __asm__("$2");
        register uint32_t scaled_x __asm__("$5");
        register uint32_t second __asm__("$4");
        register uint32_t scaled_y __asm__("$2");
        register uint32_t scaled_z __asm__("$2");
        __asm__ volatile("" : "=r"(first) : "0"(first));
        hand = scratch.hand.x;
        __asm__ volatile("" : "=r"(hand) : "0"(hand));
        first -= hand;
        scaled_x = first * 3;
        __asm__ volatile("" : "=r"(scaled_x) : "0"(scaled_x));
        scratch.correction.x = first;
        __asm__ volatile("" : : "m"(scratch.correction.x));
        second = WORD(grab, 56);
        hand = scratch.hand.y;
        __asm__ volatile("" : "=r"(second), "=r"(hand) : "0"(second), "1"(hand));
        scaled_x <<= 10;
        __asm__ volatile("" : "=r"(scaled_x) : "0"(scaled_x));
        second -= hand;
        scaled_y = second * 3;
        __asm__ volatile("" : "=r"(scaled_y) : "0"(scaled_y));
        scratch.correction.y = second;
        __asm__ volatile("" : : "m"(scratch.correction.y));
        first = WORD(grab, 60);
        second = scratch.hand.z;
        __asm__ volatile("" : "=r"(first), "=r"(second) : "0"(first), "1"(second));
        scaled_y <<= 10;
        __asm__ volatile("" : "=r"(scaled_y) : "0"(scaled_y));
        scratch.correction.x = scaled_x;
        scratch.correction.y = scaled_y;
        __asm__ volatile("" : : "m"(scratch.correction.x), "m"(scratch.correction.y));
        first -= second;
        scaled_z = first * 3072;
        __asm__ volatile("" : "=r"(scaled_z) : "0"(scaled_z));
        scratch.correction.z = first;
        __asm__ volatile("" : : "m"(scratch.correction.z));
        scratch.correction.z = scaled_z;
        __asm__ volatile("" : : "m"(scratch.correction.y), "m"(scratch.correction.z) : "memory");
        WORD(PHYS(), 80) += scaled_x;
        WORD(PHYS(), 84) += scratch.correction.y;
        WORD(PHYS(), 88) += scratch.correction.z;
    }
    relative = FRAME(grab, 68);
    if (relative)
        TRANSFORM(&VECTOR(grab, 52), 0, relative, &VECTOR(grab, 92));
    tick = WORD(grab, 72);
    if (tick <= 0x7FFFFFFE)
        WORD(grab, 72) = tick + 1;
    return 1;

#undef TRANSFORM
#undef FRAME
#undef PHYS
#undef VECTOR
#undef POINTER
#undef WORD
}
