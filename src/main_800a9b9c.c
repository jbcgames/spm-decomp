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
f32 frand(f32);
f32 dispCalcZ(Vec*);
void dispEntry(s32, s32, f32, void*, void*);
void func_800a9db0(s32, void*);

void func_800a9b9c(void* eff);
void func_800a9b9c(void* eff) {
    u8* work = (u8*)PTR(eff, 0xc);
    if (U16(eff, 0) & 4) {
        U16(eff, 0) &= ~4;
        effDelete(eff);
        return;
    }
    if (R16(work, 0x1a) > R16(work, 0x18)) {
        effDelete(eff);
        return;
    }
    u8* p = work;
    for (s32 i = 0; i < R32(work, 0xbc); i++, p += 0x28) {
        F32(p, 0x1c) += F32(p, 0x28);
        F32(p, 0x20) += F32(p, 0x2c);
        F32(p, 0x24) += F32(p, 0x30);
        f32 g = (R32(work, 0) == 2) ? -0.15000000596046448f : -0.05000000074505806f;
        F32(p, 0x2c) += g;
        R16(p, 0x34) += R16(p, 0x3a);
        R16(p, 0x36) += R16(p, 0x3c);
        R16(p, 0x38) += R16(p, 0x3e);
        if (R16(p, 0x40) > 0 && F32(work, 0x8) + F32(p, 0x20) < 0.0f) {
            if (R32(work, 0) == 2) {
                F32(p, 0x2c) *= (-0.20000000298023224f + frand(0.10000000149011612f));
            } else {
                F32(p, 0x2c) *= (-0.4000000059604645f + frand(0.30000001192092896f));
            }
            R16(p, 0x40) -= 1;
        }
    }
    R16(work, 0x1a) += 1;
    Vec pos, pos2;
    pos.x = F32(work, 0x4);
    pos.y = F32(work, 0x8);
    pos.z = F32(work, 0xc);
    pos2 = pos;
    dispEntry(5, 0xd, dispCalcZ(&pos2), (void*)func_800a9db0, eff);
}
}
