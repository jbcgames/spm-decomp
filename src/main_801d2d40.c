#include <common.h>
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];

#define U8(p, o)  (*(u8 *)((u8 *)(p) + (o)))
#define S8(p, o)  (*(s8 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define U32(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))

extern u8 *marioGetPtr(void);
extern f32 angleABf(f32, f32, f32, f32);
extern f32 compAngle(f32, f32);
extern f32 reviseAngle(f32);
extern s32 irand(s32);
extern void func_801e4540(Vec *, Vec *, f32 *, f32 *);
extern void evtSetValue(u8 *, s32, s32);
extern f64 sin(f64);
extern f64 cos(f64);

s32 func_801d2d40(u8 *evt);

s32 func_801d2d40(u8 *evt) {
    s32 *args = (s32 *)PTR(evt, 0x14);
    u8 *npc = PTR(evt, 0x168);
    u8 *mario = marioGetPtr();
    f32 deg = 0.017453292f;
    Vec off;

    if (S32(npc, 0x2ec) == 0) {
        f32 a = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a4), F32(mario, 0x5c), F32(mario, 0x60));
        f32 d = compAngle(a, F32(npc, 0x528));
        if (d > 0.0f) {
            F32(npc, 0x528) = reviseAngle(F32(npc, 0x528) + (f32)(47 + irand(6)));
        } else {
            F32(npc, 0x528) = reviseAngle(F32(npc, 0x528) - (f32)(27 + irand(6)));
        }
        off.x = 12.5f * (f32)sin((f64)(deg * F32(npc, 0x528)));
        off.y = -12.5f * (f32)cos((f64)(deg * F32(npc, 0x528)));
        off.z = 0.0f;
        F32(npc, 0x530) = F32(npc, 0x528);
    } else {
        f32 th, ph;
        f32 d1, d2;
        func_801e4540((Vec *)(npc + 0x2a0), (Vec *)(mario + 0x5c), &th, &ph);
        d1 = compAngle(th, F32(npc, 0x528));
        if (d1 > 0.0f) {
            F32(npc, 0x528) = reviseAngle(F32(npc, 0x528) + (f32)(47 + irand(6)));
        } else {
            F32(npc, 0x528) = reviseAngle(F32(npc, 0x528) - (f32)(27 + irand(6)));
        }
        d2 = compAngle(ph, F32(npc, 0x52c));
        if (d2 > 0.0f) {
            F32(npc, 0x52c) = reviseAngle(F32(npc, 0x52c) + (f32)(47 + irand(6)));
        } else {
            F32(npc, 0x52c) = reviseAngle(F32(npc, 0x52c) - (f32)(27 + irand(6)));
        }
        off.x = 12.5f * (f32)sin((f64)(deg * F32(npc, 0x528))) * (f32)sin((f64)(deg * F32(npc, 0x52c)));
        off.y = -12.5f * (f32)cos((f64)(deg * F32(npc, 0x528)));
        off.z = 12.5f * (f32)sin((f64)(deg * F32(npc, 0x528))) * (f32)cos((f64)(deg * F32(npc, 0x52c)));
        F32(npc, 0x530) = angleABf(0.0f, 0.0f, -off.z, off.y);
    }

    evtSetValue(evt, args[0], (s32)(F32(npc, 0x2a0) + off.x));
    evtSetValue(evt, args[1], (s32)(F32(npc, 0x2a4) + off.y));
    evtSetValue(evt, args[2], (s32)(F32(npc, 0x2a8) + off.z));
    evtSetValue(evt, args[3], 0x1b1);
    return 2;
}
