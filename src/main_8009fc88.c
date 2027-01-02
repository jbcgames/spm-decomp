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
extern char lbl_80329720[];
void* effEntry(void);
void* __memAlloc(s32, u32);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
f32 frand(f32);
void sincosf(f32, f32*, f32*);
s32 irand(s32);
void func_8009fe70(void*);

void* func_8009fc88(f32 x, f32 y, f32 z);
void* func_8009fc88(f32 x, f32 y, f32 z) {
    u8* eff = (u8*)effEntry();
    u8* work;
    u8* p;
    s32 i;
    PTR(eff, 0x14) = lbl_80329720;
    work = (u8*)__memAlloc(4, 0xa0);
    PTR(eff, 0xc) = work;
    PTR(eff, 0x10) = (void*)func_8009fe70;
    U16(eff, 0) |= 2;
    F32(work, 0x0) = x;
    F32(work, 0x4) = y;
    F32(work, 0x8) = z;
    R32(work, 0x14) = func_8005fc64(lbl_80329720, lbl_80329720 + 0xa);
    R32(work, 0xc) = 0;
    R32(work, 0x10) = func_8005fe84(R32(work, 0x14));
    R32(work, 0x18) = func_8005fc64(lbl_80329720, lbl_80329720 + 0xc);
    R32(work, 0x1c) = func_8005fe84(R32(work, 0x18));

    p = work;
    for (i = 0; i < 4; i++, p += 0x20) {
        f32 r, ang, c, s;
        U8(p, 0x3c) = 1;
        ang = frand(360.0f);
        r = 100.0f + frand(50.0f);
        sincosf(ang, &s, &c);
        F32(p, 0x20) = r * s;
        F32(p, 0x24) = 130.0f + frand(20.0f);
        F32(p, 0x28) = r * c;
        R32(p, 0x38) = (-i * 6) - irand(4);
        F32(p, 0x2c) = 3.0f * -s;
        F32(p, 0x30) = -1.0f;
        F32(p, 0x34) = 3.0f * -c;
    }
    return eff;
}
}
