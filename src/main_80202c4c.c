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
s32 evtGetValue(void*, s32);
f64 sin(f64);
f64 cos(f64);
void evtSetValue(void*, s32, s32);

s32 func_80202c4c(void* evt, s32 isFirstCall);
s32 func_80202c4c(void* evt, s32 isFirstCall) {
    s32* args = (s32*)PTR(evt, 0x14);
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* mario = (u8*)marioGetPtr();
    s32 mode = evtGetValue(evt, args[0]);
    f32 ang = (f32)evtGetValue(evt, args[1]);
    f32 x, y, z;
    (void)isFirstCall;

    if (R32(npc, 0x2ec) == 0) {
        if (ang > 180.0f && ang < 360.0f) {
            R32(npc, 0x508) = -1;
        } else {
            R32(npc, 0x508) = 1;
        }
    } else {
        if (ang > 90.0f && ang < 270.0f) {
            R32(npc, 0x508) = 1;
        } else {
            R32(npc, 0x508) = -1;
        }
    }
    if (mode == 0) {
        x = F32(mario, 0x5c) + 10.0f * (f32)sin(ang * 0.01745329238474369f);
        y = F32(npc, 0x2a4);
        z = F32(mario, 0x64) + 10.0f * -(f32)cos(ang * 0.01745329238474369f);
    } else {
        x = F32(npc, 0x2a0) + 50.0f * (f32)sin(ang * 0.01745329238474369f);
        y = F32(npc, 0x2a4);
        z = F32(npc, 0x2a8) + 50.0f * -(f32)cos(ang * 0.01745329238474369f);
    }
    evtSetValue(evt, args[2], (s32)x);
    evtSetValue(evt, args[3], (s32)y);
    evtSetValue(evt, args[4], (s32)z);
    return 2;
}
}
