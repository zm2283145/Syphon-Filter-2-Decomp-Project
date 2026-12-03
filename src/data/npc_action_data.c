/* NPC action descriptors. Retail .data 0x80114DD8-0x80114EE0.
 * Names from the prototype SYPHON.MAP; pointer targets use prototype MAP names of
 * the routines/objects placed in retail, otherwise func_/D_ placeholders; struct layouts
 * are authored from the bytes. */

typedef struct NPCActionDescriptor {
    int field0;
    void *field1;
    int field2;
} NPCActionDescriptor;

extern void NPCShoot();
extern void NPCKneel();
extern void NPCStand();
extern void NPCSwitch();
extern void NPCOpenDoor();
extern void NPCOpenDoorMessage();
extern void NPCPointActionThrowGrenade();
extern void NPCRollTowardPath();
extern void NPCRollAwayFromPath();
extern void NPCWalkToPoint();
extern void NPCStrafeTowardPath();
extern void NPCStrafeAwayFromPath();
extern void NPCGoToSafePoint();
extern void NPCGoFromSafePoint();
extern void NPCPeekStart();
extern void NPCPeekStop();

NPCActionDescriptor NPCActionData[22] = {
    { 0, 0, 0 },
    { 0, NPCKneel, 0 },
    { 0, NPCStand, 0 },
    { 0, NPCRollTowardPath, 0 },
    { 0, NPCRollAwayFromPath, 0 },
    { 0, NPCStrafeTowardPath, 0 },
    { 0, NPCStrafeAwayFromPath, 0 },
    { 0, NPCGoToSafePoint, 0 },
    { 0, NPCGoFromSafePoint, 0 },
    { 0, NPCShoot, 0 },
    { 0, NPCPointActionThrowGrenade, 0 },
    { 61, 0, 0 },
    { 0, NPCSwitch, 0 },
    { 0, NPCOpenDoor, 0 },
    { 0, NPCOpenDoorMessage, 0 },
    { 22, 0, 0 },
    { 0, NPCWalkToPoint, 0 },
    { 38, 0, 0 },
    { 0, NPCPointActionThrowGrenade, 0 },
    { 84, 0, 0 },
    { 0, NPCPeekStart, 0 },
    { 0, NPCPeekStop, 0 },
};
