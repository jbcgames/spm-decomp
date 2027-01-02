typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;
typedef double f64;
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx[3][4];
typedef struct { u8 r, g, b, a; } GXColor;
#define R32(p, o) (*(s32*)((u8*)(p) + (o)))
#define U32(p, o) (*(u32*)((u8*)(p) + (o)))
#define R16(p, o) (*(s16*)((u8*)(p) + (o)))
#define U16(p, o) (*(u16*)((u8*)(p) + (o)))
#define R8(p, o) (*(s8*)((u8*)(p) + (o)))
#define U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define F32(p, o) (*(f32*)((u8*)(p) + (o)))
#define PTR(p, o) (*(void**)((u8*)(p) + (o)))

extern "C" {
u8* marioGetPtr(void);
f32 distABf(f32, f32, f32, f32);
f32 angleABf(f32, f32, f32, f32);
f32 PSVECDistance(Vec*, Vec*);
void func_801e4540(Vec*, Vec*, f32*, f32*);
f64 sin(f64);
f64 cos(f64);
void PSVECAdd(Vec*, Vec*, Vec*);

s32 func_801febd0(u8* evt);
s32 func_801febd0(u8* evt) {
    u8* npc = (u8*)PTR(evt, 0x168);
    marioGetPtr();
    u8* work = (u8*)PTR(npc, 0x518);
    f32 dist;
    if (R32(npc, 0x2ec) == 0) {
        dist = distABf(F32(npc, 0x2a0), F32(npc, 0x2a4), F32(work, 0x369c), F32(work, 0x36a0));
        F32(work, 0x366c) = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a4), F32(work, 0x369c), F32(work, 0x36a0));
        F32(work, 0x3670) = 90.0f;
    } else {
        dist = PSVECDistance((Vec*)(npc + 0x2a0), (Vec*)(work + 0x369c));
        func_801e4540((Vec*)(npc + 0x2a0), (Vec*)(work + 0x369c), (f32*)(work + 0x3670), (f32*)(work + 0x366c));
    }
    s32 st = R32(work, 0x36c8);
    if (st == 0) {
        U32(npc, 8) &= ~0x800U;
        F32(work, 0x3654) = 0.0f;
    } else if (st == 1) {
        U32(npc, 8) |= 0x800U;
        if (1.5f < dist) {
            F32(work, 0x3654) = F32(work, 0x365c);
        } else {
            F32(work, 0x3654) = 0.0f;
            F32(npc, 0x2a0) = F32(work, 0x369c);
            F32(npc, 0x2a4) = F32(work, 0x36a0);
            F32(npc, 0x2a8) = F32(work, 0x36a4);
            R32(work, 0x36c8) = 0;
        }
    }
    u8* w2 = (u8*)PTR(npc, 0x518);
    Vec vel;
    f32 s1 = (f32)sin(0.01745329238474369f * F32(w2, 0x366c));
    f32 s2 = (f32)sin(0.01745329238474369f * F32(w2, 0x3670));
    vel.x = ((F32(w2, 0x3654) * F32(npc, 0x444)) * s2) * s1;
    f32 c1 = (f32)cos(0.01745329238474369f * F32(w2, 0x366c));
    s2 = (f32)sin(0.01745329238474369f * F32(w2, 0x3670));
    vel.y = ((F32(w2, 0x3654) * F32(npc, 0x444)) * s2) * -c1;
    vel.z = (F32(w2, 0x3654) * F32(npc, 0x444)) * (f32)cos(0.01745329238474369f * F32(w2, 0x3670));
    PSVECAdd((Vec*)(w2 + 0x36a8), &vel, (Vec*)(w2 + 0x36a8));
    if (R32(npc, 0x2ec) == 0) {
        F32(npc, 0x2a8) = F32(w2, 0x36a4);
    }
    PSVECAdd((Vec*)(work + 0x36a8), (Vec*)(work + 0x36b4), (Vec*)(npc + 0x2a0));
    F32(work, 0x36ec) -= 0.10000000149011612f;
    if (F32(work, 0x36ec) < 12.0f) {
        F32(work, 0x36ec) = 12.0f;
    }
    return 0;
}
}
