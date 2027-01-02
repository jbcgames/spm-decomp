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
void func_801e4540(Vec*, Vec*, f32*, f32*);
s32 irand(s32);
f32 reviseAngle(f32);
f64 sin(f64);
f64 cos(f64);
void PSVECAdd(Vec*, Vec*, Vec*);
void evtSetFloat(u8*, s32, f32);

s32 func_801d3ebc(u8* evt);
s32 func_801d3ebc(u8* evt) {
    u8* npc = (u8*)PTR(evt, 0x168);
    s32* args = (s32*)PTR(evt, 0x14);
    u8* mario = marioGetPtr();
    f32 ang2, ang1;
    Vec off;
    if (R32(npc, 0x2ec) == 0) {
        ang2 = angleABf(F32(npc, 0x2e0), F32(npc, 0x2e4), F32(mario, 0x5c), F32(mario, 0x60));
    } else {
        func_801e4540((Vec*)(npc + 0x2e0), (Vec*)(mario + 0x5c), &ang1, &ang2);
    }
    ang2 = reviseAngle(ang2 + 10.0f * (f32)(irand(6) - 3));
    f32 dist = 150.0f - (f32)irand(20);
    if (R32(npc, 0x2ec) == 0) {
        off.x = dist * (f32)sin(0.01745329238474369f * ang2);
        off.y = dist * -(f32)cos(0.01745329238474369f * ang2);
        off.z = 0.0f;
    } else {
        f32 s2 = (f32)sin(0.01745329238474369f * ang2);
        off.x = (dist * (f32)sin(0.01745329238474369f * ang1)) * s2;
        f32 c2 = (f32)cos(0.01745329238474369f * ang2);
        off.y = (dist * (f32)sin(0.01745329238474369f * ang1)) * -c2;
        off.z = dist * (f32)cos(0.01745329238474369f * ang1);
    }
    PSVECAdd((Vec*)(npc + 0x2e0), &off, &off);
    evtSetFloat(evt, args[0], off.x);
    evtSetFloat(evt, args[1], off.y);
    evtSetFloat(evt, args[2], off.z);
    return 2;
}
}
