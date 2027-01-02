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
f32 angleABf(f32, f32, f32, f32);
f64 sin(f64);
f64 cos(f64);
void func_801e4540(Vec*, Vec*, f32*, f32*);

s32 func_801d7b30(u8* evt);
s32 func_801d7b30(u8* evt) {
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* mario = marioGetPtr();
    Vec pos;
    f32* pAng1 = (f32*)(evt + 0xb8);
    f32* pAng2 = (f32*)(evt + 0xbc);
    pos.x = F32(npc, 0x2a0);
    pos.y = F32(npc, 0x2a4);
    pos.z = F32(npc, 0x2a8);
    pos.y += 20.0f;
    if (R32(npc, 0x2ec) == 0) {
        f32 ang = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a4), F32(mario, 0x5c), F32(mario, 0x60));
        *pAng1 = ang;
        if (ang > 180.0f && ang < 360.0f) {
            R32(npc, 0x508) = -1;
        } else {
            R32(npc, 0x508) = 1;
        }
        pos.x += 8.0f * (f32)sin(0.01745329238474369f * *pAng1);
        pos.y += 8.0f * -(f32)cos(0.01745329238474369f * *pAng1);
        pos.z += 1.0f;
    } else {
        f32 ang = angleABf(F32(npc, 0x2a8), F32(npc, 0x2a4), F32(mario, 0x64), F32(mario, 0x60));
        *pAng1 = ang;
        if (ang > 180.0f && ang < 360.0f) {
            R32(npc, 0x508) = -1;
        } else {
            R32(npc, 0x508) = 1;
        }
        func_801e4540((Vec*)(npc + 0x2a0), (Vec*)(mario + 0x5c), pAng1, pAng2);
        f32 s2 = (f32)sin(0.01745329238474369f * *pAng2);
        f32 s1 = (f32)sin(0.01745329238474369f * *pAng1);
        pos.x += (8.0f * s1) * s2;
        f32 c2 = (f32)cos(0.01745329238474369f * *pAng2);
        s1 = (f32)sin(0.01745329238474369f * *pAng1);
        pos.y += (8.0f * s1) * -c2;
        pos.z += 8.0f * (f32)cos(0.01745329238474369f * *pAng1);
    }
    F32(evt, 0xc0) = pos.x;
    F32(evt, 0xc4) = pos.y;
    F32(evt, 0xc8) = pos.z;
    return 2;
}
}
