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
f32 func_801317a0(void);
f32 func_801318bc(void);
s32 hitCheckVecFilter(void*, void*);
void func_80132eb0(void);
u8* camGetPtr(s32);

typedef struct {
    u8 pad0[0xc];
    Vec start;
    Vec dir;
    u8 pad24[4];
    f32 hitY;
    u8 pad2c[0x10];
    f32 dist;
    void* userData;
} HitWork;

s32 func_801e27a4(void);
s32 func_801e27a4(void) {
    u8* mario = marioGetPtr();
    Vec pos;
    pos.x = F32(mario, 0x5c);
    pos.y = F32(mario, 0x60);
    pos.z = F32(mario, 0x64);
    f32 maxY = pos.y;
    f32 width = func_801317a0();
    f32 height = func_801318bc();
    if (height <= 50.0f) {
        height = 50.0f;
    }
    HitWork hit;
    Vec dir = { 0.0f, -1.0f, 0.0f };
    pos.y += height;
    hit.dist = height + 10.0f;
    hit.start = pos;
    hit.dir = dir;
    hit.userData = 0;
    if (hitCheckVecFilter(&hit, (void*)func_80132eb0) && hit.hitY > maxY) {
        maxY = hit.hitY;
    }
    if (R32(camGetPtr(5), 0x158) == 1) {
        hit.start.x += 0.5f * width;
        if (hitCheckVecFilter(&hit, (void*)func_80132eb0) && hit.hitY > maxY) {
            maxY = hit.hitY;
        }
        hit.start.x -= 0.5f * width;
        if (hitCheckVecFilter(&hit, (void*)func_80132eb0) && hit.hitY > maxY) {
            maxY = hit.hitY;
        }
    } else {
        hit.start.z += 0.5f * width;
        if (hitCheckVecFilter(&hit, (void*)func_80132eb0) && hit.hitY > maxY) {
            maxY = hit.hitY;
        }
        hit.start.z -= 0.5f * width;
        if (hitCheckVecFilter(&hit, (void*)func_80132eb0) && hit.hitY > maxY) {
            maxY = hit.hitY;
        }
    }
    if (F32(mario, 0x60) < maxY) {
        F32(mario, 0x60) = maxY;
    }
    return 2;
}
}
