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
f64 sin(f64);
f64 cos(f64);
s32 hitCheckVecFilter(void*, void*);
void func_801bcc8c(void);
f32 func_801c38a4(u8*);
f32 func_801c38c4(u8*);
void func_801caab4(u8*, void*);

typedef struct {
    u8 pad0[0xc];
    Vec start;
    Vec dir;
    u8 pad24[0x18];
    f32 dist;
    void* userData;
} HitWork;

s32 func_801f9050(u8* npc, f32 deg, f32 dist);
s32 func_801f9050(u8* npc, f32 deg, f32 dist) {
    f32 rad = 0.01745329238474369f * deg;
    Vec dir2, dir1, pos;
    HitWork hit;
    pos.x = F32(npc, 0x2a0);
    pos.y = F32(npc, 0x2a4);
    pos.z = F32(npc, 0x2a8);
    pos.x += dist * (f32)sin(rad);
    pos.z += dist * -(f32)cos(rad);
    pos.y += 5.0f;
    Vec d1 = { 0.0f, -1.0f, 0.0f };
    dir1 = d1;
    hit.dist = 7.0f;
    hit.start = pos;
    hit.dir = dir1;
    hit.userData = npc;
    if (hitCheckVecFilter(&hit, (void*)func_801bcc8c)) {
        return 0;
    }
    pos.x = F32(npc, 0x2a0);
    pos.y = F32(npc, 0x2a4);
    pos.z = F32(npc, 0x2a8);
    f32 s = (f32)sin(rad);
    pos.x += (dist + 0.44999998807907104f * func_801c38a4(npc)) * s;
    f32 c = (f32)cos(rad);
    pos.z += (dist + 0.44999998807907104f * func_801c38c4(npc)) * -c;
    pos.y += 5.0f;
    Vec d2 = { 0.0f, -1.0f, 0.0f };
    dir2 = d2;
    hit.dist = 7.0f;
    hit.start = pos;
    hit.dir = dir2;
    hit.userData = npc;
    if (hitCheckVecFilter(&hit, (void*)func_801bcc8c)) {
        return 0;
    }
    R32(npc, 0x568) = 3;
    func_801caab4(npc, npc + 0x5ac);
    U32(npc, 0x46c) &= ~0x10U;
    return 1;
}
}
