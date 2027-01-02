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
void effDelete(void*);
s32 func_80061eb8(void*, s32, f32*, f32*, f32*, f32*, f32*, f32*, f32, f32, s32, f32*, f32*);
f32 dispCalcZ(Vec*);
void dispEntry(s32, s32, f32, void*, void*);
void func_800a33b8(s32, void*);
f32 frand(f32);
void func_800a3548(void*, s32, f32, f32);
void func_80094020(s32, s32, f32, f32, f32);

void func_800a3174(void* eff);
void func_800a3174(void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    s16 mode = R16(work, 0);
    if (mode == 0) {
        if (U16(eff, 0) & 4) {
            U16(eff, 0) &= ~4;
            effDelete(eff);
            return;
        }
        if (R32(work, 0x2c) > R32(work, 0x28)) {
            effDelete(eff);
            return;
        }
        f32 a, b, c;
        func_80061eb8(work + 0x40, 1, (f32*)(work + 4), (f32*)(work + 8), (f32*)(work + 0xc), 0, &c, &b, 0.0f, 0.0f, 0, &a, (f32*)(work + 0x18));
        Vec pos, pos2;
        pos.x = F32(work, 4);
        pos.y = F32(work, 8);
        pos.z = F32(work, 0xc);
        pos2 = pos;
        R32(work, 0x2c) += 1;
        dispEntry(5, 0xd, dispCalcZ(&pos2), (void*)func_800a33b8, eff);
    } else if (mode == 1) {
        if (U16(eff, 0) & 4) {
            U16(eff, 0) &= ~4;
            effDelete(eff);
            return;
        }
        if (R32(work, 0x34) >= R32(work, 0x30)) {
            effDelete(eff);
            return;
        }
        R32(work, 0x38) += 1;
        if (R32(work, 0x38) >= R32(work, 0x3c)) {
            R32(work, 0x38) = 0;
            R32(work, 0x34) += 1;
            f32 u = frand(1.0f) - 0.5f;
            f32 v = frand(1.0f);
            f32 px, py, pz, nx, ny, a, b;
            if (func_80061eb8(work + 0x40, 1, &px, &py, &pz, 0, &nx, &ny, u, v, 0, &a, &b) != 0) {
                func_800a3548(work + 0x40, R32(work, 0x5c), u, v);
                func_80094020(2, (U8(work, 2) >> 7) & 1, px, py, pz);
            } else {
                effDelete(eff);
            }
        }
    }
}
}
