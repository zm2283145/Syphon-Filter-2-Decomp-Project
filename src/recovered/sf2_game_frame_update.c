
#include "sf/psx_inline.h"

void sf_func_8002A7E0(void)
{
typedef struct { char s[7]; } Name7;
typedef struct { uint16_t id; uint16_t pad2; int32_t f4; int32_t owner; uint8_t padC[0x10]; } Task;
typedef struct { int32_t n; Task t[1]; } TaskList;
typedef struct { void (*fn)(Task *); uint8_t pad4[8]; } TaskDef;
typedef struct { uint8_t pad0[4]; void (*fn)(Task *); uint8_t pad8[4]; } TaskDef2;
typedef struct { uint8_t pad0[0x2A]; uint8_t kind; uint8_t pad2B[0x21]; } XEnt;
typedef void (*KindFn)(Task *, int32_t, int32_t, int32_t);

extern uint8_t D_80122378;
extern int32_t D_80122354;
extern int32_t D_80121F84;
extern int32_t D_80121B88;
extern int32_t D_80121BC4;
extern Name7 D_80121BC8;
extern Name7 D_80117DA8[];
extern uint8_t D_80122374;
extern uint8_t D_801222FC;
typedef struct { int32_t h; uint8_t pad4[0xF4]; int32_t k; uint8_t padFC[0x55C - 0xFC]; } Plr;
extern Plr D_8012D79C[2];
extern int32_t D_8012D894[];
extern int32_t D_8012DE28[];
extern uint8_t D_80129520[];
extern TaskList D_8012A020;
extern TaskDef D_8010F340[];
extern TaskDef2 *D_8012E2C8;
extern KindFn D_8010F0F0[];
extern XEnt *D_80121BFC;
extern int32_t *D_80121C00;

void func_8002B608(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
void func_80031B18(void);
void func_800BC8C4(int32_t a);
void func_800A8138(void);
void func_8006B964(void);
void func_80022A98(void);
void func_80050D48(int32_t p);
void func_80033700(int32_t p);
void func_800319F0(void);
void func_8006B9E0(void);
void func_800BC960(void);
void func_80044C54(void);
void func_8002D17C(void);
void func_8002B924(void *a, TaskList *b);
void func_8002AAD8(void);
void func_8002D828(void);
void func_8006B7C0(void);
void func_8002D9E0(void);
void func_80086DFC(void);
void func_8004B438(int32_t p);
void func_8003F190(int32_t p);
void func_800B5AF8(void);
void func_800B6AE0(int32_t a, int32_t b);
void func_8005DC60(void);
void GameCameraUpdateShakeBeforeDisplay(uint8_t *camera);
void func_80031A48(void);
void func_800B1F94(void);


    int32_t i;
    int32_t n;
    int32_t t;
    Task *task;
    int32_t owner;
    uint8_t kind;
    KindFn fn;
    int32_t obj;
    TaskList *l;

    if (D_80122378 == 1) {
        D_80122378 = 2;
        func_8002B608(1, 2, 0xFFFF, 0xFFFF, 0x1C0000, 0, 0, 0);
    }
    D_80122354++;
    SF_SCRATCHPAD_CALL(func_80031B18());
    func_800BC8C4(1);
    func_8006B964();
    func_80022A98();
    SF_SCRATCHPAD_ENTER();
    func_80050D48(D_8012D79C[0].h);
    if (D_80122374 != 0)
        func_80050D48(D_8012D79C[1].h);
    SF_SCRATCHPAD_LEAVE();
    SF_SCRATCHPAD_ENTER();
    func_80033700(D_8012D894[0]);
    if (D_80122374 != 0)
        func_80033700(D_8012DE28[0]);
    SF_SCRATCHPAD_LEAVE();
    func_800319F0();
    func_8006B9E0();
    func_800BC960();
    func_80044C54();
    if (D_80121B88 == 0 || D_80121B88 == 5) {
        t = D_80121BC4;
        if (t != 0) {
            D_80121BC4 = t + 1;
            if (t > 60)
                D_80121BC4 = 0;
            else
                D_80117DA8[0] = D_80121BC8;
        }
        func_8002D17C();
        func_8002B924(D_80129520, &D_8012A020);
        n = D_8012A020.n;
        for (i = 0; i < n; i++) {
            task = &D_8012A020.t[i];
            owner = task->owner;
            if (D_8012A020.n == 0)
                break;
            if (owner == 0xFFFF) {
                D_8010F340[task->id].fn(task);
            } else if (owner == 0xFFFE) {
                D_8012E2C8[task->id].fn(task);
            } else {
                kind = D_80121BFC[owner].kind;
                obj = D_80121C00[owner];
                fn = D_8010F0F0[kind];
                if (fn != 0)
                    fn(task, 0, obj, kind);
            }
        }
    }
    func_8002AAD8();
    func_800BC8C4(0);
    SF_SCRATCHPAD_CALL(func_8002D828());
    func_8006B7C0();
    func_8002D9E0();
    func_800BC960();
    if (D_801222FC == 0)
        func_80086DFC();
    func_8004B438(D_8012D79C[0].h);
    if (D_80122374 != 0)
        func_8004B438(D_8012D79C[1].h);
    func_8003F190(D_8012D79C[0].h);
    if (D_80122374 != 0)
        func_8003F190(D_8012D79C[1].h);
    if (D_80121B88 == 0) {
        func_800B6AE0(0, 0);
    }
    SF_SCRATCHPAD_CALL(func_8005DC60());
    SF_SCRATCHPAD_ENTER();
    GameCameraUpdateShakeBeforeDisplay((uint8_t *)D_8012D894[0]);
    if (D_80122374 != 0)
        GameCameraUpdateShakeBeforeDisplay((uint8_t *)D_8012DE28[0]);
    SF_SCRATCHPAD_LEAVE();
    SF_SCRATCHPAD_CALL(func_80031A48());
    SF_SCRATCHPAD_CALL(func_800B1F94());
    SF_LOAD_DELAY();
}
