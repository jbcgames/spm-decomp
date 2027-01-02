#include <common.h>

extern "C" {
typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { f32 x, y, z; } Vec;
typedef float Mtx34[3][4];
void PSMTXTrans(Mtx34, f32, f32, f32);
void PSMTXScale(Mtx34, f32, f32, f32);
void PSMTXRotRad(Mtx34, char, f32);
void PSMTXConcat(const Mtx34, const Mtx34, Mtx34);
void PSMTXMultVecSR(const Mtx34, const Vec*, Vec*);
f32 PSVECDotProduct(const Vec*, const Vec*);
void PSVECCrossProduct(const Vec*, const Vec*, Vec*);
void PSVECSubtract(const Vec*, const Vec*, Vec*);

extern char lbl_803297e8[];
void* effEntryType(s32);
void* __memAlloc(s32 heap, u32 size);
void func_800a2944(void*);
s32 func_8005fc64(const char*, const char*);
f32 frand(f32);
s32 func_80061eb8(void*, s32, f32, f32, void*, void*, void*, void*, void*, void*, s32, void*, void*);

struct WorkCopy28 {
    u32 d[7];
};

void* func_800a26f0(struct WorkCopy28* src);

void* func_800a26f0(struct WorkCopy28* src) {
    u8* eff = (u8*)effEntryType(1);
    if (eff == NULL) {
        return NULL;
    }
    *(const char**)(eff + 0x14) = lbl_803297e8 + 0x44;
    u8* w = (u8*)__memAlloc(4, 0x114);
    *(void**)(eff + 0xc) = w;
    *(void**)(eff + 0x10) = (void*)func_800a2944;
    *(u16*)(eff + 0x0) |= 2;

    *(struct WorkCopy28*)(w + 0x1c) = *src;
    *(s32*)(w + 0x38) = func_8005fc64(lbl_803297e8, lbl_803297e8 + 0x56);
    *(s32*)(w + 0x3c) = 200;
    *(s32*)(w + 0x40) = 0;

    u8* p = w;
    for (s32 i = 0; i < 4; i++) {
        *(f32*)(p + 0x54) = 1.0f;
        *(f32*)(p + 0x58) = 1.0f;
        *(f32*)(p + 0x5c) = 1.0f;
        *(f32*)(p + 0x60) = frand(360.0f);
        *(f32*)(p + 0x64) = frand(360.0f);
        *(f32*)(p + 0x68) = frand(360.0f);
        *(f32*)(p + 0x6c) = frand(8.0f) - 4.0f;
        *(f32*)(p + 0x70) = frand(8.0f) - 4.0f;
        *(f32*)(p + 0x74) = frand(8.0f) - 4.0f;
        *(f32*)(p + 0x4c) = 15.0f * (frand(0.5f) - 0.25f);
        *(f32*)(p + 0x50) = 15.0f * (0.2f + frand(0.25f));
        *(f32*)(p + 0x44) = 4.0f * *(f32*)(p + 0x4c);
        *(f32*)(p + 0x48) = 4.0f * *(f32*)(p + 0x4c);
        p += 0x34;
    }

    f32 tmp;
    func_80061eb8(w + 0x1c, 1, 0.0f, 0.5f, w + 0x4, w + 0x8, w + 0xc, NULL, w + 0x10, w + 0x14, 0, &tmp, w + 0x18);
    return eff;
}
}
