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
f64 sin(f64);
f64 cos(f64);
void evtSetValue(void*, s32, s32);

s32 func_8021e654(void* evt, s32 isFirstCall);
s32 func_8021e654(void* evt, s32 isFirstCall) {
    u8* npc = (u8*)PTR(evt, 0x168);
    s32* args = (s32*)PTR(evt, 0x14);
    f32 ang = (f32)R32(npc, 0x538);
    f32 dist = (f32)(irand(50) + 100);
    Vec pos;
    f32 x, y, z, h;
    s32 t = 0;
    (void)isFirstCall;

    pos.x = F32(npc, 0x2a0);
    pos.y = F32(npc, 0x2a4);
    pos.z = F32(npc, 0x2a8);
    x = pos.x + dist * (f32)sin(ang * 0.01745329238474369f);
    y = pos.y;
    z = pos.z + dist * -(f32)cos(ang * 0.01745329238474369f);
    h = (f32)(irand(60) + 40);
    switch (R32(npc, 0x49c)) {
        case 0xd3:
            t = 1000;
            break;
        case 0xd6:
            t = 670;
            break;
        case 0xd9:
            t = 500;
            break;
        case 0xdc:
            t = 500;
            break;
    }
    evtSetValue(evt, args[0], (s32)x);
    evtSetValue(evt, args[1], (s32)y);
    evtSetValue(evt, args[2], (s32)z);
    evtSetValue(evt, args[3], (s32)h);
    evtSetValue(evt, args[4], t);
    return 2;
}
}
