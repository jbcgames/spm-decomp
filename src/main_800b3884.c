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
extern char lbl_8032a7a8[];
void* effEntry(void);
void* __memAlloc(s32, u32);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
void func_80063198(void*);
void func_800b3eec(void*);
void func_800b3a7c(void*);

void* func_800b3884(s32 type, f32 x, f32 y, f32 z);
void* func_800b3884(s32 type, f32 x, f32 y, f32 z) {
    if (type == 1) {
        u8* eff = (u8*)effEntry();
        u8* work;
        PTR(eff, 0x14) = lbl_8032a7a8;
        work = (u8*)__memAlloc(4, 0x20);
        PTR(eff, 0xc) = work;
        PTR(eff, 0x10) = (void*)func_800b3eec;
        U16(eff, 0) |= 2;
        F32(work, 0x0) = x;
        F32(work, 0x4) = y;
        F32(work, 0x8) = z;
        F32(work, 0xc) = 1.0f;
        F32(work, 0x10) = 0.0f;
        R32(work, 0x14) = func_8005fc64(lbl_8032a7a8 + 0x13, lbl_8032a7a8 + 0x21);
        R32(work, 0x18) = func_8005fe84(R32(work, 0x14));
        R32(work, 0x1c) = 0;
        return eff;
    } else {
        u8* eff = (u8*)effEntry();
        u8* work;
        PTR(eff, 0x14) = lbl_8032a7a8 + 0x13;
        work = (u8*)__memAlloc(4, 0x78);
        PTR(eff, 0xc) = work;
        PTR(eff, 0x10) = (void*)func_800b3a7c;
        U16(eff, 0) |= 2;
        F32(work, 0x0) = x;
        F32(work, 0x4) = y;
        F32(work, 0x8) = z;
        F32(work, 0xc) = x;
        F32(work, 0x10) = y;
        F32(work, 0x14) = z;
        F32(work, 0x18) = 1.0f;
        F32(work, 0x1c) = 0.0f;
        R32(work, 0x20) = 0;
        U8(work, 0x2c) = 1;
        R32(work, 0x30) = func_8005fc64(lbl_8032a7a8 + 0x13, lbl_8032a7a8 + 0x23);
        R32(work, 0x34) = 0;
        R32(work, 0x38) = func_8005fe84(R32(work, 0x30));
        U8(work, 0x3c) = 1;
        R32(work, 0x40) = func_8005fc64(lbl_8032a7a8 + 0x13, lbl_8032a7a8 + 0x25);
        R32(work, 0x44) = 0;
        R32(work, 0x48) = func_8005fe84(R32(work, 0x40));
        U8(work, 0x4c) = 0;
        R32(work, 0x50) = func_8005fc64(lbl_8032a7a8 + 0x13, lbl_8032a7a8 + 0x27);
        R32(work, 0x54) = 0;
        R32(work, 0x58) = func_8005fe84(R32(work, 0x50));
        R32(work, 0x24) = 0;
        func_80063198(work + 0x5c);
        return eff;
    }
}
}
