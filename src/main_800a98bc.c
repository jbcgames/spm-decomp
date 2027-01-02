#include <common.h>

extern "C" {

typedef struct { u8 r, g, b, a; } GXColor;
typedef struct { f32 x, y, z; } Vec;
typedef f32 Mtx34[3][4];
typedef Mtx34 Mtx;

void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
void PSMTXScale(Mtx m, f32 x, f32 y, f32 z);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);


u8* effEntry(void);
void* __memAlloc(s32 heap, u32 size);
void func_800a9b9c(void* eff);
s32 irand(s32 max);
f32 frand(f32 max);
s32 func_8005fc64(const char* a, const char* b);
extern const char* lbl_80409308[];

u8* func_800a98bc(s32 type, f32 x, f32 y, f32 z, f32 scale);
u8* func_800a98bc(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    u8* eff = effEntry();
    *(const char**)(eff + 0x14) = "shinigami_break";
    u8* w = (u8*)__memAlloc(4, 0xc0);
    *(u8**)(eff + 0xc) = w;
    *(void**)(eff + 0x10) = (void*)func_800a9b9c;
    *(u16*)(eff + 0) |= 2;
    *(f32*)(w + 4) = x;
    *(f32*)(w + 8) = y;
    *(f32*)(w + 0xc) = z;
    *(s32*)(w + 0) = type;
    *(f32*)(w + 0x10) = scale;
    if (type == 2) {
        *(s32*)(w + 0xbc) = 4;
    } else {
        *(s32*)(w + 0xbc) = 1;
    }
    u8* p = w;
    for (s32 i = 0; i < *(s32*)(w + 0xbc); i++, p += 0x28) {
        if (type == 2) {
            *(s16*)(p + 0x34) = (s16)(irand(360) * 8);
            *(s16*)(p + 0x36) = (s16)(irand(360) * 8);
            *(s16*)(p + 0x38) = (s16)(irand(360) * 8);
            *(f32*)(p + 0x28) = 15.0f * (frand(0.5f) - 0.25f);
            *(f32*)(p + 0x2c) = 15.0f * (frand(0.5f) - 0.25f);
            *(f32*)(p + 0x30) = 15.0f * (frand(0.5f) - 0.25f);
            *(f32*)(p + 0x1c) = 4.0f * *(f32*)(p + 0x28);
            *(f32*)(p + 0x20) = 4.0f * *(f32*)(p + 0x2c);
            *(f32*)(p + 0x24) = 4.0f * *(f32*)(p + 0x30);
            *(s16*)(p + 0x40) = 0;
        } else {
            *(f32*)(p + 0x1c) = 0.0f;
            *(f32*)(p + 0x20) = 0.0f;
            *(f32*)(p + 0x24) = 0.0f;
            *(s16*)(p + 0x34) = (s16)(irand(360) * 8);
            *(s16*)(p + 0x36) = (s16)(irand(360) * 8);
            *(s16*)(p + 0x38) = (s16)(irand(360) * 8);
            *(f32*)(p + 0x28) = frand(0.5f) - 0.25f;
            *(f32*)(p + 0x2c) = frand(0.5f) - 0.25f;
            *(f32*)(p + 0x30) = frand(0.5f) - 0.25f;
            *(s16*)(p + 0x40) = 1;
        }
        *(s16*)(p + 0x3a) = (s16)(s32)(8.0f * (frand(8.0f) - 4.0f));
        *(s16*)(p + 0x3c) = (s16)(s32)(8.0f * (frand(8.0f) - 4.0f));
        *(s16*)(p + 0x3e) = (s16)(s32)(8.0f * (frand(8.0f) - 4.0f));
    }
    *(s32*)(w + 0x14) = func_8005fc64("sinigami_break", lbl_80409308[type]);
    *(s16*)(w + 0x18) = 300;
    *(s16*)(w + 0x1a) = 0;
    return eff;
}

}
