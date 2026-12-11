#include "sf/recovered.h"

void OBJ_PARA_1B74(uint8_t *object, int32_t activate)
{
#define OBJECT_ID(obj) (*(int16_t *)((obj) + 2))
#define OBJECT_RECORD(id) (gameObjectsInfo + (id) * 76)
#define MOVE(obj) (*(uint8_t **)((obj) + 12))
#define FRAME(obj) (*(SfFrame **)(*(uint8_t **)((obj) + 8) + 12))
    typedef struct ParaListNode {
        uint8_t *object;
        uint32_t previous;
        struct ParaListNode *next;
    } ParaListNode;
    typedef struct {
        int32_t x, y, z, pad;
    } ParaTransform;
    extern SfAddress D_8011F644, D_8011F67C;
    extern uint8_t *gPlayerInfo, *sf_gPlayer2Info;
    extern void MovementGobjTeleport(uint8_t *, int *);
    extern void movementExecuteResetFunction_ByRotation(void (*)(char *, void *), char *, int *, int *);
    extern void MovementGobjAttachToParent(uint8_t *, uint8_t *);
    extern void MovementAddGobj(uint8_t *);
    extern void EGSFrameUpdateHierarchy(SfFrame *);
    extern void JoystickCameraRequestCutToBehind(char *);
    extern void OBJ_PARA_2524(uint8_t *, int32_t, uint8_t);
    register uint8_t *actor __asm__("$19") = object;
    register int32_t enable __asm__("$20");
    register uint8_t *chute __asm__("$18");
    ParaTransform position, rotation;
    register ParaListNode *chosen __asm__("$5");
    register uint8_t *owner __asm__("$2");
    register ParaListNode *node __asm__("$4");

    __asm__ ("" : "=r"(actor) : "0"(actor));
    if (!MOVE(actor))
        return;
    enable = activate;
    __asm__ ("" : "=r"(enable) : "0"(enable));
    owner = 0;
    __asm__ ("" : "=r"(owner) : "0"(owner) : "memory");
    node = (ParaListNode *)(uintptr_t)D_8011F644;
    __asm__ ("" : "=r"(node) : "0"(node));
    chosen = 0;
    for (; node; node = node->next) {
        int32_t link;
        if (owner == actor)
            break;
        link = *(int32_t *)(OBJECT_RECORD(OBJECT_ID(node->object)) + 48);
        owner = link == -1 ? 0 : (uint8_t *)(uintptr_t)gGobjArray[link];
        if (owner == actor || (!owner && !chosen))
            chosen = node;
    }
    if (!chosen)
        return;

    chute = chosen->object;
    EGSListRemove(&D_8011F644, (SfListNode *)chosen);
    EGSListAdd(&D_8011F67C, (SfAddress)(uintptr_t)chute);

    if (*(int32_t *)(OBJECT_RECORD(OBJECT_ID(chute)) + 48) == -1) {
        register void (*teleport)(char *, void *) __asm__("$16") =
            (void (*)(char *, void *))MovementGobjTeleport;
        __asm__ ("" : "=r"(teleport) : "0"(teleport));
        movementExecuteResetFunction_ByRotation(teleport, (char *)actor, 0, 0);
        position.x = 0;
        position.y = 288;
        position.z = 0;
        EGSFrameTransformPoint((uint32_t *)&position, FRAME(actor), 0, (uint32_t *)&position);
        rotation = *(const ParaTransform *)(MOVE(actor) + 128);
        movementExecuteResetFunction_ByRotation(teleport, (char *)chute, &position.x, &rotation.x);
    } else {
        register void (*teleport)(char *, void *) __asm__("$17");
        movementExecuteResetFunction_ByRotation((void (*)(char *, void *))MovementGobjTeleport,
                                               (char *)chute, 0, 0);
        rotation = *(const ParaTransform *)(MOVE(chute) + 128);
        if (actor == gPlayerInfo || actor == sf_gPlayer2Info)
            rotation.x = 284;
        teleport = (void (*)(char *, void *))MovementGobjTeleport;
        __asm__ ("" : "=r"(teleport) : "0"(teleport));
        movementExecuteResetFunction_ByRotation(teleport, (char *)chute, 0, &rotation.x);
        position.x = 0;
        position.y = -288;
        position.z = 0;
        EGSFrameTransformPoint((uint32_t *)&position, FRAME(chute), 0, (uint32_t *)&position);
        movementExecuteResetFunction_ByRotation(teleport, (char *)actor, &position.x, &rotation.x);
        if (actor == gPlayerInfo || actor == sf_gPlayer2Info)
            JoystickCameraRequestCutToBehind((char *)actor);
    }

    MovementGobjAttachToParent(actor, chute);
    EGSFrameUpdateHierarchy(FRAME(chute));
    {
        register uint32_t flags __asm__("$2");
        register uint32_t mask __asm__("$3");
        register uint8_t *movement __asm__("$4") = MOVE(actor);
        __asm__ volatile ("" : "=r"(movement) : "0"(movement) : "memory");
        flags = *(volatile uint32_t *)(movement + 260);
        __asm__ volatile ("" : "=r"(flags) : "0"(flags) : "memory");
        mask = ~0x200u;
        __asm__ ("" : "=r"(mask) : "0"(mask), "r"(flags));
        flags &= mask;
        __asm__ ("" : "=r"(flags) : "0"(flags));
        *(uint32_t *)(movement + 260) = flags;
        __asm__ ("" : : : "memory");
    }
    {
        register uint32_t shouldActivate __asm__("$2") = (uint8_t)enable;
        __asm__ ("" : "=r"(shouldActivate) : "0"(shouldActivate) : "memory");
        if (shouldActivate) {
            chute[1] |= 0x80;
            MovementAddGobj(chute);
        } else {
            chute[1] &= ~0x80;
        }
    }
    {
        int32_t id = OBJECT_ID(chute);
        SysPostMessage(5, 4, id, id, 0, 0, 0, 0);
        id = OBJECT_ID(chute);
        SysPostMessage(9, 4, id, id, 0, 0, 0, 0);
    }
    if (actor[38] == 2) {
        uint8_t *records = gameObjectsInfo;
        *(int32_t *)(records + OBJECT_ID(chute) * 76 + 44) =
            *(int32_t *)(records + OBJECT_ID(actor) * 76 + 44);
        *(int16_t *)(records + OBJECT_ID(chute) * 76 + 40) = 64;
        OBJ_PARA_2524(chute, 2, 0);
    }
#undef FRAME
#undef MOVE
#undef OBJECT_RECORD
#undef OBJECT_ID
}
