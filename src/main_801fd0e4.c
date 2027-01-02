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
f64 sin(f64);
f64 cos(f64);
f32 angleABf(f32, f32, f32, f32);

void func_801fd0e4(u8* npc);
void func_801fd0e4(u8* npc) {
    u8* work = (u8*)PTR(npc, 0x518);
    if (R32(npc, 0x2ec) == 0) {
        F32(npc, 0x3f0) = (F32(work, 0x3654) * F32(npc, 0x444)) * (f32)sin(0.01745329238474369f * F32(work, 0x366c));
        F32(npc, 0x3f4) = (F32(work, 0x3654) * F32(npc, 0x444)) * -(f32)cos(0.01745329238474369f * F32(work, 0x366c));
        F32(npc, 0x3f8) = 0.0f;
        F32(work, 0x3664) = angleABf(F32(work, 0x3690), F32(work, 0x3694), F32(npc, 0x2a0), F32(npc, 0x2a4));
        F32(npc, 0x2a8) = F32(work, 0x36a4);
    } else {
        f32 s1 = (f32)sin(0.01745329238474369f * F32(work, 0x366c));
        f32 s2 = (f32)sin(0.01745329238474369f * F32(work, 0x3670));
        F32(npc, 0x3f0) = ((F32(work, 0x3654) * F32(npc, 0x444)) * s2) * s1;
        f32 c1 = (f32)cos(0.01745329238474369f * F32(work, 0x366c));
        s2 = (f32)sin(0.01745329238474369f * F32(work, 0x3670));
        F32(npc, 0x3f4) = ((F32(work, 0x3654) * F32(npc, 0x444)) * s2) * -c1;
        F32(npc, 0x3f8) = (F32(work, 0x3654) * F32(npc, 0x444)) * (f32)cos(0.01745329238474369f * F32(work, 0x3670));
        F32(work, 0x3664) = angleABf(F32(npc, 0x2a8), F32(work, 0x3694), F32(work, 0x3698), F32(npc, 0x2a4));
    }
    if (F32(work, 0x3690) != F32(npc, 0x2a0) || F32(work, 0x3694) != F32(npc, 0x2a4) || F32(work, 0x3698) != F32(npc, 0x2a8)) {
        if (R32(npc, 0x2ec) == 0) {
            F32(work, 0x3664) = angleABf(F32(work, 0x3690), F32(work, 0x3694), F32(npc, 0x2a0), F32(npc, 0x2a4));
        } else {
            F32(work, 0x3664) = angleABf(F32(npc, 0x2a8), F32(work, 0x3694), F32(work, 0x3698), F32(npc, 0x2a4));
        }
        F32(work, 0x3690) = F32(npc, 0x2a0);
        F32(work, 0x3694) = F32(npc, 0x2a4);
        F32(work, 0x3698) = F32(npc, 0x2a8);
    }
}
}
