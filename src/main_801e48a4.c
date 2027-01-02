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
s32 evtGetValue(u8*, s32);
u8* evtNpcNameToPtr(u8*, s32);
f32 evtGetFloat(u8*, s32);
void evtSetValue(u8*, s32, s32);
f32 func_801c38b4(u8*);
f32 func_801c38a4(u8*);
f64 fabs(f64);
s32 hitCheckVecFilter(void*, void*);

typedef struct {
    u8 pad0[0xc];
    Vec start;
    Vec dir;
    u8 pad24[0x18];
    f32 dist;
    void* userData;
} HitWork;

s32 func_801e48a4(u8* evt);
s32 func_801e48a4(u8* evt) {
    s32* args = (s32*)PTR(evt, 0x14);
    u8* npc = evtNpcNameToPtr(evt, evtGetValue(evt, args[0]));
    f32 dist = evtGetFloat(evt, args[1]);
    s32 outVar = args[2];
    evtSetValue(evt, outVar, 0);
    HitWork hit;
    hit.start.x = F32(npc, 0x2a0);
    hit.start.y = F32(npc, 0x2a4) + 0.5f * func_801c38b4(npc);
    hit.start.z = F32(npc, 0x2a8);
    hit.dist = 5.0f + ((f32)fabs(dist) + 0.5f * func_801c38a4(npc));
    Vec d0 = { 1.0f, 0.0f, 0.0f };
    hit.dir = d0;
    hit.userData = npc;
    if (R32(npc, 0x2ec) == 0) {
        if (dist >= 0.0f) {
            Vec d = { 1.0f, 0.0f, 0.0f };
            hit.dir = d;
        } else {
            Vec d = { -1.0f, 0.0f, 0.0f };
            hit.dir = d;
        }
    } else {
        if (dist >= 0.0f) {
            Vec d = { 0.0f, 0.0f, 1.0f };
            hit.dir = d;
        } else {
            Vec d = { 0.0f, 0.0f, -1.0f };
            hit.dir = d;
        }
    }
    if (hitCheckVecFilter(&hit, PTR(npc, 0x6d0))) {
        evtSetValue(evt, outVar, 1);
    }
    return 2;
}
}
