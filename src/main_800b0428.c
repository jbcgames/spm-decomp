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
s32 func_80061eb8(void*, s32, f32*, f32*, f32*, s32, f32*, f32*, f32, f32, s32, f32*, f32*);
f32 dispCalcZ(Vec*);
void dispEntry(s32, s32, void*, void*, f32);
void func_800b0610(s32, void*);

void func_800b0428(void* eff);
void func_800b0428(void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    f32 tmp1, tmp2, tmp3;
    Vec pos, pos2;

    if (U16(eff, 0) & 4) {
        U16(eff, 0) &= ~4;
        R32(work, 0x24) = 1;
    }
    switch (R32(work, 0x18)) {
        case 0:
            if (R32(work, 0x30) > R32(work, 0x34)) {
                R32(work, 0x18)++;
                U8(work, 0x28) = 0;
                U8(work, 0x38) = 1;
            }
            break;
        case 1:
            if (R32(work, 0x24) == 1) {
                R32(work, 0x18) = 2;
                U8(work, 0x38) = 0;
                U8(work, 0x4c) = 1;
            } else if (R32(work, 0x24) == 2) {
                F32(work, 0xc) -= 0.01666666753590107f;
                if (F32(work, 0xc) < 0.0f) {
                    effDelete(eff);
                    return;
                }
            }
            break;
        case 2:
            if (R32(work, 0x58) > R32(work, 0x5c)) {
                effDelete(eff);
                return;
            }
            break;
    }
    if (U8(work, 0x28)) R32(work, 0x30)++;
    if (U8(work, 0x38)) R32(work, 0x44)++;
    if (U8(work, 0x4c)) R32(work, 0x58)++;

    func_80061eb8(work + 0x60, 0, &F32(work, 0x0), &F32(work, 0x4), &F32(work, 0x8),
                  0, &tmp1, &tmp2, 0.0f, 0.5f, 0, &F32(work, 0x10), &tmp3);
    pos.x = F32(work, 0x0);
    pos.y = F32(work, 0x4);
    pos.z = F32(work, 0x8);
    pos2 = pos;
    dispEntry(5, 13, (void*)func_800b0610, eff, dispCalcZ(&pos2));
}
}
