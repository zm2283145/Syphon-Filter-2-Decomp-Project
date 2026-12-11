#include "sf/recovered.h"

/* Bulk sweep round 8: INIT.OVL routines. Each is compiled with plain gcc-2.7.2-psx and checked against its retail file
 * offset and SHA-256. Calls between routines in this file go through their numeric aliases, as in the retail link. */

/* SetupTextures: January SYPHON.MAP name. Picks the interface hog (gINTRFACEHog when name[8] is 0x49), creates and
 * loads every texture block, then runs the interface sprite setup or the two-step hog setup by level name. */
void SetupTextures(char *name) {
    extern uint8_t gINTRFACEHog[];
    extern uint8_t D_80190418[];
    extern char D_80158B28[];
    extern char D_80158B3C[];
    extern uint8_t D_80114678[];
    extern void EGSTextureCreate(void *);
    extern void EGSTextureLoad(void *);
    extern void SpriteSetupInterface(SfHog *);
    extern void func_80165FA8(SfHog *, int32_t, void *);
    extern void func_80166100(SfHog *);
    uint8_t pad[0x20];
    uint32_t tex[12];
    SfHog hog;

    int32_t n, i;
    SfHog *hp;
    if ((uint8_t)name[8] == 0x49) {
        (hog).header = (SfAddress)gINTRFACEHog;
    } else {
        (hog).header = (SfAddress)D_80190418;
    }
    hp = &hog;
    n = EGSHogGetBlockCount(hp);
    for (i = 0; i < n; i++) {
        EGSHogGetBlock(hp, i, (SfAddress *)&tex);
        EGSTextureCreate(&tex);
        EGSTextureLoad(&tex);
    }
    if (strcmp(name, D_80158B28) == 0) {
        SpriteSetupInterface(hp);
    } else if (strcmp(name, D_80158B3C) == 0) {
        func_80165FA8(hp, 3, D_80114678);
        func_80166100(hp);
    }
}

/* iObjectInitCleanupAssociatedFireData: January SYPHON.MAP name. Empties up to seven associated-fire lists, then
 * resets every path-driven type-7 object to its first point and its vehicle animation state. */
void iObjectInitCleanupAssociatedFireData(void) {
    typedef struct { int16_t count; int16_t pad[15]; SfAddress lists[8]; } ListSet;
    extern ListSet D_80168AA8;
    extern int32_t gLevelGameObjCount;
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern void ObjectVehicleAnimDisplayState(uint8_t *, int32_t);
    int32_t i, n; SfListNode *node, *next; uint8_t *o;
    { int32_t m = 7; n = D_80168AA8.count; if (n > m) n = m; }
    for (i = 0; i < n; i++) {
        node = (SfListNode *)D_80168AA8.lists[i];
        while (node != 0) {
            next = (SfListNode *)node->next;
            EGSListRemove(&D_80168AA8.lists[i], node);
            node = next;
        }
    }
    for (i = 0; i < gLevelGameObjCount; i++) {
        o = (uint8_t *)gGobjArray[i];
        if (o[0x26] == 7 && (o[1] & 0x80)) {
            PathSetPositionToPoint(o, 0);
            if (*(uint16_t *)(gameObjectsInfo + *(int16_t *)(o + 2) * 0x4C + 0x4A) & 4) {
                ObjectVehicleAnimDisplayState(o, 0);
            }
        }
    }
}

/* iAssociateFireWithObject: January SYPHON.MAP name. Raises the fire level of every object on the source fire list and
 * links them to the object, then walks the fire chain and computes each object fire offset once. */
void iAssociateFireWithObject(int32_t level, uint8_t *obj, uint8_t *src) {
    typedef struct { int32_t model; uint8_t pad04[0x44]; int16_t fireLink; int16_t pad4A; } GOInfoT;
    typedef struct { uint8_t f0; uint8_t f1; int16_t id; uint32_t w4; } GobjHdrT;
    typedef struct { int16_t count; int16_t pad[15]; SfAddress lists[8]; } ListSet;
    extern ListSet D_80168AA8;
    extern void iCalcOffsetOfFireFromObject(uint8_t *, uint8_t *);
    SfListNode *node;
    uint8_t *o;
    int32_t id;
    uint32_t w = *(uint32_t *)(src + 4);
    if (((w & 0xF000) >> 12) < level) {
        w &= 0xFF;
        if (level >= 8) {
            level = 7;
        }
        for (node = (SfListNode *)D_80168AA8.lists[w]; node != 0; node = (SfListNode *)node->next) {
            o = (uint8_t *)node->value;
            ((GOInfoT *)gameObjectsInfo)[((GobjHdrT *)o)->id].fireLink = ((GobjHdrT *)obj)->id;
            ((GobjHdrT *)o)->w4 = (((GobjHdrT *)o)->w4 & 0xFFFF0FFF) | ((level << 12) & 0xF000);
        }
        id = *(int16_t *)(obj + 2);
        do {
            obj = (uint8_t *)gGobjArray[id];
            if (!(obj[0x27] & 2)) {
                obj[0x27] |= 2;
                iCalcOffsetOfFireFromObject(obj, src);
            }
            id = *(int16_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x48);
        } while (id != -1);
    }
}

/* iFinishElevatorDoorsInit: January SYPHON.MAP name. Walks the chained door objects of an elevator and marks each
 * linked door as closed and hidden. */
void iFinishElevatorDoorsInit(uint8_t *obj) {
    typedef struct { uint8_t b0 : 1; uint8_t r0 : 7; uint8_t count : 7; uint8_t flag : 1; } ElevatorDoorBits;
    int32_t i;
    uint8_t *o, *p;
    i = *(int16_t *)(obj + 2);
    for (i = *(int32_t *)(gameObjectsInfo + i * 0x4C + 0x30); i != -1; i = *(int32_t *)(gameObjectsInfo + i * 0x4C + 0x30)) {
        o = (uint8_t *)gGobjArray[i];
        if (o[0x26] != 8 || !(o[1] & 0x80)) break;
        ((ElevatorDoorBits *)o)->b0 = 1;
        ((ElevatorDoorBits *)o)->count = 0;
        (*(uint8_t **)(o + 8))[0xA] |= 0x40;
    }
}

/* ELEVATORObjInit: January SYPHON.MAP name. Sets object type 0xC, initialises the model and path when present, and
 * records the path point count in byte +1. */
void ELEVATORObjInit(uint8_t *obj, int32_t unusedKind) {
    extern uint8_t *gameObjectsModelInfo;
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(uint8_t *, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    extern int32_t PathGetNumPoints(uint8_t *);
    
    (void)unusedKind;
    obj[0x26] = 0xC;
    if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C) * 0x14 + 4) != 0) {
        InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        (*(uint8_t **)(obj + 8))[0xB] &= 0xFE;
        *(int32_t *)(*(uint8_t **)(*(uint8_t **)(obj + 8) + 0x10) + 0x14) = 0xA6;
        GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(uint8_t **)(obj + 8) + 0xC, 0);
        PathSetupEX(obj, 1);
        if (*(int32_t *)(obj + 0xC) != 0) {
            obj[1] |= 0x80;
            PathSetPositionToPoint(obj, 0);
            obj[1] &= 0x80;
            obj[1] |= (obj[1] & 0x80) ? (PathGetNumPoints(obj) & 0x7F) : 1;
            goto store;
        }
    }
    obj[1] &= 0x7F;
store:
    *(int32_t *)(obj + 4) = 0;
    obj[0] &= 0x45;
    obj[0x27] |= 4;
}

/* Creates the animated model for a gobj from a level model name and its X-prefixed variant, places it at the object
 * start position and matrix, and attaches the secondary model when present. */
void sf_func_80160F74(int16_t id, char *name) {
    extern void EGSFrameSetRotationMatrix(void *, int32_t, void *);
    extern void EGSFrameUpdateHierarchy(void *);
    extern void EGSAnimSimpleCreate(int32_t, uint8_t *, int32_t, uint8_t **);
    extern void LevelGetGameObjectStartPosition(int32_t, SfVector3Words12 *);
    extern void LevelGetGameObjectMatrix(int32_t, void *);
    uint8_t *obj = (uint8_t *)gGobjArray[id];
    char buf[0x10];
    int32_t m[8];
    SfOffset4 pos;
    uint32_t model, model2;
    uint8_t *anim;
    strcpy(buf, name);
    buf[0] = 'X';
    LevelGetModel((uint32_t)name, &model);
    LevelGetModel((uint32_t)buf, &model2);
    if (model != 0) {
        uint8_t *info = gameObjectsInfo + id * 0x4C;
        *(int32_t *)(info + 0x24) = 0;
        EGSAnimSimpleCreate(model, info + 4, 0x4010000, &anim);
        if (anim != 0) {
            uint8_t *frame;
            *(int32_t *)(anim + 0x18) = 0;
            anim[9] = 0x11;
            frame = *(uint8_t **)(anim + 0xC);
            *(int16_t *)(anim + 0x14) = id + 0x2000;
            LevelGetGameObjectStartPosition(id, (void *)&pos);
            EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)&pos);
            LevelGetGameObjectMatrix(id, m);
            EGSFrameSetRotationMatrix((void *)frame, 0, (void *)m);
            EGSFrameUpdateHierarchy((void *)frame);
        }
    } else {
        anim = 0;
    }
    *(uint8_t **)(obj + 8) = anim;
    if (anim != 0 && model2 != 0) {
        *(int32_t *)(*(uint8_t **)(anim + 0x10) + 0x24) = model2;
        (*(uint8_t **)(obj + 8))[0xA] |= 8;
    }
    *(uint8_t **)(obj + 0x18) = gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x38;
}

/* PICKUPObjInit: January SYPHON.MAP name. Sets object type 0xA, resolves the pickup data ids, and either initialises
 * the model or creates the weapon crate model by name. */
void PICKUPObjInit(uint8_t *obj, int32_t kind) {
    extern uint8_t *gameObjectsModelInfo;
    extern void func_80160E64(void);
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void func_8015E4E8(uint8_t *, int32_t);
    extern void func_80160F74(int16_t id, char *name);
    extern uint8_t D_8012F624[][0x24];
    extern char D_80158BA4[];
    int16_t bit6;
    int16_t dataId;
    bit6 = 0;
    dataId = 0;
    obj[0x26] = 0xA;
    if (*(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x24) != 0) {
        if (kind != 0x49) {
            func_80160E64();
            PickupSetDataIDs(obj[1], (uint16_t *)&bit6, (uint16_t *)&dataId);
        }
        *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x24) = 0;
    }
    if (kind != 0x47) {
        if (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C) * 0x14 + 4) != 0) {
            InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
            (*(uint8_t **)(obj + 8))[9] = 0x40;
            func_8015E4E8(obj, 0x60);
            if (kind == 0x49) {
                (*(uint8_t **)(obj + 8))[0xB] |= 0x40;
            }
        }
    } else {
        func_80160F74(*(int16_t *)(obj + 2), dataId != 0 ? *(char **)D_8012F624[dataId] : D_80158BA4);
        if (bit6 == 1) {
            *(int16_t *)(*(uint8_t **)(obj + 8) + 0x16) = 0x40;
        }
    }
    obj[0] &= 0xDB;
    *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) = 0x7FFF;
}

/* SWITCHObjInit: January SYPHON.MAP name. Sets object type 0xD and the switch mode bits by kind, then registers switch
 * targets and the minimum collision box when a model exists. */
void SWITCHObjInit(uint8_t *obj, int32_t type) {
    extern uint8_t *gameObjectsModelInfo;
    extern uint8_t InitGlobal_8012C7D8[];
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void TargetInitGobj(uint8_t *, uint8_t *, int32_t);
    extern void ObjectMakeMinimumBox(uint8_t *, int32_t, int32_t, int32_t);
#define HASMODEL(o) (**(uint8_t **)(gameObjectsModelInfo + *(int32_t *)(gameObjectsInfo + *(int16_t *)((o) + 2) * 0x4C) * 0x14 + 4) != 0)
    if (HASMODEL(obj)) {
        InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
    }
    obj[0x26] = 0xD;
    obj[0] &= 0x5B;
    obj[1] &= 0xF8;
    if (type == 0x56 || type == 0x57 || type == 0x59) {
        obj[1] |= 2;
    } else {
        obj[1] |= 3;
    }
    obj[0] &= 0xEF;
    if (HASMODEL(obj)) {
        if (type == 0x5A) {
            TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
        } else {
            if (type == 0x55 || type == 0x58 || type == 0x59) {
                TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
            }
            obj[0x24] |= 0x80;
            *(int16_t *)(*(uint8_t **)(obj + 0x18) + 6) = *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) = 0x7FFF;
        }
        ObjectMakeMinimumBox(obj, 0x20, 0x20, 0x10);
    }
#undef HASMODEL
}

/* TGTObjInit: January SYPHON.MAP name. Sets object type 3, registers the target, and applies per-kind movement,
 * physics, collision and display flags. */
void TGTObjInit(uint8_t *obj, int32_t type) {
    extern uint8_t InitGlobal_8012C7D8[];
    extern void InitCallee_8015BB50(int32_t, int32_t);
    extern void TargetInitGobj(uint8_t *, uint8_t *, int32_t);
    extern void ObjectMakeMinimumBox(uint8_t *, int32_t, int32_t, int32_t);
    extern void PathSetupEX(uint8_t *, int32_t);
    extern void MovementGobjInit(uint8_t *, int32_t, int32_t, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, int32_t, int32_t);
    extern void CollisionGobjBasicInit(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    InitCallee_8015BB50(*(int16_t *)(obj + 2), 0);
    obj[0x26] = 3;
    TargetInitGobj(obj, InitGlobal_8012C7D8, 0);
    *(int32_t *)(obj + 0x10) = 0;
    obj[0] &= 0x37;
    ObjectMakeMinimumBox(obj, 0x10, 0x10, 0x10);
    PathSetupEX(obj, 0);
    if (type == 0x7B) {
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x7C) {
        MovementGobjInit(obj, 0, 0, 0, 0);
        PhysicsGobjBasicInit(obj, 0xAAA, 1);
        CollisionGobjBasicInit(obj, *(int32_t *)(*(uint8_t **)(obj + 0xC) + 4), 0x666, 0x1000, 0x800, 0);
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x20 || type == 0x21) {
        if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(obj + 2) * 0x4C + 0x4A) == 1) {
            (*(uint8_t **)(obj + 8))[8] |= 8;
        } else {
            (*(uint8_t **)(obj + 8))[9] = 0x40;
        }
        obj[0x24] |= 0x80;
    } else if (type == 0x1F) {
        obj[0] &= 0xFD;
        obj[1] &= 0x80;
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    } else if (type == 0x7D) {
        obj[1] |= 0x80;
    } else if (type == 0x5D) {
        (*(uint8_t **)(obj + 8))[8] |= 8;
        obj[1] &= 0x80;
        if (*(int32_t *)(obj + 0xC) != 0) {
            obj[1] |= 0x80;
        }
    } else {
        (*(uint8_t **)(obj + 8))[9] = 0x40;
        obj[0x24] |= 0x80;
    }
}

/* iFinishGobjInit: January SYPHON.MAP name. Dispatches the second-stage init for a gobj by object type and kind
 * (crates, doors, vehicles, elevators, switches, beacons, multi-state objects). */
void iFinishGobjInit(uint8_t *obj, int32_t kind) {
    extern void func_80161254(uint8_t *object);
    extern void UseObjectTeleportCameraSetup(uint8_t *object);
    extern void iFinishVehicleSubPartInit(uint8_t *object);
    extern void func_8015EBB8(uint8_t *object);
    extern void func_8015EF1C(uint8_t *object);
    extern void iFinishVehicleInit(uint8_t *object);
    extern void func_801609B8(uint8_t *object);
    extern void iObjMultiStateInit(uint8_t *object);
    extern void iFinishBeaconLightInit(uint8_t *object);
    extern void InitFunction_077E8(uint8_t *object);
    extern void func_8015F6EC(uint8_t *object);
    if (kind == 0x49) {
        func_80161254(obj);
        UseObjectTeleportCameraSetup(obj);
    } else if (obj[0x26] == 0xA) {
        iFinishWeaponCrateInit(obj, kind);
    } else if (obj[0x26] == 8 && kind != 0xF) {
        iFinishDoorInit(obj);
    } else if (obj[0x26] == 0xE || kind == 0x20 || kind == 0x21) {
        iFinishVehicleSubPartInit(obj);
    } else if (obj[0x26] == 5) {
        func_8015EBB8(obj);
    } else if (kind == 9) {
        func_8015EF1C(obj);
    } else if (obj[0x26] == 7) {
        iFinishVehicleInit(obj);
    } else if (kind == 0x40) {
        func_801609B8(obj);
    } else if (kind == 0x55) {
        iFinishElevatorSwitchInit(obj);
        UseObjectTeleportCameraSetup(obj);
    } else if (obj[0x26] == 0xD || obj[0x26] == 0x12) {
        if (kind != 0x56 && kind != 0x5A) {
            UseObjectTeleportCameraSetup(obj);
        } else {
            *(int32_t *)(obj + 4) = -1;
        }
    } else if (kind == 0x29) {
        iObjMultiStateInit(obj);
    }
    if (kind == 0x63 || kind == 0x39) {
        iFinishBeaconLightInit(obj);
    } else if (kind == 0x2D || kind == 0x6A) {
        InitFunction_077E8(obj);
    } else if (obj[0x26] == 0xC) {
        func_8015F6EC(obj);
    }
}

/* NPCInit: January SYPHON.MAP name. Resets the NPC activation, generator, pop and visibility globals and initialises
 * the five movement info records. */
void NPCInit(void) {
    extern int16_t D_8011F860;
    extern int16_t D_8011F870;
    extern int16_t D_8011F874;
    extern int8_t D_8011F880;
    extern int32_t D_8011F898;
    extern uint8_t D_8011F89C;
    extern int16_t D_8011F8C8[3];
    extern int16_t D_8011F8D8;
    extern int32_t D_801348DC[11];
    extern uint8_t D_801340E8[5][0x190];
    extern int8_t NPCEndActivationFlag;
    extern int8_t NPCNumActive;
    extern int16_t NPCPopAddID;
    extern int16_t NPCPopRemoveID;
    extern int16_t aimID;
    extern int16_t bossSafeThreshold;
    extern int16_t generatedID;
    extern int16_t generatorSlotID;
    extern int32_t npcCluelessVisibilityOverride;
    extern int32_t npcCombatVisibilityOverride;
    extern int8_t npcDeathfallScreamFlag;
    extern void LOSOverride(int32_t a, int32_t b);
    extern void MovementInfoInit(void *m);
    int32_t i;
    { int32_t v = -1; for (i = 10; i >= 0; i--) { D_801348DC[i] = v; } }
    { int16_t v = -1; for (i = 2; i >= 0; i--) { D_8011F8C8[i] = v; } }

    NPCNumActive = 0;
    NPCEndActivationFlag = 0;
    aimID = -1;
    generatedID = -1;
    D_8011F898 = -0x28;
    generatorSlotID = -1;
    D_8011F870 = -1;
    D_8011F874 = -1;
    npcDeathfallScreamFlag = 0;
    D_8011F880 = 0;
    LOSOverride(0, -1);
    D_8011F89C = 0x8C;
    NPCPopRemoveID = -1;
    NPCPopAddID = -1;
    D_8011F860 = -1;
    bossSafeThreshold = 0x800;
    D_8011F8D8 = -1;
    for (i = 0; i < 5; i++) {
        MovementInfoInit(D_801340E8[i]);
    }
    npcCluelessVisibilityOverride = -1;
    npcCombatVisibilityOverride = -1;
}
