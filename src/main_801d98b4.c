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
void* npcGetPartById(void*, s32);
f32 angleABf(f32, f32, f32, f32);
f32 compAngle(f32, f32);
f32 reviseAngle(f32);
void evtSetValue(void*, s32, s32);

s32 func_801d98b4(void* evt, s32 isFirstCall);
s32 func_801d98b4(void* evt, s32 isFirstCall) {
    s32* args = (s32*)PTR(evt, 0x14);
    u8* npc = (u8*)PTR(evt, 0x168);
    u8* mario = (u8*)marioGetPtr();
    u8* part = (u8*)npcGetPartById(npc, 2);
    f32 ang;
    f32 sign;
    f32 rotZ;
    f32 rotX;
    f32* dst;
    f32 base;
    f32 diff;
    (void)isFirstCall;

    if (R32(npc, 0x2ec) == 0) {
        ang = angleABf(F32(npc, 0x2a0), F32(npc, 0x2a4), F32(mario, 0x5c), F32(mario, 0x60));
        sign = 1.0f;
        dst = &rotZ;
    } else {
        ang = angleABf(F32(npc, 0x2a8), F32(npc, 0x2a4), F32(mario, 0x64), F32(mario, 0x60));
        sign = -1.0f;
        dst = &rotX;
    }
    rotZ = 0.0f;
    rotX = 0.0f;
    base = 90.0f + F32(npc, 0x618);
    diff = compAngle(base, ang);
    if (diff < 0.0f) diff = -diff;
    if (90.0f < diff) {
        diff = compAngle(180.0f + base, ang);
        if (diff > 20.0f) diff = 20.0f;
        else if (diff < -20.0f) diff = -20.0f;
        diff *= sign;
        *dst = diff;
        R32(npc, 0x508) = -1;
    } else {
        diff = compAngle(base, ang);
        if (diff > 20.0f) diff = 20.0f;
        else if (diff < -20.0f) diff = -20.0f;
        diff *= sign;
        *dst = diff;
        diff += 180.0f;
        R32(npc, 0x508) = 1;
    }
    F32(part, 0xec) = 20.0f;
    F32(part, 0xc4) = rotX;
    F32(part, 0xcc) = rotZ;
    evtSetValue(evt, args[0], (s32)reviseAngle(diff + F32(npc, 0x618)));
    return 2;
}
}
