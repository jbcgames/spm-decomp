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
extern char lbl_8032a670[];
void* effEntry(void);
u8* camGetPtr(s32);
void* __memAlloc(s32, u32);
s32 func_8005fc64(const char*, const char*);
s32 irand(s32);
f32 frand(f32);
void func_800b1894(void*);

void* func_800b1670(void);
void* func_800b1670(void) {
    u8* eff = (u8*)effEntry();
    u8* cam = camGetPtr(5);
    PTR(eff, 0x14) = lbl_8032a670;
    u8* work = (u8*)__memAlloc(4, 0x5c);
    PTR(eff, 0xc) = work;
    PTR(eff, 0x10) = (void*)func_800b1894;
    U16(eff, 0) |= 2;
    R32(work, 0) = func_8005fc64(lbl_8032a670 + 0xe, lbl_8032a670 + 0x17);
    R32(work, 4) = func_8005fc64(lbl_8032a670 + 0xe, lbl_8032a670 + 0x1a);
    u8* p = work;
    for (s32 i = 0; i < 3; i++, p += 0x1c) {
        F32(p, 0x8) = F32(cam, 0x168) + (f32)irand(500) - 250.0f;
        F32(p, 0xc) = F32(cam, 0x16c) + (f32)irand(500) - 200.0f;
        F32(p, 0x10) = F32(cam, 0x170) + (f32)irand(500) - 250.0f;
        R16(p, 0x1e) = (s16)irand(360);
        R16(p, 0x1c) = (s16)irand(360);
        R16(p, 0x20) = (s16)(s32)(0.10000000149011612f * (f32)irand(100));
        F32(p, 0x14) = frand(5.0f) - 2.5f;
        F32(p, 0x18) = -0.20000000298023224f - frand(2.5f);
    }
    return eff;
}
}
