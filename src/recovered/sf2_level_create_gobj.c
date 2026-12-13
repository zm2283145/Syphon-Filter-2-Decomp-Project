#include "sf/recovered.h"

void LevelCreateGOBJ(int32_t id, SfAddress hmd)
{
    typedef struct {
        int32_t model;
        uint8_t attributes[32];
        uint32_t runtime;
        uint8_t pad_28[16];
        uint8_t runtime_state[20];
    } Placement;
    typedef struct {
        uint16_t pad, flags;
        char *name;
        SfAddress model_data, pad_0c, model_aux;
    } Model;
    typedef struct {
        uint8_t pad[5], count, pad_06[6];
        uint8_t *models;
    } Group;
    typedef struct {
        uint32_t pad_00[9];
        SfAddress model_aux;
        uint32_t model_flags;
    } AnimModel;
    typedef struct {
        uint32_t pad_00[2];
        uint8_t flags, pad_09, display_flags, extra_flags;
        SfFrame *frame;
        AnimModel *model;
        uint16_t id;
    } LocalAnim;
    typedef struct {
        int16_t pad, placement;
        uint32_t pad_04;
        LocalAnim *anim;
        uint32_t pad_0c[3];
        uint8_t *runtime_state;
    } LocalObject;
    extern Placement *createPlacements;
    extern LocalObject **createObjects;
    extern Model *createModels;
    extern Group *createGroups;
    extern int32_t createPlacementCount, createGroupCount;
    extern SfAddress createCommonHog;
    extern char createHmdExtension[];
    extern uint32_t strlen(const char *);
    extern char *strcat(char *, const char *);
    extern void EGSHogGetBlockByName(SfAddress, const char *, SfAddress *);
    extern void EGSAnimHMDCreate(SfAddress, SfAddress, int32_t, int32_t, LocalAnim *volatile *, int32_t);
    extern void EGSAnimSimpleCreate(SfAddress, void *, uint32_t, LocalAnim *volatile *);
    extern void FixupEMDGameObject(SfAddress, LocalAnim *);
    extern void startPositionById(int32_t, uint32_t *) __asm__("LevelGetGameObjectStartPosition");
    extern void readMatrixById(int32_t, SfMatrixRotation32View *) __asm__("LevelGetGameObjectMatrix");
    extern void EGSFrameSetRotationMatrix(SfFrame *, SfFrame *, const SfMatrixRotation32View *);
    extern void EGSFrameUpdateHierarchy(SfFrame *);
    struct {
        SfMatrixRotation32View matrix;
        uint32_t position[4];
        SfAddress block;
        LocalAnim *volatile anim;
        uint32_t spillSpace[2];
    } scratch;
    register int32_t kind __asm__("$19");
    register LocalObject *object __asm__("$21");
    register Model *model __asm__("$16");
    register SfAddress data __asm__("$20");
    register SfAddress aux __asm__("$22");
    register SfAddress replacement __asm__("$23") = hmd;
    register SfFrame *frame __asm__("$17");
    register char *name __asm__("$4");
    uint16_t flags;
    int32_t extension;
    register int32_t modelOffset __asm__("$17");
    register int32_t first __asm__("$2");
    register int32_t placement __asm__("$4"), objectOffset __asm__("$5");
    register int32_t incomingId __asm__("$4") = id;
    int32_t rawId;
    register int32_t placementOffset __asm__("$18");
    register uint8_t *placementBase __asm__("$3");
    register uint8_t *objectBase __asm__("$2");

    rawId = incomingId;
    __asm__("addu %0,%2,$0" : "=r"(rawId)
            : "r"(replacement), "r"(incomingId));
    placement = (int16_t)incomingId;
    objectOffset = placement * 4;
    __asm__("" : "=r"(objectOffset), "=r"(placement) : "0"(objectOffset), "1"(placement));
    {
        register int32_t units __asm__("$2") = (objectOffset + placement) * 4 - placement;
        __asm__("" : "=r"(units) : "0"(units));
        placementOffset = units * 4;
    }
    __asm__("" : "=r"(placementOffset) : "0"(placementOffset));
    placementBase = (uint8_t *)createPlacements;
    objectBase = (uint8_t *)createObjects;
    __asm__ volatile("" : "=r"(placementBase), "=r"(objectBase)
            : "0"(placementBase), "1"(objectBase)
            : "$31", "$22", "$21", "$20", "$19", "$17", "$16");
    __asm__("addu %0,%1,%0" : "=r"(placementBase) : "r"(placementOffset), "0"(placementBase));
    objectOffset += (uintptr_t)objectBase;
    __asm__("" : "=r"(placementBase), "=r"(objectOffset) : "0"(placementBase), "1"(objectOffset));
    kind = ((const Placement *)placementBase)->model;
    {
        register Model *models __asm__("$3") = createModels;
        register int32_t units __asm__("$2");
        __asm__("" : "=r"(kind), "=r"(models) : "0"(kind), "1"(models));
        units = kind * 5;
        __asm__("" : "=r"(units) : "0"(units));
        modelOffset = units * 4;
        __asm__("addu %0,%1,%2" : "=r"(model) : "r"(modelOffset), "r"(models));
    }
    __asm__("" : "=r"(model) : "0"(model));
    name = model->name;
    __asm__ volatile ("lbu %0,%1" : "=r"(first) : "m"(*name));
    object = *(LocalObject **)(uintptr_t)(uint32_t)objectOffset;
    __asm__("" : "=r"(object) : "0"(object), "r"(first));
    if (first == 0) {
        register LocalAnim *empty __asm__("$0");
        __asm__("" : "=r"(empty));
        object->anim = empty;
        goto exit;
    }

    data = model->model_data;
    aux = model->model_aux;
    __asm__("" : "=r"(data), "=r"(aux) : "0"(data), "1"(aux));
    if (data == 0)
        goto no_model;
    extension = model->name[strlen(name) - 3];
    if (extension == 'H') {
        register int32_t count __asm__("$6");
        __asm__ volatile("" : : "r"(replacement));
        count = 0;
        if (replacement == 0) {
            register Model *models __asm__("$16") = createModels;
            register Model *row __asm__("$2");
            register SfAddress hog __asm__("$4");
            register SfAddress primary __asm__("$4"), block __asm__("$5");
            register LocalAnim *volatile *animation __asm__("$2");
            register int32_t zero2 __asm__("$6"), zero3 __asm__("$7");
            __asm__("addu %0,%1,%0" : "=r"(model) : "r"(modelOffset), "0"(models));
            model->name[strlen(model->name) - 4] = '\0';
            row = createModels;
            __asm__("addu %0,%1,%0" : "=r"(row) : "r"(modelOffset), "0"(row));
            strcat(row->name, createHmdExtension);
            row = createModels;
            hog = createCommonHog;
            __asm__("" : "=r"(row), "=r"(hog) : "0"(row), "1"(hog));
            __asm__("addu %0,%1,%0" : "=r"(row) : "r"(modelOffset), "0"(row));
            EGSHogGetBlockByName(hog, row->name, &scratch.block);
            primary = data;
            __asm__("" : "=r"(primary) : "0"(primary));
            __asm__("addu %0,$0,$0" : "=r"(zero2));
            animation = &scratch.anim;
            __asm__ volatile("sw %0,16($sp)\n\tsw $0,20($sp)"
                           : : "r"(animation), "r"(zero2) : "memory");
            block = scratch.block;
            __asm__("" : "=r"(block) : "0"(block));
            __asm__ volatile(
                ".set\tnoreorder\n\tjal EGSAnimHMDCreate\n\taddu %3,$0,$0\n\t.set\treorder"
                : "=r"(primary), "=r"(block), "=r"(zero2), "=r"(zero3)
                : "0"(primary), "1"(block), "2"(zero2)
                : "$2", "$3", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
                  "$24", "$25", "$31", "hi", "lo", "memory");
            scratch.anim->flags |= 0x20;
        } else {
            register int32_t i __asm__("$7");
            register int32_t limit __asm__("$3") = createPlacementCount;
            register int32_t instances __asm__("$3");
            register int32_t hasPlacements __asm__("$2");
            register int32_t groups __asm__("$2");
            __asm__("slt %0,$0,%1" : "=r"(hasPlacements) : "r"(limit));
            i = 0;
            if (hasPlacements != 0) {
                register const Placement *p __asm__("$3");
                register int32_t n __asm__("$4") = limit;
                __asm__("" : "=r"(i) : "0"(i));
                p = createPlacements;
                __asm__("" : "=r"(n), "=r"(p) : "0"(n), "1"(p));
                do {
                    if (p->model == kind)
                        count++;
                    i++;
                    p++;
                } while (i < n);
            }
            __asm__ volatile("" : : "r"(i));
            groups = createGroupCount;
            i = 0;
            if (groups > 0) {
                register int32_t n __asm__("$8");
                register const Group *group __asm__("$5");
                __asm__("" : "=r"(i) : "0"(i));
                n = groups;
                __asm__("" : "=r"(n) : "0"(n));
                group = createGroups;
                do {
                    register const uint8_t *entry __asm__("$3"), *end __asm__("$4");
                    register int32_t modelCount __asm__("$4") = group->count;
                    register const uint8_t *models __asm__("$2") = group->models;
                    __asm__("" : "=r"(modelCount), "=r"(models) : "0"(modelCount), "1"(models));
                    if (modelCount != 0) {
                        entry = models;
                        __asm__ volatile("addu %0,%0,%1" : "=r"(end) : "r"(models), "0"(modelCount), "r"(entry));
                        do {
                            if (*entry == kind)
                                count += 5;
                        } while ((int32_t)(uintptr_t)++entry < (int32_t)(uintptr_t)end);
                    }
                    i++;
                    group++;
                } while (i < n);
            }
            if (count < 2)
                goto min_instances;
            instances = 5;
            if (count >= 5)
                goto create_instances;
            instances = count;
            goto create_instances;
min_instances:
            instances = 1;
create_instances:
            EGSAnimHMDCreate(data, replacement, 0, 1, &scratch.anim, instances);
        }
    } else if (extension == 'E') {
        const Placement *p = (const Placement *)((const uint8_t *)createPlacements + placementOffset);
        EGSAnimSimpleCreate(data, (void *)p->attributes, 0x01100000, &scratch.anim);
        if (aux)
            FixupEMDGameObject(aux, scratch.anim);
        FixupEMDGameObject(data, scratch.anim);
    } else {
        Placement *p = (Placement *)((uint8_t *)createPlacements + placementOffset);
        p->runtime = 0;
        EGSAnimSimpleCreate(data, p->attributes, 0x04000000, &scratch.anim);
    }

    {
        LocalAnim *placed = scratch.anim;
        if (placed) {
            register int32_t posId __asm__("$16") = (int16_t)rawId;
            register uint32_t *position __asm__("$18");
            register int32_t startId __asm__("$4");
            register uint32_t *startPosition __asm__("$5");
            __asm__("" : "=r"(posId) : "0"(posId));
            startId = posId;
            __asm__("" : "=r"(startId) : "0"(startId));
            position = scratch.position;
            __asm__("" : "=r"(position) : "0"(position), "r"(startId));
            __asm__("move %0,%1" : "=r"(startPosition) : "r"(position), "r"(startId));
            frame = placed->frame;
            placed->id = rawId + 8192;
            startPositionById(startId, startPosition);
            EGSFrameSetPosition(frame, 0, position);
            readMatrixById(posId, &scratch.matrix);
            EGSFrameSetRotationMatrix(frame, 0, &scratch.matrix);
            EGSFrameUpdateHierarchy(frame);
            flags = createModels[kind].flags;
            if (flags & 1) {
                scratch.anim->display_flags |= 0x20;
                scratch.anim->model->model_flags |= 0x8000;
            } else if (flags & 2) {
                scratch.anim->extra_flags |= 1;
            }
            if (createModels[kind].flags & 4)
                scratch.anim->extra_flags |= 8;
        }
    }

    goto store_model;
no_model:
    __asm__ volatile ("sw $0,%0" : "=m"(scratch.anim));
store_model:
    __asm__ volatile ("" : : "m"(scratch.spillSpace[1]));
    object->anim = scratch.anim;
    if (object->anim && aux) {
        object->anim->model->model_aux = aux;
        object->anim->display_flags |= 8;
    }
    object->runtime_state = createPlacements[object->placement].runtime_state;
exit:
    return;
}
