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
extern char lbl_80329490[];
void* effEntry(void);
void* __memAlloc(s32, u32);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
s32 irand(s32);
void func_800989c8(void*);

void* func_800987a4(s32 type, f32 x, f32 y, f32 z, f32 scale);
void* func_800987a4(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    u8* eff = (u8*)effEntry();
    u8* work;
    PTR(eff, 0x14) = lbl_80329490;
    work = (u8*)__memAlloc(4, 0x3c);
    PTR(eff, 0xc) = work;
    PTR(eff, 0x10) = (void*)func_800989c8;
    U16(eff, 0) |= 2;
    R32(work, 0x0) = type;
    switch (type) {
        case 0:
        case 2:
            R32(work, 0x1c) = func_8005fc64(lbl_80329490 + 0xe, lbl_80329490 + 0x18);
            R32(work, 0x20) = func_8005fc64(lbl_80329490 + 0xe, lbl_80329490 + 0x1a);
            F32(work, 0x24) = (f32)(irand(3) * 90);
            F32(work, 0x28) = (f32)(irand(3) * 90);
            break;
        case 1:
            R32(work, 0x1c) = func_8005fc64(lbl_80329490 + 0x1c, lbl_80329490 + 0x1a);
            break;
    }
    R32(work, 0x14) = 0;
    F32(work, 0x10) = scale;
    F32(work, 0x4) = x;
    F32(work, 0x8) = y;
    F32(work, 0xc) = z;
    R32(work, 0x18) = func_8005fe84((s32)(U32(work, 0x1c) | 0xffff));
    R32(work, 0x2c) = -1;
    U8(work, 0x30) = 1;
    U8(work, 0x31) = 0;
    R16(work, 0x32) = 0;
    R16(work, 0x34) = 0;
    R32(work, 0x38) = 5;
    return eff;
}
}
