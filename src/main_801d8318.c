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
void* marioGetPtr(void);
f32 angleABf(f32, f32, f32, f32);
f64 sin(f64);
f64 cos(f64);
s32 irand(s32);

s32 func_801d8318(void* evt, s32 isFirstCall);
s32 func_801d8318(void* evt, s32 isFirstCall) {
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* mario = (u8*)marioGetPtr();
    f32 x1 = F32(npc, 0x2a0);
    f32 x2 = x1;
    f32 z1 = F32(npc, 0x2a8);
    f32 z2 = z1;
    f32 dist = 80.0f;
    (void)isFirstCall;

    if (R32(npc, 0x2ec) == 0) {
        if (angleABf(x1, z1, F32(mario, 0x5c), F32(mario, 0x64)) >= 180.0f) {
            dist *= -1.0f;
        }
        x2 += dist;
        x1 += 0.5f * dist;
    } else {
        f32 ang = angleABf(x1, z1, F32(mario, 0x5c), F32(mario, 0x64));
        f32 rad = ang * 0.01745329238474369f;
        x1 += (0.5f * dist) * (f32)sin(rad);
        z1 += (0.5f * dist) * -(f32)cos(ang * 0.01745329238474369f);
        x2 += dist * (f32)sin(ang * 0.01745329238474369f);
        z2 += dist * -(f32)cos(ang * 0.01745329238474369f);
    }
    x2 += (f32)irand(20);
    R32(evt, 0xc0) = (s32)x1;
    R32(evt, 0xc4) = (s32)x2;
    R32(evt, 0xc8) = (s32)z1;
    R32(evt, 0xcc) = (s32)z2;
    return 2;
}
}
