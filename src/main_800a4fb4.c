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
extern char lbl_80329918[];
extern u8* gp;
void* effEntry(void);
void* __memAlloc(s32, u32);
s32 func_8005fc64(const char*, const char*);
s32 strcmp(const char*, const char*);
void func_800a5198(void*);

void* func_800a4fb4(s32 type, s32 duration, f64 x, f64 y, f64 z, f32 scale);
void* func_800a4fb4(s32 type, s32 duration, f64 x, f64 y, f64 z, f32 scale) {
    u8* eff = (u8*)effEntry();
    u8* work;
    Vec pos;
    PTR(eff, 0x14) = lbl_80329918;
    R32(eff, 0x8) = 1;
    work = (u8*)__memAlloc(4, 0x8c);
    PTR(eff, 0xc) = work;
    PTR(eff, 0x10) = (void*)func_800a5198;
    U16(eff, 0) |= 2;
    R32(work, 0x0) = type;
    pos.x = (f32)x;
    pos.y = (f32)y;
    pos.z = (f32)z;
    F32(work, 0x4) = (f32)x;
    F32(work, 0x8) = (f32)y;
    F32(work, 0xc) = (f32)z;
    F32(work, 0x10) = scale;
    R16(work, 0x14) = 0;
    if (duration <= 0) {
        duration = 10000;
    }
    R32(work, 0x1c) = duration;
    if (type == 0) {
        R32(work, 0x20) = func_8005fc64(lbl_80329918, lbl_80329918 + 0xb);
        R32(work, 0x24) = 0;
        R32(work, 0x7c) = func_8005fc64(lbl_80329918, lbl_80329918 + 0xd);
    } else {
        R32(work, 0x20) = func_8005fc64(lbl_80329918 + 0xf, lbl_80329918 + 0xb);
        R32(work, 0x24) = func_8005fc64(lbl_80329918 + 0xf, lbl_80329918 + 0xd);
        R32(work, 0x7c) = func_8005fc64(lbl_80329918 + 0xf, lbl_80329918 + 0x1f);
    }
    R16(work, 0x28) = 0;
    R16(work, 0x44) = 0;
    R16(work, 0x60) = 0;
    R16(work, 0x80) = 0;
    F32(work, 0x84) = 10.0f;
    F32(work, 0x88) = 2.200000047683716f;
    R16(work, 0x16) = 0;
    if (strcmp((const char*)(gp + 0x44), lbl_80329918 + 0x21) == 0) {
        R16(work, 0x16) = 1;
    }
    (void)pos;
    return eff;
}
}
