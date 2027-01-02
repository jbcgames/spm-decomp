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
s32 camCheck3d(s32);
f32 dispCalcZ(Vec*);
void dispEntry(s32, s32, void*, void*, f32);
void func_800a8e7c(s32, void*);

void func_800a8ca8(void* eff);
void func_800a8ca8(void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    if (U16(eff, 0) & 4) {
        U16(eff, 0) &= ~4;
        effDelete(eff);
        return;
    }
    if (R32(work, 0x28) > R32(work, 0x2c)) {
        effDelete(eff);
        return;
    }
    R32(work, 0x28)++;
    if (U8(work, 0x57)) {
        f32 rotY;
        U8(work, 0x55) = 0;
        if (U8(work, 0x54)) {
            U8(work, 0x55) = U8(work, 0x55) != 1;
        }
        if (func_80061eb8(work + 0x38, 1, &F32(work, 0x4), &F32(work, 0x8), &F32(work, 0xc),
                          &F32(work, 0x1c), &F32(work, 0x10), &F32(work, 0x14),
                          0.0f, 0.0f, 0, &rotY, &F32(work, 0x18))) {
            if (F32(work, 0x10) > F32(work, 0x14)) {
                F32(work, 0x10) = F32(work, 0x14);
            } else {
                F32(work, 0x14) = F32(work, 0x10);
            }
            if (rotY > 90.0f || rotY < -90.0f) {
                U8(work, 0x55) = U8(work, 0x55) != 1;
            }
            if ((rotY == -90.0f || rotY == 180.0f) && !camCheck3d(5)) {
                U8(work, 0x55) = U8(work, 0x55) != 1;
            }
        }
        U8(work, 0x57) = 0;
    }
    {
        Vec pos;
        Vec pos2;
        pos.x = F32(work, 0x4);
        pos.y = F32(work, 0x8);
        pos.z = F32(work, 0xc);
        pos2 = pos;
        dispEntry(5, 13, (void*)func_800a8e7c, eff, dispCalcZ(&pos2));
    }
}
}
