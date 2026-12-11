#include "sf/recovered.h"

void WeaponDrop(uint8_t *object, int makePickup)
{
    typedef struct {
        int16_t basis[3][3];
        int16_t pad;
        int32_t position[3];
        int32_t state;
    } DropFrame;
    typedef struct {
        uint8_t pad0[9];
        uint8_t type;
        uint8_t flags;
        uint8_t pad1;
        DropFrame *frame;
        uint32_t callback;
        uint8_t pad2[2];
        uint16_t sector;
        uint32_t state;
    } DropAnim;
    typedef struct {
        uint8_t pad0[36];
        uint16_t status;
        uint8_t pad1[4];
        uint8_t type;
        uint8_t pad2[33];
    } DropOwnerInfo;
    extern int32_t mWeaponUsed[];
    extern DropAnim *mWeaponAnimPool[];
    extern DropFrame mWeaponFramePool[];
    extern DropOwnerInfo *volatile dropObjectInfo;
    extern uint8_t *volatile dropPlayer, *volatile dropOtherPlayer;
    extern uint8_t **volatile dropDefaultCamera;
    extern uint8_t gCameraArray[];
    extern const uint8_t dropMultiplayer[];
    extern volatile uint32_t dropCallback;
    extern void EGSDisplayDeleteAnim(uint8_t *, DropAnim *);
    extern void EGSDisplayAddAnim(uint8_t *, DropAnim *);
    extern void MatrixNormal_0(DropFrame *, DropFrame *);
    extern DropAnim *sf_func_80063900(int32_t, int32_t *);
    register uint8_t *owner __asm__("$18") = object;
    int make = makePickup;
    register int32_t sectorOwner __asm__("$20") = -1;
    register int32_t i __asm__("$23") = 0;
    register int32_t *used __asm__("$19") = mWeaponUsed;
    register int32_t animOffset __asm__("$22") = 0;
    register DropFrame *frame __asm__("$17") = mWeaponFramePool;
    register int32_t frameOffset __asm__("$21") = 0;
    register DropAnim *anim __asm__("$16");
    int32_t slot;

#define WORD_AT(ptr, offset) (*(uint32_t *)((uint8_t *)(ptr) + (offset)))
#define HALF_AT(ptr, offset) (*(int16_t *)((uint8_t *)(ptr) + (offset)))
#define PTR_AT(ptr, offset) (*(uint8_t **)((uint8_t *)(ptr) + (offset)))
#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
    BIND(owner);
    BIND(make);
    BIND(sectorOwner);
    BIND(i);
    BIND(used);
    BIND(animOffset);
    BIND(frame);
    BIND(frameOffset);
    do {
        if ((uint8_t *)*used == owner) {
            uint8_t flags;
            anim = *(DropAnim **)((uint8_t *)mWeaponAnimPool + animOffset);
            flags = anim->flags;
            *(volatile uint32_t *)&anim->state = 0;
            anim->type = 17;
            *(volatile uint32_t *)&anim->state = 0;
            anim->flags = flags & ~16;
            if (!(uint8_t)make) {
                *used = -1;
                anim->frame = 0;
                EGSDisplayDeleteAnim(gCameraArray, anim);
                goto next;
            } else {
                register uint8_t **camera __asm__("$2");
                uint8_t *sector;
                if (owner == dropPlayer || owner == dropOtherPlayer) {
                    camera = *(uint8_t ***)(PTR_AT(owner, 32) + 224);
                    BIND(camera);
                } else {
                    camera = dropDefaultCamera;
                    BIND(camera);
                }
                sector = (uint8_t *)EGSDisplayGetPointSector(*camera, anim->frame->position);
                if (sector) {
                    DropFrame *source;
                    sectorOwner = HALF_AT(PTR_AT(PTR_AT(sector, 16), 32), 2);
                    *used = sectorOwner;
                    source = anim->frame;
                    *frame = *source;
                    *(int32_t *)((uint8_t *)mWeaponFramePool + frameOffset + 32) = 0;
                    anim->frame = frame;
                    frame->basis[0][0] = 0;
                    frame->basis[2][0] = 0;
                    frame->basis[1][1] = 0;
                    frame->basis[1][2] = 0;
                    MatrixNormal_0(frame, frame);
                    {
                        register int32_t offset __asm__("$2") =
                            -(HALF_AT(PTR_AT(owner, 12), 262) + 40);
                        register uint8_t *player __asm__("$2");
                        BIND(offset);
                        frame->position[1] = offset;
                        player = dropPlayer;
                        BIND(player);
                        if (owner == player)
                            goto playerSector;
                        player = dropOtherPlayer;
                        BIND(player);
                        if (owner != player)
                            goto objectSector;
playerSector:
                        anim->sector = WORD_AT(PTR_AT(owner, 32), 204);
                        goto clearStatus;
objectSector:
                        anim->sector = dropObjectInfo[HALF_AT(owner, 2)].status & 63;
                        goto clearStatus;
                    }
                } else {
                    *used = -1;
                    anim->frame = 0;
                    EGSDisplayDeleteAnim(gCameraArray, anim);
                }
clearStatus:
                dropObjectInfo[HALF_AT(owner, 2)].status &= 0xffc0;
            }
        }
next:
        ++used;
        animOffset += 4;
        ++frame;
        ++i;
        frameOffset += 36;
    } while (i < 30);

    if ((uint8_t)make && !dropMultiplayer[0]) {
        register int allowed __asm__("$5") = 0;
        register int proof __asm__("$2");
        if (owner == dropPlayer || owner == dropOtherPlayer) {
            allowed = 1;
        } else {
            register int32_t index __asm__("$3") = HALF_AT(owner, 2);
            register int32_t offset __asm__("$2");
            register DropOwnerInfo *info __asm__("$4");
            register DropOwnerInfo *table __asm__("$3");
            BIND(index);
            offset = index * 5 * 4 - index;
            BIND(offset);
            table = dropObjectInfo;
            BIND(table);
            offset *= 4;
            __asm__ ("addu %0,%1,%2" : "=r"(info) : "r"(offset), "r"(table));
            BIND(info);
            if (info->type != 65 && (info->status & 0x4000))
                allowed = 1;
        }
        proof = allowed;
        BIND(proof);
        if (proof) {
            uint8_t *health = PTR_AT(owner, 24);
            if (HALF_AT(health, 8) <= 0 && HALF_AT(health, 6)) {
                register DropAnim *pickup __asm__("$9");
                register DropFrame *source __asm__("$7");
                register DropFrame *pickupFrame __asm__("$6");
                register DropAnim *allocated __asm__("$2");
                if (sectorOwner < 0) {
                    register uint8_t *camera __asm__("$4");
                    register const int32_t *position __asm__("$5");
                    register uint8_t *model __asm__("$3");
                    uint8_t *sector;
                    if (owner == dropPlayer || owner == dropOtherPlayer) {
                        register uint8_t *state __asm__("$2") = PTR_AT(owner, 32);
                        model = PTR_AT(owner, 8);
                        __asm__ ("" : "=r"(state), "=r"(model) : "0"(state), "1"(model));
                        camera = **(uint8_t ***)(state + 224);
                        position = (const int32_t *)PTR_AT(model, 12);
                        __asm__ ("" : "=r"(camera), "=r"(position) : "0"(camera), "1"(position));
                    } else {
                        register uint8_t *state __asm__("$2") = PTR_AT(owner, 8);
                        BIND(state);
                        position = (const int32_t *)PTR_AT(state, 12);
                        camera = *dropDefaultCamera;
                    }
                    sector = (uint8_t *)EGSDisplayGetPointSector(camera, position + 5);
                    if (sector)
                        sectorOwner = HALF_AT(PTR_AT(PTR_AT(sector, 16), 32), 2);
                    if (sectorOwner < 0)
                        return;
                }
                allocated = sf_func_80063900(sectorOwner, &slot);
                {
                    register uint8_t *body __asm__("$3");
                    register DropFrame *pool __asm__("$4");
                    register int32_t index __asm__("$3");
                    register int32_t offset __asm__("$2");
                    body = PTR_AT(owner, 8);
                    BIND(body);
                    body = PTR_AT(body, 24);
                    __asm__ ("move %0,%1" : "=r"(pickup) : "r"(allocated), "r"(body));
                    source = (DropFrame *)PTR_AT(body, 52);
                    index = slot;
                    __asm__ ("la %0,mWeaponFramePool" : "=r"(pool) : "r"(index), "r"(source));
                    offset = index * 36;
                    BIND(offset);
                    __asm__ ("addu %0,%1,%2" : "=r"(pickupFrame) : "r"(offset), "r"(pool));
                }
                *pickupFrame = *source;
                {
                    register uint8_t *camera __asm__("$4") = gCameraArray;
                    register int32_t index __asm__("$5");
                    register int32_t baseOffset __asm__("$3");
                    register uint8_t *model __asm__("$2");
                    register int32_t height __asm__("$2");
                    register uint32_t callback __asm__("$6");
                    register int32_t ownerIndex __asm__("$3");
                    BIND(camera);
                    index = slot;
                    model = PTR_AT(owner, 12);
                    __asm__ ("" : "=r"(index), "=r"(model) : "0"(index), "1"(model));
                    baseOffset = index * 9;
                    BIND(baseOffset);
                    height = HALF_AT(model, 262);
                    __asm__ ("" : "=r"(baseOffset) : "0"(baseOffset), "r"(height));
                    baseOffset *= 4;
                    *(uint32_t *)((uint8_t *)mWeaponFramePool + baseOffset + 32) = 0;
                    __asm__ ("" : "=r"(height) : "0"(height) : "memory");
                    *(int32_t *)((uint8_t *)mWeaponFramePool + baseOffset + 24) = -(height + 40);
                    pickup->sector = 64;
                    ownerIndex = HALF_AT(owner, 2);
                    callback = dropCallback;
                    {
                        register int32_t offset __asm__("$2");
                        __asm__ ("" : "=r"(ownerIndex), "=r"(callback) : "0"(ownerIndex), "1"(callback));
                        offset = ownerIndex * 5 * 4 - ownerIndex;
                        BIND(offset);
                        ((DropOwnerInfo *)((uint8_t *)dropObjectInfo + offset * 4))->status &= 0xbfff;
                    }
                    pickup->callback = callback;
                    EGSDisplayAddAnim(camera, pickup);
                }
            }
        }
    }
#undef BIND
#undef PTR_AT
#undef HALF_AT
#undef WORD_AT
}
