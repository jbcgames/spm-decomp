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
extern char lbl_8032a698[];
void* func_800b24cc(s32, f32, f32, f32, f32);
void* effEntryType(s32);
void* __memAlloc(s32, u32);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
void func_800b1f9c(void*);

void* func_800b1d6c(s32 type, f32 x, f32 y, f32 z, f32 scale);
void* func_800b1d6c(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    if (type == 1) {
        return func_800b24cc(type, x, y, z, scale);
    }
    u8* eff = (u8*)effEntryType(1);
    if (!eff) return 0;
    PTR(eff, 0x14) = lbl_8032a698;
    u8* work = (u8*)__memAlloc(4, 0x240);
    PTR(eff, 0xc) = work;
    PTR(eff, 0x10) = (void*)func_800b1f9c;
    U16(eff, 0) |= 2;
    R32(work, 0) = 0;
    R32(work, 4) = type;
    F32(work, 8) = x;
    F32(work, 0xc) = y;
    F32(work, 0x10) = z;
    F32(work, 0x14) = scale;
    R32(work, 0x18) = func_8005fc64(lbl_8032a698 + 0xe, lbl_8032a698 + 0x17);
    R32(work, 0x38) = func_8005fc64(lbl_8032a698 + 0xe, lbl_8032a698 + 0x1a);
    F32(work, 0x30) = 800.0f;
    F32(work, 0x3c) = (f32)func_8005fe84(R32(work, 0x38));
    F32(work, 0x220) = 0.0f;
    F32(work, 0x24) = 1.75f;
    F32(work, 0x28) = -1.75f;
    F32(work, 0x1c) = (-1.75f * F32(work, 0x30)) * 0.5f;
    F32(work, 0x20) = (1.75f * F32(work, 0x30)) * 0.5f;
    F32(work, 0x2c) = 0.0f;
    U8(work, 0x34) = 1;
    for (s32 i = 0; i < 30; i++) {
        U8(work, 0x40 + i * 0x10) = 0;
    }
    return eff;
}
}
