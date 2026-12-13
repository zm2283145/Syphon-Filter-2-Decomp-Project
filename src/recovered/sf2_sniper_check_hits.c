#include "sf/recovered.h"

/* Process the first blocking trace hit, then record up to four penetrated hits. */
void SniperCheckHits(uint8_t *input_sniper, int32_t input_weapon)
{
    typedef struct SniperHit {
        uint8_t pad0[8];
        int32_t type;
        uint8_t pad1[20];
        uint32_t details[4];
        uint8_t pad2[24];
        uint8_t *object;
    } SniperHit;
    typedef struct SniperResults {
        uint32_t pad0[3];
        uint32_t hit_flags;
        int16_t subsequent_ids[4];
        int16_t target_id;
        int16_t alternate_id;
        uint32_t subsequent_details[4][4];
    } SniperResults;
    extern int32_t losSortedCount;
    extern SniperHit *losHitsSorted[];
    extern SniperHit *losBlocker;
    extern uint8_t **sniperObjects;
    extern uint8_t *sniperObjectInfo;
    extern uint8_t *sniperPlayerOne;
    extern uint8_t *sniperPlayerTwo;
    extern uint8_t gDifficultyHard;
    extern uint8_t gNPCNightVisionStringsOn;
    extern uint8_t sniperWeaponInfo[][36];
    extern uint32_t sniperMultiplayerMode;
    extern const char *sniperTargetLabel;
    extern const char *NPCGetSpecialString(int32_t id, int32_t mode);
    extern uint32_t HMDLOSLoop(uint8_t *mesh);
    extern int32_t TextIsStringShowing(int32_t string);
    extern void TextChangeStringDuration(int32_t string, int32_t ticks);
    extern int32_t InterfaceAddMarker(int32_t window, uint8_t *target, const char *label, int32_t ticks);
    register uint8_t *sniper __asm__("$19") = input_sniper;
    register int32_t weapon __asm__("$23") = input_weapon;
    register int32_t scan;
    register int32_t id __asm__("$16");
    register uint8_t *target __asm__("$17");
    register uint32_t hit_flags __asm__("$22");
    register uint8_t can_mark __asm__("$20");
    register const char *label __asm__("$21");
    register int32_t following __asm__("$18");
    register int32_t sub_count __asm__("$20");
    struct {
        int32_t count;
        uint32_t pad0;
        SniperResults *results;
    } scratch;
    uint8_t *data;
    uint8_t *object_info;
    SniperHit *hit;
    int32_t health;
    register uint8_t *subsequent __asm__("$21");

#define WORD_AT(ptr, offset) (*(uint32_t *)((ptr) + (offset)))
#define HALF_AT(ptr, offset) (*(int16_t *)((ptr) + (offset)))
#define PTR_AT(ptr, offset) (*(uint8_t **)((ptr) + (offset)))
#define DATA(ptr) PTR_AT(ptr, 32)
#define DISPLAY_FLAGS(ptr) WORD_AT(PTR_AT(ptr, 20), 232)
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define SMALL(value) __extension__ ({                        \
    register int32_t constant __asm__("$8") = (value);         \
    KEEP(constant);                                           \
    constant;                                                 \
})
#define LOAD_COUNT() __extension__ ({                              \
    register int32_t count_value __asm__("$8");                     \
    __asm__ volatile ("lw %0,%1" : "=r"(count_value) : "m"(scratch.count)); \
    count_value;                                                     \
})
#define CLEAR_DISPLAY_FLAGS(obj) do {                                        \
    register uint8_t *state __asm__("$4") = PTR_AT((obj), 20);               \
    register uint32_t bits __asm__("$2");                                    \
    register uint32_t mask __asm__("$3");                                    \
    __asm__ volatile ("lui %1,0xffff\n\tlw %0,%2\n\tori %1,%1,0x3fff"         \
                      : "=r"(bits), "=r"(mask) : "m"(WORD_AT(state, 232)));   \
    WORD_AT(state, 232) = bits & mask;                                        \
} while (0)
#define HIT_ID(entry) ((entry) && (unsigned)((entry)->type - 1) < 2 \
                       ? (int32_t)(*(uint16_t *)((entry)->object + 20) & 0x3ff) : -1)
#define STOPS_TRACE(obj) __extension__ ({                                                 \
    __label__ stop_ready, keep_tracing;                                                  \
    register int32_t stop __asm__("$5") = 0;                                              \
    register int32_t stopped __asm__("$2");                                               \
    if ((obj) == sniperPlayerOne || (obj) == sniperPlayerTwo) {                           \
        stop = 1;                                                                        \
    } else {                                                                             \
        register int32_t entry_id __asm__("$3") = HALF_AT((obj), 2);                       \
        register int32_t entry_offset __asm__("$2");                                    \
        register uint8_t *entry_base __asm__("$3");                                      \
        register uint8_t *entry __asm__("$4");                                           \
        KEEP(entry_id);                                                                  \
        entry_offset = entry_id * 19;                                                    \
        __asm__ volatile ("" : "=r"(entry_offset) : "0"(entry_offset) : "memory");        \
        entry_base = sniperObjectInfo;                                                  \
        __asm__ ("" : "=r"(entry_offset) : "0"(entry_offset), "r"(entry_base));          \
        entry_offset = (uint32_t)entry_offset << 2;                                      \
        __asm__("addu %0,%1,%2" : "=r"(entry) : "r"(entry_offset), "r"(entry_base));       \
        object_info = entry;                                                             \
        KEEP(stop);                                                                      \
        if (object_info[42] == 65)                                                       \
            goto keep_tracing;                                                           \
        if (!(HALF_AT(object_info, 36) & 0x4000))                                        \
            goto keep_tracing;                                                           \
        stop = 1;                                                                        \
    }                                                                                    \
    KEEP(stop);                                                                          \
    stopped = stop;                                                                       \
    KEEP(stopped);                                                                       \
    goto stop_ready;                                                                     \
keep_tracing:                                                                            \
    stopped = stop;                                                                      \
    KEEP(stopped);                                                                       \
stop_ready:                                                                              \
    stopped;                                                                             \
})
#define PENETRATION_FLAGS(word) __extension__ ({          \
    register uint32_t flags __asm__("$2") = (word) & 0x6000; \
    KEEP(flags);                                         \
    flags;                                               \
})
    KEEP(sniper);
    KEEP(weapon);
    __asm__("" : : : "$30");
    scan = 0;
    KEEP(scan);
    {
        register uint8_t *start_data __asm__("$3") = DATA(sniper);
        register int32_t reset __asm__("$2");
        register int32_t count __asm__("$8") = losSortedCount;
        KEEP(start_data);
        KEEP(count);
        reset = -1;
        KEEP(reset);
        ((volatile uint32_t *)start_data)[131] = 0;
        ((volatile int16_t *)start_data)[268] = reset;
        ((volatile int16_t *)start_data)[269] = reset;
        ((volatile int16_t *)start_data)[264] = reset;
        start_data += 512;
        KEEP(start_data);
        __asm__("" : : : "memory");
        scratch.count = count;
        scratch.results = (SniperResults *)start_data;
        if (count <= 0)
            return;
    }

    do {
        SniperResults *results;
        int32_t marker;
        register int32_t found __asm__("$4");
        register unsigned mark_allowed __asm__("$4");
        {
            register int32_t hit_index __asm__("$2") = scan << 2;
            register SniperHit *entry __asm__("$3");
            __asm__ volatile ("lw %0,losHitsSorted(%1)\n\tnop"
                              : "=r"(entry) : "r"(hit_index), "m"(losHitsSorted[0]));
            hit = entry;
        }
        label = 0;
        if (!hit)
            goto primary_missing_hit;
        {
            register unsigned actor_type __asm__("$2");
            __asm__ volatile ("lw %0,%1\n\tnop" : "=r"(actor_type) : "m"(hit->type));
            actor_type -= 1;
            KEEP(actor_type);
            found = -1;
            if (actor_type >= 2)
                goto primary_ready;
            {
                register uint32_t object_id __asm__("$2") = *(uint16_t *)(hit->object + 20);
                KEEP(object_id);
                found = object_id & 0x3ff;
            }
            goto primary_ready;
        }
primary_missing_hit:
        found = -1;
primary_ready:
        KEEP(found);
        {
            register int32_t type __asm__("$2") = ((const volatile SniperHit *)hit)->type;
            KEEP(type);
            if (type == SMALL(2))
                goto next_scan;
            id = found;
            KEEP(id);
        }
        losBlocker = hit;
        if (id == SMALL(-1))
            return;
        {
            register uint32_t index __asm__("$3") = (uint32_t)id << 2;
            register uint8_t **objects __asm__("$2");
            KEEP(index);
            objects = sniperObjects;
            KEEP(objects);
            index += (uintptr_t)objects;
            KEEP(index);
            target = *(uint8_t **)(uintptr_t)index;
        }
        {
            register unsigned category __asm__("$2") = ((const volatile uint8_t *)target)[38];
            register int32_t npc_type __asm__("$8") = 2;
            __asm__("" : "=r"(npc_type) : "0"(npc_type), "r"(category));
            if (category != npc_type)
                goto non_npc;
            label = NPCGetSpecialString(found, 0);
            goto target_ready;
        }
non_npc:
        if (id != HALF_AT(sniperPlayerOne, 2)) {
            if (!gMultiPlayerFlag || id != HALF_AT(sniperPlayerTwo, 2))
                return;
        }
target_ready:
        CLEAR_DISPLAY_FLAGS(target);
        can_mark = 0;
        hit_flags = HMDLOSLoop(PTR_AT(target, 8));
        if (sniperWeaponInfo[weapon][0]) {
            register uint32_t mode __asm__("$2") = WORD_AT(DATA(sniper), 516);
            KEEP(mode);
            mode = mode != 5;
            KEEP(mode);
            can_mark = mode;
        }
        if (hit_flags == 0)
            goto next_target;
        mark_allowed = can_mark;
        KEEP(mark_allowed);
        if (!mark_allowed && weapon != 32)
            goto next_target;
        {
            register SniperResults *out __asm__("$8");
            __asm__ volatile ("lw %0,%1" : "=r"(out) : "m"(scratch.results));
            out->hit_flags = hit_flags;
            out->target_id = id;
        }
        if (hit_flags & 1) {
            health = HALF_AT(PTR_AT(target, 24), 8);
            if (health <= 0)
                goto mark_hit;
            if (health != 0x7fff && (!gMultiPlayerFlag || (sniperMultiplayerMode & 1))) {
                uint8_t kind = (sniperObjectInfo + id * 76)[42];
                if (mark_allowed && !gDifficultyHard) {
                    data = DATA(sniper);
                    if ((WORD_AT(data, 516) == 1 || weapon == 13) &&
                        (unsigned)(kind - 2) >= 2 && !label) {
                        marker = WORD_AT(data, 1360);
                        if (marker == SMALL(-1) || !TextIsStringShowing(marker))
                            WORD_AT(DATA(sniper), 1360) =
                                InterfaceAddMarker(WORD_AT(DATA(sniper), 216), target, sniperTargetLabel, 8);
                        else
                            TextChangeStringDuration(marker, 8);
                        if (gMultiPlayerFlag) {
                            register uint8_t *other __asm__("$18");
                            register uint32_t offset __asm__("$2") =
                                -(uint32_t)(sniper == sniperPlayerOne) & 0x55c;
                            KEEP(offset);
                            marker = WORD_AT(DATA(sniper), 1364);
                            KEEP(marker);
                            __asm__("lw %0,sniperPlayerOne(%1)" : "=r"(other)
                                    : "r"(offset), "m"(sniperPlayerOne), "m"(sniperPlayerTwo));
                            KEEP(other);
                            if (marker == SMALL(-1) || !TextIsStringShowing(marker))
                                WORD_AT(DATA(sniper), 1364) =
                                    InterfaceAddMarker(WORD_AT(DATA(other), 216), target, sniperTargetLabel, 8);
                            else
                                TextChangeStringDuration(marker, 8);
                        }
                    }
                }
                DISPLAY_FLAGS(target) |= 0x8000;
            }
        }
        {
            register int32_t active_health __asm__("$2") = HALF_AT(PTR_AT(target, 24), 8);
            register unsigned night_vision __asm__("$2");
            KEEP(active_health);
            if (active_health <= 0)
                goto mark_hit;
            night_vision = can_mark;
            KEEP(night_vision);
            if (night_vision && label && !gNPCNightVisionStringsOn) {
                register uint8_t *marker_state __asm__("$2") = DATA(sniper);
                register int32_t marker_id __asm__("$4");
                register int32_t absent __asm__("$8") = -1;
                KEEP(absent);
                KEEP(marker_state);
                marker_id = WORD_AT(marker_state, 1368);
                KEEP(marker_id);
                if (marker_id == absent)
                    WORD_AT(DATA(sniper), 1368) =
                        InterfaceAddMarker(WORD_AT(marker_state, 216), target, label, 8);
                else
                    TextChangeStringDuration(marker_id, 8);
            }
        }
mark_hit:
        {
            register uint8_t *target_state __asm__("$2") = PTR_AT(target, 20);
            register uint32_t state_flags __asm__("$3");
            KEEP(target_state);
            state_flags = WORD_AT(target_state, 232);
            KEEP(state_flags);
            WORD_AT(target_state, 232) = state_flags | 0x4000;
        }
        {
            register unsigned weapon_index __asm__("$2") = weapon - 14;
            KEEP(weapon_index);
            if (weapon_index >= 2)
                return;
        }
        sub_count = 0;
        if (!(hit_flags & 1) && (!PENETRATION_FLAGS(hit_flags) || STOPS_TRACE(target)))
            return;
        KEEP(sub_count);

        {
            register int32_t count_value __asm__("$8") = LOAD_COUNT();
            register unsigned in_range __asm__("$2");
            following = scan + 1;
            KEEP(following);
            in_range = following < count_value;
            KEEP(in_range);
            if (!in_range)
                return;
        }
        {
            register uint8_t *base __asm__("$8");
            register uint32_t offset __asm__("$2") = sub_count << 1;
            KEEP(offset);
            __asm__ volatile ("lw %0,%1" : "=r"(base) : "m"(scratch.results));
            subsequent = (uint8_t *)(offset + (uintptr_t)base);
        }
        KEEP(subsequent);
following_body:
        {
            register SniperHit *next __asm__("$19");
            register int32_t hit_index __asm__("$2") = following << 2;
            register int32_t skip_type __asm__("$8");
            register int32_t actual_type __asm__("$2");
            __asm__ volatile ("lw %0,losHitsSorted(%1)"
                              : "=r"(next) : "r"(hit_index), "m"(losHitsSorted[0]));
            actual_type = ((const volatile SniperHit *)next)->type;
            __asm__ volatile ("li %0,2" : "=r"(skip_type) : "r"(actual_type));
            if (actual_type == skip_type)
                goto next_following;
            {
                register int32_t next_id __asm__("$2") = HIT_ID(next);
                KEEP(next_id);
                id = next_id;
                KEEP(id);
            }
            if (id < 0)
                return;
            target = sniperObjects[id];
            {
                register int32_t actor_type __asm__("$8");
                register unsigned actual_type __asm__("$2") = ((const volatile uint8_t *)target)[38];
                __asm__ volatile ("li %0,2" : "=r"(actor_type) : "r"(actual_type));
                if (actual_type != actor_type)
                    return;
            }
            hit_flags = HMDLOSLoop(PTR_AT(target, 8));
            if (!(hit_flags & 1) && (!PENETRATION_FLAGS(hit_flags) || STOPS_TRACE(target)))
                return;
            {
                register unsigned offset __asm__("$2") = sub_count << 4;
                register uint8_t *base __asm__("$8");
                register uint32_t first __asm__("$3");
                register uint32_t second __asm__("$4");
                register uint32_t third __asm__("$5");
                register uint32_t fourth __asm__("$6");
                KEEP(offset);
                HALF_AT(subsequent, 16) = id;
                __asm__ volatile ("lw %0,%1" : "=r"(base) : "m"(scratch.results));
                ++sub_count;
                offset += (uintptr_t)base;
                KEEP(offset);
                __asm__ volatile ("lw %0,%4\n\tlw %1,%5\n\tlw %2,%6\n\tlw %3,%7"
                                  : "=r"(first), "=r"(second), "=r"(third), "=r"(fourth)
                                  : "m"(next->details[0]), "m"(next->details[1]),
                                    "m"(next->details[2]), "m"(next->details[3]));
                results = (SniperResults *)(uintptr_t)offset;
                results->subsequent_details[0][0] = first;
                results->subsequent_details[0][1] = second;
                results->subsequent_details[0][2] = third;
                results->subsequent_details[0][3] = fourth;
            }
            subsequent += 2;
            if (sub_count >= 4)
                return;
            HALF_AT(subsequent, 16) = SMALL(-1);
next_following:
                {
                    register int32_t count_value __asm__("$8") = LOAD_COUNT();
                    register unsigned in_range __asm__("$2");
                    ++following;
                    KEEP(following);
                    in_range = following < count_value;
                    KEEP(in_range);
                    if (in_range)
                        goto following_body;
                }
            }
        return;
next_target:
            {
                register SniperResults *out __asm__("$8");
                __asm__ volatile ("lw %0,%1" : "=r"(out) : "m"(scratch.results));
                out->alternate_id = id;
            }
            CLEAR_DISPLAY_FLAGS(target);
next_scan:
            {
                register int32_t count_value __asm__("$8") = LOAD_COUNT();
                register unsigned in_range __asm__("$2");
                ++scan;
                KEEP(scan);
                in_range = scan < count_value;
                KEEP(in_range);
                if (!in_range)
                    break;
            }
        } while (1);
#undef STOPS_TRACE
#undef HIT_ID
#undef PENETRATION_FLAGS
#undef CLEAR_DISPLAY_FLAGS
#undef SMALL
#undef LOAD_COUNT
#undef KEEP
#undef DISPLAY_FLAGS
#undef DATA
#undef PTR_AT
#undef HALF_AT
#undef WORD_AT
}
