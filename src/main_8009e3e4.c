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
s32 irand(s32);
f64 cos(f64);
f64 sin(f64);
f32 frand(f32);

void func_8009e3e4(u8* work, s32 idx, Vec* pos, f32 t);
void func_8009e3e4(u8* work, s32 idx, Vec* pos, f32 t) {
    f32 a1 = 0.01745329238474369f * (F32(work, 0x1c) - (f32)irand(20));
    f32 r1 = 0.10000000149011612f * (f32)irand(10) + 11.0f;
    f32 a2 = 0.01745329238474369f * (F32(work, 0x1c) - (f32)irand(80));
    f32 r2 = 0.4000000059604645f * (f32)irand(10) + 6.0f;
    f32 inv = 1.0f - t;
    f32 ang = a1 * inv + a2 * t;
    f32 rad = r1 * inv + r2 * t;
    f32 dx = rad * (f32)cos(ang);
    f32 dy = rad * (f32)sin(ang);
    f32 zoff = frand(3.0f) - 1.5f;
    u8* p = work + idx * 0x20;
    U8(p, 0x3d4) = 1;
    F32(p, 0x3e8) = dx * F32(work, 0x24) + zoff * F32(work, 0x30);
    F32(p, 0x3ec) = dy;
    F32(p, 0x3f0) = dx * F32(work, 0x2c) + zoff * F32(work, 0x38);
    F32(p, 0x3e4) = (f32)irand(360);
    F32(p, 0x3d8) = pos->x - F32(p, 0x3e8);
    F32(p, 0x3dc) = pos->y - F32(p, 0x3ec);
    F32(p, 0x3e0) = pos->z - F32(p, 0x3f0);
    U8(p, 0x3d5) = 0;
}
}
