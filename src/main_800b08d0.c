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
extern char lbl_8032a638[];
extern const char* lbl_804094c8[];
extern f32 lbl_804094d4[];
void* effEntryType(s32);
void* __memAlloc(s32, u32);
f64 sqrt(f64);
s32 func_8005fc64(const char*, const char*);
s32 func_800603b0(s32, s32);
void func_800b0ae0(void*);

void* func_800b08d0(s32 type, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, f32 speed);
void* func_800b08d0(s32 type, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, f32 speed) {
    u8* eff = (u8*)effEntryType(1);
    if (!eff) return 0;
    PTR(eff, 0x14) = lbl_8032a638;
    R32(eff, 0x8) = 1;
    u8* work = (u8*)__memAlloc(4, 0x394);
    PTR(eff, 0xc) = work;
    PTR(eff, 0x10) = (void*)func_800b0ae0;
    R32(work, 0) = type;
    F32(work, 0x4) = x0;
    F32(work, 0x8) = y0;
    F32(work, 0xc) = z0;
    f32 dx = x1 - x0;
    f32 dy = y1 - y0;
    f32 dz = z1 - z0;
    f32 d = dx * dx + dy * dy + dz * dz;
    f32 scale = d;
    if (d != 0.0f) {
        d = (f32)sqrt(d);
        scale = speed / d;
    }
    F32(work, 0x1c) = dx * scale;
    F32(work, 0x20) = dy * scale;
    F32(work, 0x24) = dz * scale;
    R32(work, 0x38c) = (s32)(d / speed);
    R32(work, 0x390) = func_800603b0(func_8005fc64(lbl_8032a638, lbl_804094c8[R32(work, 0)]), 0);
    s32 cnt = (s32)(8.0f * lbl_804094d4[type]);
    R32(work, 0x388) = cnt;
    if (cnt > 30) {
        R32(work, 0x388) = 30;
    }
    R32(work, 0x28) = 0;
    U8(work, 0x2c) = 1;
    R32(work, 0x300) = 0;
    R32(work, 0x308) = 0;
    R32(work, 0x304) = 0;
    F32(work, 0x384) = 0.0f;
    return eff;
}
}
