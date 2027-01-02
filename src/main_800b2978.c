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

extern char lbl_8032a6d8[];
extern u8* gp;
void* effEntry(void);
u8* camGetPtr(s32);
void* __memAlloc(s32 heap, u32 size);
void func_800b2c28(void*);
s32 func_8005fc64(const char*, const char*);
s32 func_8005fe84(s32);
s32 strcmp(const char*, const char*);
s32 irand(s32);

void* func_800b2978(void);

void* func_800b2978(void) {
    u8* eff = (u8*)effEntry();
    u8* cam = camGetPtr(5);
    *(const char**)(eff + 0x14) = lbl_8032a6d8;
    u8* w = (u8*)__memAlloc(4, 0x48);
    *(void**)(eff + 0xc) = w;
    *(void**)(eff + 0x10) = (void*)func_800b2c28;
    *(u16*)(eff + 0x0) |= 2;

    s32 h = func_8005fc64(lbl_8032a6d8 + 0xe, lbl_8032a6d8 + 0x17);
    *(s32*)(w + 0x0) = h;
    *(f32*)(w + 0x4) = (f32)func_8005fe84(h);
    *(f32*)(w + 0x8) = -250.0f;

    const char* map = (const char*)(gp + 0x44);
    if (strcmp(map, lbl_8032a6d8 + 0x19) == 0) {
        *(f32*)(w + 0x8) = -410.0f;
    } else if (strcmp(map, lbl_8032a6d8 + 0x19) == 0 ||
               strcmp(map, lbl_8032a6d8 + 0x20) == 0 ||
               strcmp(map, lbl_8032a6d8 + 0x27) == 0 ||
               strcmp(map, lbl_8032a6d8 + 0x2e) == 0) {
        *(f32*)(w + 0x8) = -460.0f;
    } else if (strcmp(map, lbl_8032a6d8 + 0x35) == 0) {
        *(f32*)(w + 0x8) += 600.0f;
    }

    u8* p = w;
    for (s32 i = 0; i < 3; i++, p += 0x14) {
        *(f32*)(p + 0xc) = *(f32*)(w + 0x4) * (f32)(i + 1) / 3.0f;
        if (i == 0) {
            *(f32*)(p + 0x10) = *(f32*)(cam + 0x168) + (f32)irand(200) - 100.0f;
        } else {
            *(f32*)(p + 0x10) = *(f32*)(cam + 0x168) + (f32)irand(800) - 400.0f;
        }
        *(f32*)(p + 0x14) = *(f32*)(cam + 0x16c) + (f32)irand(200) - 100.0f;
        *(f32*)(p + 0x18) = *(f32*)(w + 0x8) + (f32)i;
        *(f32*)(p + 0x1c) = 1.0f;
    }
    return eff;
}
}
