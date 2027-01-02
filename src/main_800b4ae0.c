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
extern char lbl_8032a820[];
void* effEntry(void);
void* __memAlloc(s32, u32);
s32 func_8005fc64(const char*, const char*);
s32 irand(s32);
f32 frand(f32);
s32 func_8005fe84(s32);
void func_800b4ebc(void*);

void* func_800b4ae0(f32 x, f32 y, f32 z, f32 vx, f32 vy);
void* func_800b4ae0(f32 x, f32 y, f32 z, f32 vx, f32 vy) {
    u8* eff = (u8*)effEntry();
    PTR(eff, 0x14) = lbl_8032a820 + 0x1a;
    u8* work = (u8*)__memAlloc(4, 0xf0);
    PTR(eff, 0xc) = work;
    PTR(eff, 0x10) = (void*)func_800b4ebc;
    U16(eff, 0) |= 2;
    R32(work, 0) = func_8005fc64(lbl_8032a820 + 0xe, lbl_8032a820 + 0x2c);
    R32(work, 4) = func_8005fc64(lbl_8032a820 + 0xe, lbl_8032a820 + 0x2e);
    R32(work, 8) = func_8005fc64(lbl_8032a820 + 0xe, lbl_8032a820 + 0x30);
    R32(work, 0x10) = 0;
    F32(work, 0x14) = x;
    F32(work, 0x18) = y;
    F32(work, 0x1c) = z;
    F32(work, 0x20) = vx;
    F32(work, 0x24) = vy;
    F32(work, 0x28) = -0.5f;
    F32(work, 0x2c) = (f32)irand(360);
    F32(work, 0x30) = 4.0f + frand(2.0f);
    if (irand(1) != 0) {
        F32(work, 0x30) *= -1.0f;
    }
    R32(work, 0xc) = 0;
    R32(work, 0xe8) = func_8005fe84(R32(work, 0));
    R32(work, 0xec) = func_8005fe84(R32(work, 4));
    for (s32 i = 0; i < 6; i++) {
        u8* p = work + i * 0x10;
        R32(p, 0x34) = 0;
        F32(p, 0x38) = 0.0f;
        F32(p, 0x3c) = 0.0f;
        R32(p, 0x40) = 0;
    }
    for (s32 i = 0; i < 3; i++) {
        u8* p = work + i * 0x1c;
        R32(p, 0x94) = 0;
        R32(p, 0xac) = 0;
    }
    return eff;
}
}
