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
extern char lbl_80329a00[];
extern u8* gp;
void* effEntry(void);
void* __memAlloc(s32, u32);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
s32 strcmp(const char*, const char*);
void func_800a6b08(void*);

void* func_800a6880(s32 type, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz);
void* func_800a6880(s32 type, f32 x, f32 y, f32 z, f32 sx, f32 sy, f32 sz) {
    u8* eff = (u8*)effEntry();
    PTR(eff, 0x14) = lbl_80329a00;
    u8* work = (u8*)__memAlloc(4, 0x2cc);
    PTR(eff, 0xc) = work;
    PTR(eff, 0x10) = (void*)func_800a6b08;
    U16(eff, 0) |= 2;
    F32(work, 0xc) = x;
    F32(work, 0x10) = y;
    F32(work, 0x14) = z;
    F32(work, 0x18) = sx;
    F32(work, 0x1c) = sy;
    F32(work, 0x20) = sz;
    R32(work, 0) = type;
    U8(work, 0x28) = 1;
    if (type == 0) {
        R32(work, 0x4) = func_8005fc64(lbl_80329a00 + 0xa, lbl_80329a00 + 0x14);
        R32(work, 0x8) = func_8005fc64(lbl_80329a00 + 0xa, lbl_80329a00 + 0x16);
        R32(work, 0x3c) = func_8005fc64(lbl_80329a00 + 0xa, lbl_80329a00 + 0x18);
    } else {
        R32(work, 0x4) = func_8005fc64(lbl_80329a00 + 0x1a, lbl_80329a00 + 0x14);
        R32(work, 0x8) = func_8005fc64(lbl_80329a00 + 0x1a, lbl_80329a00 + 0x16);
        R32(work, 0x3c) = func_8005fc64(lbl_80329a00 + 0x1a, lbl_80329a00 + 0x18);
    }
    R32(work, 0x24) = 0;
    R32(work, 0x30) = 0;
    R32(work, 0x38) = 0;
    R32(work, 0x40) = 0;
    R32(work, 0x44) = func_8005fe84(R32(work, 0x3c));
    for (s32 i = 0; i < 64; i++) {
        U8(work, 0x48 + i * 10) = 0;
    }
    U8(work, 0x2c8) = 0;
    U8(work, 0x2c9) = 0;
    U8(work, 0x2ca) = strcmp((const char*)(gp + 0x44), lbl_80329a00 + 0x24) != 0;
    return eff;
}
}
