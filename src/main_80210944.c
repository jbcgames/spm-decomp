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
f32 evtGetFloat(void*, s32);
void* marioGetPtr(void);
f32 intplGetValue(s32, s32, s32, f32, f32);
void PSVECScale(Vec*, Vec*, f32);

s32 func_80210944(void* evt, s32 isFirstCall);
s32 func_80210944(void* evt, s32 isFirstCall) {
    s32* args = (s32*)PTR(evt, 0x14);
    Vec dir;
    f32 dist;
    f32 total = 1.0f;
    u8* npc;
    u8* mario;
    f32 prevT, v1, v2;

    dir.x = evtGetFloat(evt, args[0]);
    dir.y = evtGetFloat(evt, args[1]);
    dir.z = evtGetFloat(evt, args[2]);
    dist = evtGetFloat(evt, args[3]);
    npc = (u8*)PTR(evt, 0x168);
    mario = (u8*)marioGetPtr();
    if (isFirstCall) {
        F32(evt, 0x74) = 0.0f;
        F32(mario, 0x134) = 0.0f;
        F32(mario, 0x138) = 0.0f;
        F32(mario, 0x13c) = 0.0f;
    }
    if (F32(npc, 0x444) <= 0.0f) {
        return 0;
    }
    prevT = F32(evt, 0x74);
    F32(evt, 0x74) = prevT + F32(npc, 0x444);
    if (F32(evt, 0x74) > total) {
        F32(evt, 0x74) = total;
    }
    if (F32(evt, 0x74) - prevT <= 0.0f) {
        return 2;
    }
    v1 = intplGetValue(5, (s32)(prevT * 1024.0f), (s32)(total * 1024.0f), 0.0f, dist);
    v2 = intplGetValue(5, (s32)(F32(evt, 0x74) * 1024.0f), (s32)(total * 1024.0f), 0.0f, dist);
    PSVECScale(&dir, &dir, v2 - v1);
    F32(mario, 0x5c) += dir.x;
    F32(mario, 0x60) += dir.y;
    F32(mario, 0x64) += dir.z;
    return 0;
}
}
