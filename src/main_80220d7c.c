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
f32 distABf(f32, f32, f32, f32);
f32 angleABf(f32, f32, f32, f32);
u8* camGetPtr(s32);
f64 sin(f64);
f64 cos(f64);
void evtSetValue(u8*, s32, s32);

s32 func_80220d7c(u8* evt);
s32 func_80220d7c(u8* evt) {
    s32* args = (s32*)PTR(evt, 0x14);
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* mario = marioGetPtr();
    Vec mpos, npos;
    npos.x = F32(npc, 0x2a0);
    npos.y = F32(npc, 0x2a4);
    npos.z = F32(npc, 0x2a8);
    mpos.x = F32(mario, 0x5c);
    mpos.y = F32(mario, 0x60);
    mpos.z = F32(mario, 0x64);
    if (R32(npc, 0x2ec) == 0) {
        mpos.z = npos.z;
    }
    f32 dist = distABf(npos.x, npos.z, mpos.x, mpos.z);
    f32 ang = angleABf(npos.x, npos.z, mpos.x, mpos.z);
    R32(npc, 0x53c) = (s32)ang;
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
    if (R32(camGetPtr(5), 0x158) == 1) {
        ang = (R32(npc, 0x508) > 0) ? 90.0f : 270.0f;
    }
    f32 tx = mpos.x + 20.0f * (f32)sin(0.01745329238474369f * ang);
    f32 ty = npos.y;
    f32 tz = mpos.z + 20.0f * -(f32)cos(0.01745329238474369f * ang);
    s32 near = (dist <= 26.0f);
    evtSetValue(evt, args[0], (s32)tx);
    evtSetValue(evt, args[1], (s32)ty);
    evtSetValue(evt, args[2], (s32)tz);
    evtSetValue(evt, args[3], near);
    return 2;
}
}
