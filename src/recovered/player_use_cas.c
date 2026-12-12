#include "sf/recovered.h"

/* Adapted from SF1 PlayerUseCAS (a4c59f9, demo_map_matches.c).
 * SF2 looks up the current use target and message per player. */
void PlayerUseCAS(int16_t id, uint32_t action)
{
    typedef struct {
        uint8_t bytes[12];
        uint8_t active;
    } Cas;
    typedef struct {
        uint8_t pad[56];
        int32_t stance;
    } Stance;
    typedef struct {
        uint8_t pad[340];
        uint32_t edgeFlags;
        Stance *state;
    } Move;
    typedef struct {
        uint8_t pad[144];
        int32_t current, saved;
    } Inventory;
    typedef struct {
        uint8_t pad[60];
        Inventory inv;
        uint8_t gap[4];
        int32_t screen;
        uint8_t *control, *camera;
        uint8_t slot[288];
        int32_t sniper;
    } Player;
    typedef struct {
        int16_t pad, id;
        uint8_t gap[8];
        Move *move;
        Cas *cas;
        uint8_t rest[12];
        Player *player;
        uint8_t unknown[2], type;
    } Obj;
    typedef struct {
        uint8_t pad[42];
        uint8_t type;
        uint8_t gap[5];
        int32_t ref;
        uint8_t rest[20];
        int16_t camera, pad2;
    } Info;
    extern Obj **objects __asm__("gGobjArray");
    extern Info *infos __asm__("gameObjectsInfo");
    extern Obj *player1 __asm__("gPlayerInfo"), *player2 __asm__("sf_gPlayer2Info");
    extern int16_t level __asm__("gSysInfo"), taser __asm__("particleTaserState");
    extern void flame(Obj *, int32_t) __asm__("WeaponFlameThrower");
    extern void request(int32_t, int32_t) __asm__("CASRequestAction");
    extern void getUse(int32_t, int32_t *, int32_t *) __asm__("UseGetFirstObjIDMsgID");
    extern uint8_t queued(void) __asm__("SysSoundIsXAQueued");
    extern void clearXA(void) __asm__("SysSoundClearQueuedInterrupt");
    extern void dropRadio(void) __asm__("LevelRemoveContactMeiXingMsgForRadio");
    extern void setMode(int32_t, int32_t) __asm__("InterfaceSetMode");
    extern void play(int32_t, int32_t, Obj *, int32_t) __asm__("SysPlaySong");
    extern void selectItem(Obj *, int32_t, int32_t) __asm__("WeaponSelect");
    extern uint8_t canTake(int32_t, int32_t) __asm__("PickupObjectIsNotMaxed");
    extern void openCrate(int32_t, int32_t) __asm__("PickupObjectOpenCrate");
    extern void post(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t,
                     int32_t) __asm__("SysPostMessage");
    extern uint8_t outside(Obj *) __asm__("sf_sniper_mode_outside_2_3_8004ABC4");
    extern uint8_t edge(Obj *, int32_t, int32_t) __asm__("FriendlyGobjEdgeProcess");
    extern void teleport(Obj *, int32_t, int32_t, int32_t) __asm__("ObjectTeleportPlayer");
    extern void useCamera(Obj *, int32_t, void *, int32_t) __asm__("iPlayerUseCamera");
    extern void dirOff(Obj *, int32_t, int32_t) __asm__("JoystickDirInputDeactivate");
    extern void behind(Obj *) __asm__("JoystickCameraRequestGetBehind");
    extern void fixed(Obj *, int32_t, int32_t, void *,
                      int32_t) __asm__("JoystickSetCamtrollerModeFixedPosition");
#define BIT_ARRAY_TEST(ptr, idx)                                                                        \
    ({                                                                                                  \
        uint32_t *bits_ = (uint32_t *)(ptr);                                                            \
        int32_t index_ = (idx);                                                                         \
        int32_t word_;                                                                                  \
        uint32_t mask_;                                                                                 \
        uint32_t tag_ = (uint32_t)bits_ & 3;                                                            \
        if (tag_) {                                                                                     \
            index_ += tag_ << 3;                                                                        \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u);                                                \
        }                                                                                               \
        word_ = index_ >> 5;                                                                            \
        mask_ = 1 << (index_ & 0x1f);                                                                   \
        (bits_[word_] & mask_) != 0;                                                                    \
    })
    uint8_t started = 0, done = 0, allowed = 0;
    Obj *gobj = objects[id];
    Inventory *inv = &gobj->player->inv;
    int32_t target, msg;
    void *slot;
    int32_t camera;
    Obj *used;
    Cas *cas = gobj->cas;
    if (!BIT_ARRAY_TEST(cas, 20) && cas->active != 2)
        allowed = 1;
    if (inv->current == 31 && action == 0x23) {
        flame(gobj, 0);
        request(id, 0x24);
        return;
    }
    getUse(id, &target, &msg);
    switch (action) {
    case 0x23:
        if (!BIT_ARRAY_TEST(gobj->cas, 9) && !taser) {
            if (queued() && !(gobj->move->edgeFlags & 128)) {
                clearXA();
                dropRadio();
                setMode(gobj->player->screen, 10);
                gobj->player->control[20] = 1;
                request(id, 0x24);
                request(id, 0x5c);
                started = 1;
            } else {
                switch (msg) {
                case 0x1b:
                    if (allowed) {
                        request(id, 0x8f);
                        play(1, 22, 0, 0);
                        started = 1;
                        done = 0;
                    }
                    break;
                case 0x2e:
                    if (allowed) {
                        inv->saved = inv->current;
                        selectItem(gobj, 26, 0);
                        if (level == 4)
                            play(0, 61, gobj, 0);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x12:
                    if (allowed) {
                        request(id, 0x2f);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x13:
                    if (allowed) {
                        request(id, 0x32);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x14:
                    if (canTake(gobj->id, target)) {
                        openCrate(gobj->id, target);
                        request(id, 0x25);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x15:
                    if (canTake(gobj->id, target)) {
                        openCrate(gobj->id, target);
                        if (!allowed)
                            request(id, 0x25);
                        else
                            request(id, 0x41);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x16:
                    if (allowed) {
                        request(id, 0x30);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x21:
                    request(id, 0x24);
                    if (target != -1)
                        post(0x21, 3, id, target, -1, 0, 0, 0);
                    started = 1;
                    break;
                case 0x22:
                    request(id, 0x40);
                    started = 1;
                    done = 1;
                    break;
                }
            }
        }
        if (!started && outside(gobj)) {
            request(id, 0x24);
            if (!taser) {
                if ((edge(gobj, 4, 0) || edge(gobj, 21, 0) || edge(gobj, 6, 0)) && !gobj->player->sniper)
                    request(id, 0x18);
                else {
                    if (gobj->move->state->stance == 6)
                        request(id, 6);
                    request(id, 0x4f);
                }
            }
        } else if (gobj->player->sniper)
            request(id, 0x24);
        break;
    case 0x8f:
        done = 0;
        if (msg && target != -1)
            post((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        request(id, 0x24);
        break;
    case 0x84:
        done = 0;
        if (inv->saved) {
            selectItem(gobj, inv->saved, 0);
            inv->saved = 0;
        }
        if (msg && target != -1)
            post((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        request(id, 0x24);
        break;
    case 0x2f:
    case 0x32:
    case 0x40:
        done = 1;
        if (msg && target != -1)
            post((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        request(id, 0x24);
        break;
    case 0x25:
    case 0x41:
        done = 1;
        post((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        request(id, 0x24);
        break;
    case 0x31:
        done = 1;
        request(id, 0x24);
        break;
    case 0x24:
        done = 1;
        break;
    default:
        request(id, 0x24);
        break;
    }
    if (done && id != -1 && (gobj == player1 || gobj == player2)) {
        slot = gobj->player->slot;
        if (action == 0x23 && target != -1) {
            used = objects[target];
            camera = infos[target].camera;
            if (camera != -1) {
                if (infos[camera].type == 0x5b) {
                    teleport(gobj, camera, used->type != 8 ? -2 : -1, 0);
                    camera = infos[camera].ref;
                }
                if (infos[camera].type == 30)
                    useCamera(gobj, target, slot, camera);
            }
            dirOff(gobj, -1, 0);
        } else {
            dirOff(gobj, 0, 0);
            if (*(int32_t *)(gobj->player->camera + 308) == 6)
                behind(gobj);
            fixed(gobj, 0, 0, slot, 1);
        }
    }
#undef BIT_ARRAY_TEST
}
