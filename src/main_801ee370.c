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
s32 evtGetValue(void*, s32);
void* marioGetPtr(void);
f32 angleABf(f32, f32, f32, f32);
f64 sin(f64);
f64 cos(f64);
void func_80099de8(void*, s32*, f32*, f32*, f32*);
void func_80099dbc(void*, f32, f32, f32);

s32 func_801ee370(void* evt, s32 isFirstCall);
s32 func_801ee370(void* evt, s32 isFirstCall) {
    s32* args = (s32*)PTR(evt, 0x14);
    s32 ms = evtGetValue(evt, args[0]);
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* mario = (u8*)marioGetPtr();
    f32 ang;

    if (isFirstCall) {
        F32(evt, 0x74) = (f32)ms * 0.0010000000474974513f;
    }
    ang = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a8), F32(mario, 0x5c), F32(mario, 0x64));
    F32(npc, 0x3f0) += (150.0f * F32(npc, 0x444)) * (f32)sin(ang * 0.01745329238474369f);
    F32(npc, 0x3f8) += (150.0f * F32(npc, 0x444)) * -(f32)cos(ang * 0.01745329238474369f);
    F32(evt, 0x74) -= F32(npc, 0x444);
    if (F32(evt, 0x74) <= 0.0f) {
        void* eff = PTR(npc, 0x52c);
        s32 dummy;
        f32 ex, ey, ez;
        Vec zero;
        func_80099de8(eff, &dummy, &ex, &ey, &ez);
        func_80099dbc(eff, ex, ey, ez);
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        F32(npc, 0x3f0) = zero.x;
        F32(npc, 0x3f4) = zero.y;
        F32(npc, 0x3f8) = zero.z;
        F32(npc, 0x2a0) = ex;
        F32(npc, 0x2a8) = ez;
        if (F32(npc, 0x2a8) <= -120.0f) F32(npc, 0x2a8) = -120.0f;
        if (F32(npc, 0x2a8) >= 120.0f) F32(npc, 0x2a8) = 120.0f;
        if (F32(npc, 0x2a0) <= -650.0f) F32(npc, 0x2a0) = -650.0f;
        if (F32(npc, 0x2a0) >= 650.0f) F32(npc, 0x2a0) = 650.0f;
        return 2;
    }
    return 0;
}
}
