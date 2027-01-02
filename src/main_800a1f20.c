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
extern char lbl_803297e8[];
void* effEntryType(s32);
void* __memAlloc(s32, u32);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
f32 frand(f32);
void func_800a2164(void*);

void* func_800a1f20(s32 type, s32 param, f32 x, f32 y, f32 z, f32 scale);
void* func_800a1f20(s32 type, s32 param, f32 x, f32 y, f32 z, f32 scale) {
    u8* eff = (u8*)effEntryType(1);
    if (!eff) return 0;
    PTR(eff, 0x14) = lbl_803297e8 + 0x2c;
    u8* work = (u8*)__memAlloc(4, 0xd0);
    PTR(eff, 0xc) = work;
    PTR(eff, 0x10) = (void*)func_800a2164;
    U16(eff, 0) |= 2;
    R32(work, 0) = type;
    F32(work, 4) = x;
    F32(work, 8) = y;
    F32(work, 0xc) = z;
    F32(work, 0x10) = scale;
    R32(work, 0x14) = func_8005fc64(lbl_803297e8, lbl_803297e8 + 0x3e);
    R32(work, 0x18) = func_8005fe84(R32(work, 0x14));
    R32(work, 0x58) = func_8005fc64(lbl_803297e8, lbl_803297e8 + 0x40);
    R32(work, 0x5c) = func_8005fe84(R32(work, 0x58));
    R32(work, 0x9c) = func_8005fc64(lbl_803297e8, lbl_803297e8 + 0x42);
    R32(work, 0xa0) = func_8005fe84(R32(work, 0x9c));
    u8* p = work;
    for (s32 i = 0; i < 3; i++, p += 0x14) {
        R32(p, 0x2c) = -i * 5;
        F32(p, 0x1c) = 0.0f;
        F32(p, 0x20) = 0.0f;
        F32(p, 0x24) = frand(3.0f) - 1.5f;
        F32(p, 0x28) = frand(3.0f) - 1.5f;
    }
    p = work;
    for (s32 i = 0; i < 3; i++, p += 0x14) {
        R32(p, 0x70) = -i * 5;
        F32(p, 0x60) = 0.0f;
        F32(p, 0x64) = 0.0f;
        F32(p, 0x68) = frand(3.0f) - 1.5f;
        F32(p, 0x6c) = frand(3.0f) - 1.5f;
    }
    p = work;
    for (s32 i = 0; i < 2; i++, p += 0x14) {
        R32(p, 0xb4) = -i * 10;
        F32(p, 0xa4) = 0.0f;
        F32(p, 0xa8) = 0.0f;
        F32(p, 0xac) = frand(3.0f) - 1.5f;
        F32(p, 0xb0) = frand(3.0f) - 1.5f;
    }
    R32(work, 0xcc) = param;
    return eff;
}
}
