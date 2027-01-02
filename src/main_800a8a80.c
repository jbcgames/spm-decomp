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
extern char lbl_8032a188[];
void* effEntry(void);
void* __memAlloc(s32, u32);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
void func_80063198(void*);
void func_800a8ca8(void*);

void* func_800a8a80(s32 type, f32 x, f32 y, f32 z, f32 scale);
void* func_800a8a80(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    u8* eff = (u8*)effEntry();
    u8* work;
    Vec zero;
    PTR(eff, 0x14) = lbl_8032a188;
    work = (u8*)__memAlloc(4, 0x58);
    PTR(eff, 0xc) = work;
    PTR(eff, 0x10) = (void*)func_800a8ca8;
    U16(eff, 0) |= 2;
    R32(work, 0x0) = type;
    switch (type) {
        case 0:
            R32(work, 0x30) = func_8005fc64(lbl_8032a188, lbl_8032a188 + 0xf);
            R32(work, 0x34) = func_8005fc64(lbl_8032a188, lbl_8032a188 + 0x11);
            break;
        case 1:
            R32(work, 0x30) = func_8005fc64(lbl_8032a188, lbl_8032a188 + 0xf);
            R32(work, 0x34) = 0;
            break;
        case 2:
            R32(work, 0x30) = 0;
            R32(work, 0x34) = func_8005fc64(lbl_8032a188, lbl_8032a188 + 0x11);
            break;
    }
    R32(work, 0x28) = 0;
    F32(work, 0x4) = x;
    F32(work, 0x8) = y;
    F32(work, 0xc) = z;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    F32(work, 0x1c) = zero.x;
    F32(work, 0x20) = zero.y;
    F32(work, 0x24) = zero.z;
    F32(work, 0x18) = 0.0f;
    F32(work, 0x14) = scale;
    F32(work, 0x10) = scale;
    R32(work, 0x2c) = func_8005fe84(R32(work, 0x30));
    if (R32(work, 0x34) != 0) {
        if (R32(work, 0x2c) > func_8005fe84(R32(work, 0x34))) {
            R32(work, 0x2c) = func_8005fe84(R32(work, 0x34));
        }
    }
    func_80063198(work + 0x38);
    U8(work, 0x54) = 0;
    U8(work, 0x55) = 0;
    U8(work, 0x56) = 1;
    U8(work, 0x57) = 0;
    return eff;
}
}
