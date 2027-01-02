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


void* func_800a43e8(s32 type, f32 x, f32 y, f32 z, f32 scale);
u8* effEntry(void);
void* __memAlloc(s32 heap, u32 size);
void func_800a3d24(void* eff);
s32 func_8005fc64(const char* a, const char* b);
s32 func_8005fe84(s32 id);

u8* func_800a3a60(s32 type, f32 x, f32 y, f32 z, f32 scale);
u8* func_800a3a60(s32 type, f32 x, f32 y, f32 z, f32 scale) {
    if (type == 1) {
        return (u8*)func_800a43e8(type, x, y, z, scale);
    }
    u8* eff = effEntry();
    const char* name = "item_star";
    *(const char**)(eff + 0x14) = name;
    u8* w = (u8*)__memAlloc(4, 0x518);
    *(u8**)(eff + 0xc) = w;
    *(void**)(eff + 0x10) = (void*)func_800a3d24;
    *(u16*)(eff + 0) |= 2;
    *(s32*)(w + 0) = type;
    *(f32*)(w + 4) = x;
    *(f32*)(w + 8) = y;
    *(f32*)(w + 0xc) = z;
    *(f32*)(w + 0x14) = 0.0f;
    *(f32*)(w + 0x10) = scale;
    *(s32*)(w + 0x18) = func_8005fc64(name, "A");
    *(s32*)(w + 0x34) = func_8005fc64(name, "B");
    *(s32*)(w + 0x220) = func_8005fc64(name, "C");
    *(s32*)(w + 0x30) = 60;
    *(s32*)(w + 0x38) = func_8005fe84(*(s32*)(w + 0x34));
    *(s32*)(w + 0x224) = func_8005fe84(*(s32*)(w + 0x220));
    *(s32*)(w + 0x21c) = 0;
    *(s32*)(w + 0x4f8) = 0;
    *(f32*)(w + 0x24) = 9.0f;
    *(f32*)(w + 0x28) = -9.0f;
    *(f32*)(w + 0x1c) = 0.5f * (-*(f32*)(w + 0x24) * (f32)*(s32*)(w + 0x30));
    *(f32*)(w + 0x20) = 0.5f * (-*(f32*)(w + 0x28) * (f32)*(s32*)(w + 0x30));
    *(s32*)(w + 0x2c) = 0;
    for (s32 i = 0; i < 30; i++) {
        *(u8*)(w + 0x3c + i * 0x10) = 0;
    }
    for (s32 i = 0; i < 30; i++) {
        *(u8*)(w + 0x228 + i * 0x18) = 0;
    }
    return eff;
}

}
