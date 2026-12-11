#include "sf/recovered.h"

void NPCObjDispatch(uint8_t *message)
{
    typedef struct {
        int32_t x, y, z, pad;
    } Vec;
    typedef struct {
        int16_t x, y, z;
        uint8_t pad[6];
    } PathPoint;
    extern void NPCDoAction(uint8_t *);
    extern void NPCDoDamage(uint8_t *);
    extern void NPCDispatchInit(uint8_t *);
    extern void NPCSetHearSound(uint8_t *, int32_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SysStopGobjXA(int32_t);
    extern int32_t NPCCreateGenerator(uint8_t *, int32_t, int32_t, int32_t);
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, PathPoint **);
    extern void npcFramePosition(uint8_t *, int32_t, Vec *) __asm__("EGSFrameSetPosition");
    extern void npcFrameUpdate(uint8_t *) __asm__("EGSFrameUpdateHierarchy");
    extern void (*sf_npc_hook_first)(uint8_t *), (*sf_npc_hook_third)(uint8_t *);
    extern uint8_t *gPlayerInfo, *gPlayer2Info, *generatorInfo;
    extern uint8_t gMultiPlayerFlag, npcDeathfallScreamFlag, NPCNumActive;
    extern int16_t msggameDamageSenderID, generatorSlotID;
    extern uint32_t genData[];
    extern PathPoint *pathInfo;
    register uint8_t *msg __asm__("$18") = message;
    register uint8_t *npc __asm__("$17");
    register uint8_t *ai __asm__("$16");
    register int32_t id __asm__("$19"), argument __asm__("$20");
    register uint32_t flags __asm__("$2"), mask __asm__("$3");
    register uint32_t topic __asm__("$4"), validTopic __asm__("$2");
    static void *const handlers[39] = {
        &&init, &&done, &&deactivate, &&activate, &&done, &&done, &&done, &&action,
        &&done, &&done, &&damage, &&done, &&done, &&done, &&done, &&done, &&done, &&done,
        &&done, &&done, &&done, &&done, &&sound, &&done, &&done, &&done, &&done, &&done,
        &&stopXa, &&done, &&done, &&done, &&done, &&done, &&done, &&done, &&done, &&saveState, &&restoreState
    };
    struct {
        int32_t tempMode;
        PathPoint *tempPath;
        Vec first, second;
        int32_t pathMode;
        int32_t reserved[3];
    } frame;

#define KEEP(value) __asm__ ("" : "=r"(value) : "0"(value))
#define PTR(base, off) (*(uint8_t **)((base) + (off)))
#define S16(base, off) (*(int16_t *)((base) + (off)))
#define U16(base, off) (*(uint16_t *)((base) + (off)))
#define U32(base, off) (*(uint32_t *)((base) + (off)))
#define MOTION PTR(npc, 12)
#define WEAPON PTR(PTR(npc, 28), 8)
#define COPY_VEC(dst, src) do { \
    register int32_t x __asm__("$2") = (src).x; \
    register int32_t y __asm__("$3") = (src).y; \
    register int32_t z __asm__("$5") = (src).z; \
    register int32_t pad __asm__("$6") = (src).pad; \
    __asm__("" : "=r"(x), "=r"(y), "=r"(z), "=r"(pad) : "0"(x), "1"(y), "2"(z), "3"(pad)); \
    (dst).x = x; \
    (dst).y = y; \
    (dst).z = z; \
    (dst).pad = pad; \
} while (0)
#define FALL_POSITION(vec) do { \
    register Vec *source __asm__("$2") = (Vec *)MOTION; \
    register int32_t y __asm__("$4"), x __asm__("$3"); \
    register int32_t z __asm__("$5"), pad __asm__("$6"); \
    register int32_t height __asm__("$2"); \
    register uint8_t *work __asm__("$4"); \
    KEEP(source); \
    x = source->x; \
    y = source->y; \
    z = source->z; \
    pad = source->pad; \
    __asm__("" : "=r"(x), "=r"(y), "=r"(z), "=r"(pad) : "0"(x), "1"(y), "2"(z), "3"(pad)); \
    (vec).x = x; \
    (vec).y = y; \
    (vec).z = z; \
    (vec).pad = pad; \
    __asm__ volatile ("lw %0,%1\n\tnop" : "=r"(height) : "m"((vec).y)); \
    (vec).y = height - 16; \
    work = PTR(MOTION, 344); \
    KEEP(work); \
    U32(work, 64) = (U32(work, 64) | 64) & ~128U; \
    COPY_VEC(*(Vec *)(work + 68), vec); \
    COPY_VEC(*(Vec *)(work + 84), vec); \
} while (0)
/* The activation callbacks temporarily run on the PS1 scratchpad stack. */
#define ACTIVATE_ON_SCRATCHPAD(name) \
    __asm__ volatile (".set\tnoreorder\n\t.set\tnoat\n\t" \
                      "lui $1,0x1f80\n\tsw $29,1020($1)\n\t" \
                      "lui $29,0x1f80\n\tori $29,$29,0x3dc\n\t" \
                      "move $4,%0\n\tjal " name "\n\tnop\n\t" \
                      "lui $29,0x1f80\n\tlw $29,1020($29)\n\t" \
                      ".set\tat\n\t.set\treorder" \
                      : : "r"(id) \
                      : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", \
                        "$12", "$13", "$14", "$15", "$24", "$25", "$31", "hi", "lo", "memory")
    KEEP(msg);
    {
        register uint32_t index __asm__("$2") = U32(msg, 8);
        register SfAddress *objects __asm__("$3") = gGobjArray;
        register SfAddress *entry __asm__("$2");
        __asm__("" : "=r"(index), "=r"(objects) : "0"(index), "1"(objects));
        topic = U16(msg, 0);
        KEEP(topic);
        index <<= 2;
        __asm__ volatile ("addu %0,%1,%2" : "=r"(entry) : "r"(index), "r"(objects));
        topic -= 2;
        KEEP(topic);
        npc = (uint8_t *)*entry;
        KEEP(npc);
    }
    validTopic = topic < 39;
    KEEP(validTopic);
    ai = PTR(npc, 28);
    id = S16(npc, 2);
    KEEP(ai);
    KEEP(id);

    if (!validTopic)
        goto done;
    {
        register uint32_t displacement __asm__("$2") = topic * sizeof(handlers[0]);
        register void *handler __asm__("$2");
        __asm__ volatile ("lw %0,%2(%1)" : "=r"(handler) : "r"(displacement), "i"(&handlers[0]));
        goto *handler;
    }
    do {
action:
        if (!(npc[39] & 2)) {
            if ((U32(ai, 4) & 0x40000) && sf_npc_hook_first)
                sf_npc_hook_first(npc);
            NPCDoAction(npc);
        }
        flags = U32(ai, 0);
        mask = ~0x4000U;
        goto clear_flag;
damage:
        {
            register uint32_t sender __asm__("$2");
            __asm__ volatile ("lw %0,%1\n\tnop" : "=r"(sender) : "m"(U32(msg, 4)));
            msggameDamageSenderID = sender;
        }
        if ((U32(ai, 4) & 0x40000) && sf_npc_hook_third)
            sf_npc_hook_third(npc);
        NPCDoDamage(npc);
        break;
sound:
        {
            register uint32_t original __asm__("$3") = U32(ai, 0);
            register uint8_t *player __asm__("$2");
            register int32_t sender __asm__("$4");
            register int32_t playerId __asm__("$2");
            KEEP(original);
            if (!(original & 0x80))
                break;
            player = gPlayerInfo;
            KEEP(player);
            sender = U32(msg, 4);
            KEEP(sender);
            playerId = S16(player, 2);
            KEEP(playerId);
            argument = U32(msg, 12);
            KEEP(argument);
            if (sender == playerId ||
                (gMultiPlayerFlag && sender == S16(gPlayer2Info, 2))) {
                register uint32_t updated __asm__("$2");
                if (original & 1)
                    break;
                if (argument == 1) {
                    updated = original | 0x04000000;
                    KEEP(updated);
                    U32(ai, 0) = updated;
                }
                if (U32(ai, 4) & 0x00200000) {
                    register int32_t state __asm__("$2") = (U32(WEAPON, 36) >> 4) & 15;
                    KEEP(state);
                    if (state >= 4)
                        break;
                }
                NPCSetHearSound(npc, 5);
                break;
            }
            if ((int32_t)U32(msg, 4) == id && (U32(ai, 4) & 0x400)) {
                if (argument != 666) {
                    LevelGetPathInfo(id, &frame.tempMode, &frame.tempPath);
                    ai[18] = argument;
                    U32(PTR(npc, 28), 0) |= 0x20800000;
                    U32(PTR(npc, 28), 0) &= 0xe7fcffff;
                    npcCrouchRelease(npc);
                    PTR(npc, 28)[21] = 255;
                    U32(ai, 4) &= ~0x400U;
                    CASRequestAction(id, 115);
                } else {
                    MOTION[258] = 3;
                    FALL_POSITION(frame.first);
                }
                if (PTR(npc, 16)[12] == 6 || argument == 666)
                    CASRequestAction(id, 89);
            } else if (argument == 666 && MOTION[258] == 5) {
                MOTION[258] = 3;
                FALL_POSITION(frame.second);
                if (!(U32(WEAPON, 36) & 0x400000))
                    SysPlaySong(0, 8, npc, 0);
            }
        }
        break;
deactivate:
        ACTIVATE_ON_SCRATCHPAD("NPCDeactivate");
        break;
activate:
        ACTIVATE_ON_SCRATCHPAD("NPCActivate");
        break;
stopXa:
        if ((U32(ai, 0) & 0x80) && (int32_t)U32(ai, 4) < 0 && (U32(ai, 0) & 2)) {
            register uint32_t nextMask __asm__("$3"), next __asm__("$2");
            SysStopGobjXA(S16(npc, 2));
            nextMask = 0x7fff0000;
            KEEP(nextMask);
            next = U32(ai, 4);
            KEEP(next);
            nextMask |= 0xffff;
            KEEP(nextMask);
            __asm__ volatile ("" : : "r"(nextMask) : "memory");
            npcDeathfallScreamFlag = 0;
            __asm__ volatile ("and %0,%0,%1" : "=r"(next) : "r"(nextMask), "0"(next) : "memory");
            U32(ai, 4) = next;
        }
        U32(ai, 12) |= 0x2000;
        break;
saveState:
        {
            int32_t health = S16(PTR(npc, 24), 8);
            register uint32_t state __asm__("$4");
            if (health <= 0 && health != -2)
                break;
            if (ai[18] == 255) {
                if (!(U32(ai, 0) & ~0x200U) && !(U32(ai, 4) & 0xfffe7fff))
                    break;
                ai[18] = 0;
            }
            U32(ai, 0) &= ~16U;
            if (S16(PTR(npc, 24), 8) == -2)
                U32(ai, 4) |= 0x40000000;
            flags = U32(ai, 0);
            KEEP(flags);
            state = flags | 8;
            KEEP(state);
            U32(ai, 0) = state;
            if (state & 4) {
                if (state & 0x80) {
                    register int32_t slot __asm__("$3") = generatorSlotID;
                    register uint8_t *save __asm__("$2");
                    register uint8_t *out __asm__("$4");
                    KEEP(slot);
                    save = PTR(msg, 12);
                    KEEP(save);
                    slot = id - slot;
                    KEEP(slot);
                    U32(save, 0) = state;
                    out = PTR(msg, 12);
                    KEEP(out);
                    U32(out, 4) = U32(ai, 4);
                    out = PTR(msg, 12);
                    KEEP(out);
                    U32(out, 8) = genData[slot];
                    U32(PTR(msg, 12), 12) = ((U32(ai, 12) >> 4) & 3) | ((uint32_t)ai[18] << 8);
                } else {
                    S16(PTR(npc, 24), 8) = -1;
                }
            } else {
                register uint8_t *save __asm__("$4");
                register uint32_t packed __asm__("$3");
                register uint32_t base0 __asm__("$2"), base1 __asm__("$3");
                register uint32_t newState __asm__("$3") = state & ~32U;
                register uint32_t lowMask __asm__("$5") = ~0x000f0000U;
                register uint32_t highMask __asm__("$6") = ~0x00300000U;
                register uint32_t pathMode __asm__("$2"), prior __asm__("$3");
                KEEP(newState);
                __asm__("" : "=r"(lowMask), "=r"(highMask) : "0"(lowMask), "1"(highMask));
                flags = npc[39];
                KEEP(flags);
                save = PTR(msg, 12);
                KEEP(save);
                newState |= (flags & 1) << 5;
                U32(ai, 0) = newState;
                __asm__ volatile ("" : : : "memory");
                base0 = U32(ai, 0);
                base1 = U32(ai, 4);
                __asm__("" : "=r"(base0), "=r"(base1) : "0"(base0), "1"(base1));
                __asm__ volatile ("sw %2,%0\n\tsw %3,%1"
                                  : "=m"(U32(save, 0)), "=m"(U32(save, 4))
                                  : "r"(base0), "r"(base1));
                prior = U32(save, 8);
                pathMode = U32(ai, 12);
                __asm__("" : "=r"(prior), "=r"(pathMode) : "0"(prior), "1"(pathMode));
                packed = (prior & lowMask) | ((pathMode & 15) << 16);
                U32(save, 8) = packed;
                pathMode = (U32(ai, 12) >> 4) & 3;
                KEEP(pathMode);
                U32(save, 8) = (packed & highMask) | (pathMode << 20);
                U16(save, 8) = U16(ai, 16);
                save[11] = ai[18];
                save[12] = ai[20];
                save[13] = ai[21];
                save[14] = ai[22];
                save[15] = ai[23];
            }
            flags = U32(ai, 0);
            mask = ~8U;
            goto clear_flag;
        }
restoreState:
        {
            uint32_t state = U32(PTR(msg, 12), 0);
            register uint8_t *saved __asm__("$4");
            if (!state)
                goto restore_missing;
            if (!(state & 8))
                break;
            if (state & 16)
                npc[0] |= 32;
            else
                npc[0] &= ~32;
            if ((state & 4) && id >= 0) {
                register uint8_t *args __asm__("$3") = PTR(msg, 12);
                register uint32_t gen __asm__("$4"), genLimit __asm__("$2") = 255;
                register uint32_t clearMode __asm__("$4"), mode __asm__("$3");
                register uint32_t savedMode __asm__("$2"), savedFlags __asm__("$4");
                KEEP(genLimit);
                KEEP(args);
                gen = args[8];
                KEEP(gen);
                argument = U32(args, 12);
                if (gen == genLimit || !NPCCreateGenerator(generatorInfo + 16 * gen, id, args[9], args[10]))
                    goto update_path;
                clearMode = ~0x30U;
                KEEP(clearMode);
                savedMode = (uintptr_t)PTR(msg, 12);
                mode = U32(ai, 12);
                __asm__("" : "=r"(savedMode), "=r"(mode) : "0"(savedMode), "1"(mode));
                savedMode = U32((uint8_t *)savedMode, 0);
                KEEP(savedMode);
                mode &= clearMode;
                KEEP(mode);
                U32(ai, 0) = savedMode;
                savedMode = argument & 3;
                KEEP(savedMode);
                saved = PTR(msg, 12);
                KEEP(saved);
                savedMode <<= 4;
                KEEP(savedMode);
                savedFlags = U32(saved, 4);
                KEEP(savedFlags);
                {
                    register uint32_t startPoint __asm__("$2");
                    register uint32_t liveFlags __asm__("$3");
                    mode |= savedMode;
                    __asm__ volatile ("sw %4,%2\n\tsw %5,%3\n\tlw %1,%3\n\tsrl %0,%6,8"
                                      : "=r"(startPoint), "=r"(liveFlags),
                                        "=m"(U32(ai, 12)), "=m"(U32(ai, 4))
                                      : "r"(mode), "r"(savedFlags), "r"(argument));
                    ai[18] = startPoint;
                    if (liveFlags & 0x400) {
                        register uint32_t forced __asm__("$2") = 0x08000000;
                        __asm__ ("or %0,%1,%0" : "=r"(forced) : "r"(liveFlags), "0"(forced));
                        U32(ai, 4) = forced;
                    }
                }
                NPCNumActive++;
            } else {
                register uint32_t first __asm__("$2"), second __asm__("$3"), part __asm__("$3");
                register uint32_t clearState __asm__("$5"), clearMode __asm__("$5");
                saved = PTR(msg, 12);
                KEEP(saved);
                first = U32(saved, 0);
                second = U32(saved, 4);
                __asm__("" : "=r"(first), "=r"(second) : "0"(first), "1"(second));
                __asm__ volatile ("sw %2,%0\n\tsw %3,%1"
                                  : "=m"(U32(ai, 0)), "=m"(U32(ai, 4))
                                  : "r"(first), "r"(second));
                clearState = ~15U;
                KEEP(clearState);
                first = U32(ai, 12);
                part = U16(saved, 10);
                __asm__("" : "=r"(first), "=r"(part) : "0"(first), "1"(part));
                __asm__ volatile ("and %0,%0,%4\n\tandi %1,%1,15\n\tor %0,%0,%1"
                                  : "=r"(first), "=r"(part)
                                  : "0"(first), "1"(part), "r"(clearState));
                clearMode = ~0x30U;
                KEEP(clearMode);
                U32(ai, 12) = first;
                part = U16(saved, 10);
                KEEP(part);
                __asm__ volatile ("and %0,%0,%4\n\tandi %1,%1,48\n\tor %0,%0,%1"
                                  : "=r"(first), "=r"(part)
                                  : "0"(first), "1"(part), "r"(clearMode));
                U32(ai, 12) = first;
                U16(ai, 16) = U16(saved, 8);
                ai[18] = saved[11];
                ai[20] = saved[12];
                ai[21] = saved[13];
                ai[22] = saved[14];
                ai[23] = saved[15];
                if (U32(ai, 0) & 32)
                    npc[39] |= 1;
                U32(ai, 0) &= ~8U;
            }
update_path:
            LevelGetPathInfo(id, &frame.pathMode, &pathInfo);
            {
                register uint32_t nodeIndex __asm__("$3") = ai[18];
                KEEP(nodeIndex);
                if (nodeIndex) {
                    register PathPoint *paths __asm__("$4");
                    register uint32_t offset __asm__("$2"), coordinate __asm__("$2");
                    register int32_t x __asm__("$5"), tail __asm__("$3");
                    register PathPoint *point __asm__("$2");
                    register uint8_t *objects __asm__("$3");
                    register uint8_t *info __asm__("$2");
                    register uint32_t indexY __asm__("$3"), indexZ __asm__("$3");
                    register uint8_t *render __asm__("$2");
                    register Vec *position __asm__("$6");
                    offset = nodeIndex * 3;
                    KEEP(offset);
                    __asm__ volatile ("lw %0,%1" : "=r"(paths) : "m"(pathInfo), "r"(offset));
                    offset <<= 2;
                    __asm__ volatile ("addu %0,%1,%2" : "=r"(point) : "r"(offset), "r"(paths));
                    x = point->x;
                    KEEP(x);
                    frame.first.x = x;
                    __asm__ volatile ("lbu %0,%1\n\tnop" : "=r"(indexY) : "m"(ai[18]));
                    coordinate = paths[indexY].y;
                    KEEP(coordinate);
                    frame.first.y = coordinate;
                    __asm__ volatile ("lbu %0,%1\n\tnop" : "=r"(indexZ) : "m"(ai[18]));
                    coordinate = paths[indexZ].z;
                    __asm__ volatile ("lw %0,%1" : "=r"(objects) : "m"(gameObjectsInfo), "r"(coordinate));
                    frame.first.z = coordinate;
                    offset = 76 * id;
                    KEEP(offset);
                    __asm__ volatile ("addu %0,%1,%2" : "=r"(info) : "r"(offset), "r"(objects));
                    U32(info, 24) = x;
                    tail = frame.first.y;
                    KEEP(tail);
                    U32(info, 28) = tail;
                    tail = frame.first.z;
                    KEEP(tail);
                    U32(info, 32) = tail;
                    __asm__ volatile ("lw %0,%2\n\tla %1,%3"
                                      : "=r"(render), "=r"(position)
                                      : "m"(PTR(npc, 8)), "m"(frame.first));
                    npcFramePosition(PTR(render, 12), 0, position);
                    npcFrameUpdate(PTR(PTR(npc, 8), 12));
                }
            }
            if (U32(ai, 12) & 0x30)
                U32(ai, 12) = (U32(ai, 12) & ~0x30U) | 0x20;
            if (U32(ai, 4) & 0x40000000) {
                S16(PTR(npc, 24), 8) = -2;
                U32(ai, 4) &= ~0x40000000U;
            }
            flags = U32(ai, 0);
            mask = ~0x80U;
clear_flag:
            U32(ai, 0) = flags & mask;
            break;
restore_missing:
            if (S16(PTR(npc, 24), 8) <= 0) {
                S16(PTR(npc, 24), 8) = -1;
                npc[39] |= 2;
            }
            break;
        }
init:
        NPCDispatchInit(npc);
        break;
    } while (0);
done:
    return;
#undef ACTIVATE_ON_SCRATCHPAD
#undef FALL_POSITION
#undef COPY_VEC
#undef WEAPON
#undef MOTION
#undef U32
#undef U16
#undef S16
#undef PTR
#undef KEEP
}
