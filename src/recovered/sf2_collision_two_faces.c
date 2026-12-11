#include "sf/recovered.h"

int32_t iCollisionGobj2Faces(uint8_t *gobj)
{
    typedef struct Detector {
        uint8_t pad000[48];
        int32_t origin[4];
        uint8_t pad040[64];
        int32_t position[4];
        uint8_t pad090[160];
        int32_t resultOrigin[4];
        int32_t resultPosition[4];
        int32_t displacement[4];
        uint8_t pad160[4];
        uint32_t contact;
        void *faces;
    } Detector;
    typedef struct CollideInfo {
        uint8_t type;
        uint8_t pad001[287];
        Detector *current, *alternate, *preferred;
        uint8_t pad12c[4];
        Detector *secondary;
    } CollideInfo;
    typedef struct Runtime {
        struct Vec4 { int32_t x, y, z, pad; } origin;
        uint8_t pad010[64];
        struct Vec4 position;
        uint8_t pad060[256];
        CollideInfo *collision;
    } Runtime;
    typedef struct {
        uint8_t pad000[12];
        Runtime *runtime;
    } Object;
    extern int32_t iCollisionGobjUpdateDetectorsInfo(Object *);
    extern int32_t iCollisionGobjUpdateStiffDetectorInfo(Object *, uint8_t);
    extern void CollisionGobjSetPushDetector(Object *, int32_t);
    extern void MovementGobjUpdateVelocity(Object *, int32_t, int32_t);
    extern void registerContact(Object *, int32_t, Detector *, void *, uint32_t);
    extern void solveContact(Object *, Detector *, int32_t, void *, uint32_t *);
    Object *object = (Object *)gobj;
    CollideInfo *collision = object->runtime->collision;
    Detector *detector, *current;
    register Detector *selected __asm__("$5");
    struct Vec4 origin, position;
    uint32_t disabled;

    iCollisionGobjUpdateDetectorsInfo(object);
    iCollisionGobjUpdateStiffDetectorInfo(object, 1);
    detector = collision->current;
    if (detector && object->runtime->collision->type == 3)
        registerContact(object, 0, detector, detector->faces, detector->contact);
    detector = collision->secondary;
    if (detector)
        registerContact(object, 0, detector, detector->faces, detector->contact);
    MovementGobjUpdateVelocity(object, 1, 0);
    if (object->runtime->collision->type == 3) {
        if (!collision->alternate)
            CollisionGobjSetPushDetector(object, -1);
        collision->current = collision->alternate;
        CollisionGobjSetPushDetector(object, 0);
    }
    iCollisionGobjUpdateStiffDetectorInfo(object, 0);

    origin = object->runtime->origin;
    position = object->runtime->position;
    selected = collision->preferred;
    __asm__ ("" : "=r"(selected) : "0"(selected));
    detector = selected;
    if (!selected) {
        selected = collision->current;
        __asm__ ("" : "=r"(selected) : "0"(selected));
        detector = selected;
    }
    current = collision->current;
    if (detector) {
        detector->resultOrigin[0] = origin.x + detector->origin[0];
        detector->resultOrigin[1] = origin.y + detector->origin[1];
        detector->resultOrigin[2] = origin.z + detector->origin[2];
        detector->resultPosition[0] = position.x + detector->position[0];
        detector->resultPosition[1] = position.y + detector->position[1];
        detector->resultPosition[2] = position.z + detector->position[2];
        detector->displacement[0] = 0;
        detector->displacement[1] = 0;
        detector->displacement[2] = 0;
        if (detector != collision->preferred) {
            detector->contact = 0;
            current->contact = 0;
        } else {
            solveContact(object, detector, 0x7fffffff, current->faces, &current->contact);
        }
        if (current->contact) {
            /* Retail retains this disabled branch rather than folding it away. */
            disabled = 0;
            __asm__ ("" : "=r"(disabled) : "0"(disabled));
            if (!disabled) {
                position.x += detector->displacement[0];
                position.y += detector->displacement[1];
                position.z += detector->displacement[2];
                object->runtime->position = position;
            }
        }
    }
    return 1;
}
