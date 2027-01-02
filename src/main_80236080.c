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
s32 rand(void);
f64 cos(f64);
f64 sin(f64);

s32 func_80236080(void* evt, s32 isFirstCall);
s32 func_80236080(void* evt, s32 isFirstCall) {
    u8* npc = (u8*)PTR(evt, 0x168);
    f32 spd, a1, a2, h;

    if (R32(npc, 0x430) == 0 && R32(npc, 0x434) == 0) {
        return 0;
    }
    if (isFirstCall) {
        R32(npc, 0x568) = 0;
        R32(npc, 0x42c) = 0;
        R32(npc, 0x428) = 0;
        F32(npc, 0x440) = 0.0f;
        R32(npc, 0x41c) = 0;
        R32(npc, 0x418) = 0;
        F32(npc, 0x494) = 1.2000000476837158f;
        F32(npc, 0x3b8) = 54.0f;
        R32(npc, 0x51c) = (s32)(360.0f * ((f32)rand() / 32768.0f));
        F32(npc, 0x3b4) = (f32)(s32)(360.0f * ((f32)rand() / 32768.0f));
    }
    if (F32(npc, 0x440) > F32(npc, 0x494)) {
        return 2;
    }
    spd = F32(npc, 0x3b8) * F32(npc, 0x444);
    a1 = (f32)R32(npc, 0x51c);
    a2 = F32(npc, 0x3b4);
    F32(npc, 0x3f4) += spd * -(f32)cos(a1);
    h = spd * (f32)sin(a1);
    if (h < 0.0f) h = -h;
    F32(npc, 0x3f0) += h * (f32)sin(a2);
    F32(npc, 0x3f8) += h * -(f32)cos(a2);
    return 0;
}
}
