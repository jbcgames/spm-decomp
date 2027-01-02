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
f32 angleABf(f32, f32, f32, f32);
f32 compAngle(f32, f32);

s32 func_80205cfc(void* npc, void* other);
s32 func_80205cfc(void* npc, void* other) {
    s32 st;
    f32 faceAng, toAng;
    if (other == 0) return 0;
    if (R32(npc, 0x2f8) != 1) return 0;
    if (F32(npc, 0x460) > F32(npc, 0x450)) return 0;
    if (R32(other, 0x314) == 5) return 0;
    st = R32(other, 0x2f8);
    if (st != 3 && st != 5) return 0;
    if (U32(other, 0x398) & 0x80000708) return 0;
    if (!(U32(other, 0x10) & 3)) return 0;
    if (st == 3 && R32(npc, 0x518) == 0) return 0;
    if (st == 5 && R32(npc, 0x51c) == 0) return 0;

    if (R32(npc, 0x2ec) == 0) {
        faceAng = (R32(npc, 0x508) == 1) ? 90.0f : 270.0f;
        toAng = angleABf(F32(other, 0x2a0), 0.0f, F32(npc, 0x2a0), 0.0f);
    } else {
        faceAng = (R32(npc, 0x508) == 1) ? 180.0f : 0.0f;
        toAng = angleABf(F32(other, 0x2a0), F32(other, 0x2a8), F32(npc, 0x2a0), F32(npc, 0x2a8));
    }
    if (R32(other, 0x40c) != 0) {
        f64 d = compAngle(faceAng, F32(other, 0x3b4));
        if (d < 0.0) d = -d;
        if (d < 90.0) return 0;
        d = compAngle(toAng, F32(other, 0x3b4));
        if (d < 0.0) d = -d;
        if (d > 90.0) return 0;
    }
    return 1;
}
}
