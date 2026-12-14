#include "sf/recovered.h"

void PlayerInit(uint8_t *object, uint32_t *animationOutput)
{
    typedef struct {
        uint8_t *actor;
        uint8_t state[0x558];
    } PlayerSlot;
    typedef struct {
        uint8_t prefix[8];
        uint32_t flags;
        int32_t reserved_0c;
        uint32_t tick;
        int32_t reserved_14[5];
        uint8_t suffix[28];
    } PlayerOptions;
    typedef struct {
        uint8_t *camera;
    } ViewSlot;
    typedef struct {
        uint16_t rotation[10];
        int32_t x, y, z;
    } SpawnMatrix;
    extern PlayerSlot playerSlots[2];
    extern PlayerOptions playerOptions[2];
    extern uint8_t alternateOptions[], animationResources[];
    extern uint32_t skinResources[2], commonSkinResource, flareTextures;
    extern ViewSlot *cameraSlots[2];
    extern uint32_t levelTick;
    extern uint8_t isMultiplayer, flightState[];
    extern const char playerModelA[], playerModelB[], defaultModel[];
    extern const char attachmentModel[], optionalModel[];
    extern uint8_t renderCamera[];
    extern uint8_t *cameraAnimationHead;
    extern int16_t cameraAnimationId;
    extern uint8_t *aiObjectInfo;
    extern uint8_t *gNPCGrenadeGobj[3];
    extern uint32_t gNPCGrenadeFrame[3];
    extern uint8_t *extraObject;
    extern uint8_t initFlagA, initFlagB, initFlagC, initFlagD;
    extern uint32_t initWord;
    extern uint32_t InitFunction_0CD00(uint8_t *);
    extern void LevelGetHMDModel(uint32_t, const char *, uint32_t *);
    extern void EGSDisplayFixupMPC(uint32_t, int32_t, int32_t);
    extern void EGSAnimHMDCreate(uint32_t, const void *, int32_t, int32_t, uint8_t **, int32_t);
    extern void GameCameraActivateAndDisplay(ViewSlot *, int32_t, uint8_t *);
    extern void EGSLensFlareInitCamera(uint8_t *, int32_t, uint32_t);
    extern void JoystickInit(int32_t);
    extern void JoystickSetFlightControls(uint8_t *, uint32_t);
    extern void EGSDisplayAddAnim(uint8_t *, uint8_t *);
    extern void CobjAddBulletCollisionBoxGobj(uint8_t *, int32_t, int32_t, int32_t);
    extern void LevelGetGameObjectMatrix(int32_t, SpawnMatrix *);
    extern void MovementGobjInit(uint8_t *, const SpawnMatrix *, int32_t, int32_t, int32_t);
    extern void MovementGobjInitCAS(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void PhysicsGobjBasicInit(uint8_t *, int32_t, int32_t);
    extern void iPlayerCollisionInit(uint8_t *);
    extern void JoystickCameraRequestCutToBehind(uint8_t *);
    extern void EGSFrameCreate(uint32_t *);
    extern void EGSAnimSimpleCreate(uint32_t, uint32_t, uint32_t, uint8_t **);
    extern void CollisionGobjBasicInit(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void InitFunction_0B4C8(uint8_t *, uint8_t *, uint32_t);
    extern void SysSoundClearCBINFO(void);
    extern void InitFunction_0C6B4(uint8_t *);
    extern void PlayerInitTail(uint8_t *);
    struct {
        SpawnMatrix spawn;
        uint32_t initialModel, secondaryModel;
        volatile int32_t adjusted[3];
        uint32_t reserved_44;
        uint32_t model, frame;
    } scratch;
    register uint8_t *actor __asm__("$18") = object;
    register uint32_t *output __asm__("$21") = animationOutput;
    register uint8_t *player __asm__("$20");
    register int32_t index __asm__("$17") = 0;
    register int32_t offset __asm__("$4") = 0;
    register int32_t playerIndex __asm__("$19");
    register int32_t primary __asm__("$16");
    uint8_t *anim;
    register uint8_t *bounds __asm__("$17");
    register int32_t savedBounds __asm__("$16");
    int32_t limit;

#define READ_PTR(ptr, offset) (*(uint8_t *volatile *)((ptr) + (offset)))
#define READ_U32(ptr, offset) (*(uint32_t *)((ptr) + (offset)))
#define READ_U16(ptr, offset) (*(uint16_t *)((ptr) + (offset)))
#define READ_ANIM(ptr) READ_PTR((ptr), 8)
#define READ_PLAYER(ptr) READ_PTR((ptr), 32)
    __asm__("" : "=r"(actor), "=r"(output), "=r"(index) : "0"(actor), "1"(output), "2"(index));
    do {
        register int32_t offsetCopy __asm__("$3") = offset;
        register uint8_t *occupant __asm__("$2");
        __asm__("" : "=r"(offsetCopy) : "0"(offsetCopy));
        occupant = ((PlayerSlot *)((uint8_t *)playerSlots + offsetCopy))->actor;
        __asm__("" : "=r"(occupant) : "0"(occupant));
        index++;
        if (occupant == 0)
            goto assign_slot;
        offset = offsetCopy + sizeof(PlayerSlot);
    } while (index < 2);
slot_ready:
    player = READ_PLAYER(actor);
    __asm__("" : "=r"(player) : "0"(player));
    READ_U32(player, 0xd8) = InitFunction_0CD00(player);
    {
        register uintptr_t other __asm__("$2") =
            (uintptr_t)player ^ (uintptr_t)&playerSlots[0];
        register uint32_t multiplayer __asm__("$3");
        __asm__("" : "=r"(other) : "0"(other));
        __asm__("lbu %0,%1" : "=r"(multiplayer) : "m"(isMultiplayer), "r"(other));
        playerIndex = other != 0;
        if (!multiplayer)
            goto single_player;
    }
    {
        register uint32_t *skin __asm__("$16");
        register uint32_t *skinBase __asm__("$3") = skinResources;
        register uint32_t skinOffset __asm__("$2");
        register PlayerOptions *options __asm__("$3");
        register uint8_t *settingsOwner __asm__("$4");
        register uint8_t *firstActor __asm__("$2");
        __asm__("" : "=r"(skinBase) : "0"(skinBase));
        __asm__("sll %0,%1,2" : "=r"(skinOffset) : "r"(playerIndex), "r"(skinBase));
        __asm__("addu %0,%1,%2" : "=r"(skin) : "r"(skinOffset), "r"(skinBase));
        LevelGetHMDModel(*skin, playerModelA, &scratch.initialModel);
        EGSDisplayFixupMPC(scratch.initialModel, playerIndex ? 15 : 14, playerIndex ? 510 : 490);
        LevelGetHMDModel(*skin, playerModelB, &scratch.secondaryModel);
        EGSDisplayFixupMPC(scratch.secondaryModel, playerIndex ? 15 : 14, playerIndex ? 510 : 490);
        EGSAnimHMDCreate(scratch.initialModel, animationResources, 0, 30,
                         (uint8_t **)(actor + 8), 0);
        READ_U32(READ_PTR(READ_ANIM(actor), 16), 36) = scratch.secondaryModel;
        READ_ANIM(actor)[10] |= 8;
        firstActor = playerSlots[0].actor;
        __asm__("lw %0,%1" : "=r"(settingsOwner) : "m"(READ_PLAYER(actor)), "r"(firstActor));
        if (actor == firstActor)
            goto first_player_options;
        options = (PlayerOptions *)alternateOptions;
        if (actor == playerSlots[1].actor)
            options = (PlayerOptions *)((uint8_t *)options + 2 * sizeof(*options));
        goto options_ready;
assign_slot:
        /* The empty-slot branch rejoins the common player initialization. */
        {
            register PlayerSlot *slot __asm__("$2") =
                (PlayerSlot *)((uint8_t *)playerSlots + offset);
            __asm__("" : "=r"(slot) : "0"(slot));
            ((PlayerSlot *)((uint8_t *)playerSlots + offset))->actor = actor;
            *(PlayerSlot **)(actor + 32) = slot;
        }
        goto slot_ready;
first_player_options:
        options = &playerOptions[0];
options_ready:
        *(PlayerOptions **)(settingsOwner + 0x52c) = options;
        {
            register PlayerOptions *liveOptions __asm__("$2") =
                *(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c);
            __asm__("" : "=r"(liveOptions) : "0"(liveOptions));
            liveOptions->reserved_0c = 0;
        }
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->tick = levelTick;
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->reserved_14[0] = 0;
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->reserved_14[3] = 0;
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->reserved_14[4] = 0;
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->reserved_14[2] = 0;
        (*(PlayerOptions *volatile *)(READ_PLAYER(actor) + 0x52c))->reserved_14[1] = 0;
        READ_U16(READ_PTR(actor, 24), 14) = 0;
        goto model_ready;
    }
single_player:
    LevelGetHMDModel(commonSkinResource, defaultModel, (uint32_t *)(READ_PLAYER(actor) + 56));
    EGSAnimHMDCreate(READ_U32(READ_PLAYER(actor), 56), animationResources, 0, 30,
                     (uint8_t **)(actor + 8), 0);

model_ready:
    READ_U16(READ_ANIM(actor), 20) = READ_U16(actor, 2) + 8192;
    bounds = READ_PTR(READ_ANIM(actor), 16);
    __asm__("" : "=r"(bounds) : "0"(bounds));
    savedBounds = READ_U32(bounds, 24);
    READ_U32(bounds, 24) = 32;
    {
        register uint8_t *boundsForInit __asm__("$4") = READ_PTR(READ_ANIM(actor), 16);
        /* The low half of the previous extent is preserved across InitBxv. */
        __asm__ volatile(".set\tnoreorder\n\tjal InitBxv\n\tsll %0,%0,16\n\t.set\treorder"
                : "=r"(savedBounds)
                : "0"(savedBounds), "r"(boundsForInit), "m"(READ_U32(bounds, 24))
                : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13",
                  "$14", "$15", "$24", "$25", "$31", "hi", "lo", "memory");
    }
    __asm__ volatile("sra %0,%0,16" : "=r"(savedBounds) : "0"(savedBounds) : "memory");
    READ_U32(bounds, 24) = savedBounds;
    {
        register uint32_t cameraOffset __asm__("$2");
        register uint8_t *viewOwner __asm__("$3");
        __asm__("sll %0,%1,2" : "=r"(cameraOffset) : "r"(playerIndex), "r"(savedBounds));
        viewOwner = READ_PLAYER(actor);
        *(ViewSlot **)(viewOwner + 0xe0) = *(ViewSlot **)((uint8_t *)cameraSlots + cameraOffset);
    }
    GameCameraActivateAndDisplay(*(ViewSlot **)(READ_PLAYER(actor) + 0xe0), 1, actor);
    EGSCameraSetReferenceAnim((*(ViewSlot **)(READ_PLAYER(actor) + 0xe0))->camera,
                              (const uint32_t *)READ_ANIM(actor));
    EGSLensFlareInitCamera((*(ViewSlot **)(READ_PLAYER(actor) + 0xe0))->camera, 4, flareTextures);
    JoystickInit(playerIndex);
    {
        register PlayerOptions *options __asm__("$16");
        register uint32_t offset __asm__("$2");
        register PlayerOptions *base __asm__("$3");
        uint32_t device, slot;
        __asm__("sll %0,%1,4" : "=r"(offset) : "r"(playerIndex));
        offset += playerIndex;
        offset <<= 2;
        __asm__("" : "=r"(offset) : "0"(offset));
        base = playerOptions;
        __asm__("addu %0,%1,%2" : "=r"(options) : "r"(offset), "r"(base));
        device = 4;
        if (((PlayerOptions volatile *)options)->flags & 0x400)
            device = 3;
        __asm__("sll %0,%1,2" : "=r"(slot) : "r"(playerIndex), "r"(device));
        EGSDeviceControllerVibrate(device, slot, 0, 0);
        JoystickSetFlightControls(actor, (options->flags >> 9) & 1);
        __asm__("sll %0,%1,1" : "=r"(offset) : "r"(playerIndex));
        offset += playerIndex;
        offset <<= 4;
        offset += playerIndex;
        flightState[offset * 28 + 1] = (options->flags >> 11) & 1;
    }
    EGSDisplayAddAnim(renderCamera, READ_ANIM(actor));
    {
        register uint8_t *current __asm__("$3") = READ_ANIM(actor);
        register uint8_t *head __asm__("$2");
        __asm__("lw %0,%1" : "=r"(head) : "m"(cameraAnimationHead), "r"(current));
        anim = current;
        if (anim == head) {
            cameraAnimationId = -1;
        } else {
            register int32_t disabled __asm__("$2") = -1;
            __asm__("" : "=r"(disabled) : "0"(disabled));
            ((int8_t *)anim)[22] = disabled;
        }
    }
    CobjAddBulletCollisionBoxGobj(actor, 1, 0, 0);
    CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)actor, 1, 0, 1, 0);
    *output = READ_U32(READ_ANIM(actor), 12);
    LevelGetGameObjectMatrix((int16_t)READ_U16(actor, 2), &scratch.spawn);
    {
        register uint8_t *subject __asm__("$4") = actor;
        register SpawnMatrix *matrix __asm__("$5") = &scratch.spawn;
        register int32_t relative __asm__("$6") = 0, heading __asm__("$7") = 0;
        register int32_t x __asm__("$3");
        register int32_t y __asm__("$2");
        register int32_t z __asm__("$8");
        __asm__("lw %0,%1" : "=r"(x) : "m"(scratch.spawn.x),
                "r"(subject), "r"(matrix), "r"(relative), "r"(heading));
        __asm__("lw %0,%1" : "=r"(y) : "m"(scratch.spawn.y), "r"(x));
        __asm__("lw %0,%1" : "=r"(z) : "m"(scratch.spawn.z), "r"(y));
        primary = 1;
        __asm__("" : "=r"(primary) : "0"(primary), "r"(z));
        __asm__("" : "=r"(y) : "0"(y), "r"(primary));
        scratch.adjusted[1] = y;
        y += 105;
        scratch.adjusted[0] = x;
        scratch.adjusted[2] = z;
        scratch.adjusted[1] = y;
        *(volatile int32_t *)&scratch.spawn.x = x;
        *(volatile int32_t *)&scratch.spawn.y = y;
        *(volatile int32_t *)&scratch.spawn.z = z;
        MovementGobjInit(subject, matrix, relative, heading, primary);
    }
    MovementGobjInitCAS(actor, 30144, 99584, 4096, 3686, 1433, primary);
    PhysicsGobjBasicInit(actor, 4096, 1);
    iPlayerCollisionInit(actor);
    JoystickCameraRequestCutToBehind(actor);
    LevelGetModel((uint32_t)(uintptr_t)attachmentModel, &scratch.model);
    limit = actor == playerSlots[0].actor ? 4 : 1;
    for (index = 0; index < limit; index++) {
        uint8_t *attachment = (uint8_t *)(uintptr_t)EGSMemMalloc(40);
        EGSFrameCreate(&scratch.frame);
        EGSAnimSimpleCreate(scratch.model, scratch.frame, 0x04010000,
                            (uint8_t **)(attachment + 8));
        READ_U32(READ_ANIM(attachment), 24) = 0;
        READ_ANIM(attachment)[9] = 17;
        READ_U32(READ_ANIM(attachment), 24) = 0;
        READ_U32(attachment, 12) = 0;
        MovementGobjInit(attachment, &scratch.spawn, 0, 0, 0);
        PhysicsGobjBasicInit(attachment, 4096, 1);
        CollisionGobjBasicInit(attachment, -32767, 409, 3993, -1, -1);
        READ_PTR(attachment, 12)[258] = 5;
        READ_U16(attachment, 2) = 666;
        attachment[38] = 9;
        attachment[0] = 1;
        READ_U32(attachment, 16) = 0;
        READ_U32(attachment, 4) = 22;
        if (index == 0) {
            InitFunction_0B4C8(READ_PLAYER(actor) + 4, attachment, scratch.frame);
        } else {
            register uint32_t frame __asm__("$3") = scratch.frame;
            register uint32_t attachmentOffset __asm__("$2");
            __asm__("sll %0,%1,2" : "=r"(attachmentOffset) : "r"(index), "r"(frame));
            __asm__("sw %1,%0" : "=m"(*(uint8_t **)((uint8_t *)gNPCGrenadeGobj + attachmentOffset - 4))
                    : "r"(attachment));
            __asm__("sw %1,%0" : "=m"(*(uint32_t *)((uint8_t *)gNPCGrenadeFrame + attachmentOffset - 4))
                    : "r"(frame));
            attachment[37] = index - 1;
        }
    }
    LevelGetModel((uint32_t)(uintptr_t)optionalModel, &scratch.model);
    if (scratch.model != 0) {
        register uint8_t *extra __asm__("$2") = (uint8_t *)(uintptr_t)EGSMemMalloc(40);
        register uint32_t model __asm__("$4") = scratch.model;
        register uint32_t frame __asm__("$5") = READ_U32(READ_ANIM(actor), 12);
        register uint32_t mode __asm__("$6") = 0x04010000;
        __asm__("" : "=r"(extra), "=r"(model), "=r"(frame), "=r"(mode)
                : "0"(extra), "1"(model), "2"(frame), "3"(mode));
        *(uint8_t *volatile *)&extraObject = extra;
        __asm__("" : "=r"(extra) : "0"(extra), "m"(extraObject));
        EGSAnimSimpleCreate(model, frame, mode, (uint8_t **)(extra + 8));
        READ_U32(READ_ANIM(extraObject), 24) = 0;
        READ_ANIM(extraObject)[9] = 17;
        READ_U32(READ_ANIM(extraObject), 24) = 0;
    }
    {
        register int32_t id __asm__("$3") = (int16_t)READ_U16(actor, 2);
        register uint32_t stride __asm__("$2");
        register uint8_t *table __asm__("$3");
        register int32_t enabled __asm__("$2");
        __asm__("" : "=r"(id) : "0"(id));
        __asm__ volatile("sb $0,%0" : "=m"(actor[39]) : "r"(id));
        stride = id * 19;
        __asm__("" : "=r"(stride) : "0"(stride), "m"(actor[39]));
        table = aiObjectInfo;
        __asm__("" : "=r"(table) : "0"(table));
        __asm__("sll %0,%0,2" : "=r"(stride) : "0"(stride), "r"(table));
        __asm__("addu %0,%0,%1" : "=r"(table) : "r"(stride), "0"(table));
        *(uint8_t *volatile *)(actor + 24) = table + 56;
        __asm__("addiu %0,$0,1" : "=r"(enabled) : "m"(*(uint8_t **)(actor + 24)));
        actor[38] = enabled;
    }
    initFlagA = 0;
    initFlagB = 0;
    initWord = 0;
    initFlagC = 0;
    SysSoundClearCBINFO();
    initFlagD = 0;
    InitFunction_0C6B4(actor);
    player[268] = 0;
    PlayerInitTail(actor);
#undef READ_PLAYER
#undef READ_ANIM
#undef READ_U16
#undef READ_U32
#undef READ_PTR
}
