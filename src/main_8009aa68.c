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


void func_8005f82c(s32 id, Mtx m, f32 frame);
void func_8005fbe4(s32 mode);
void func_8005fab0(GXColor col);

void func_8009aa68(s32 camId, u8* eff);
void func_8009aa68(s32 camId, u8* eff) {
    (void)camId;
    u8* w = *(u8**)(eff + 0xc);
    Mtx base, tmp, sub;
    PSMTXTrans(base, *(f32*)(w + 4), *(f32*)(w + 8), *(f32*)(w + 0xc));
    PSMTXRotRad(tmp, 'y', 0.01745329238474369f * *(f32*)(w + 0x14));
    PSMTXConcat(base, tmp, base);
    PSMTXScale(tmp, *(f32*)(w + 0x10), *(f32*)(w + 0x10), 0.10000000149011612f);
    PSMTXConcat(base, tmp, base);
    PSMTXRotRad(tmp, 'z', 0.01745329238474369f * *(f32*)(w + 0x44));
    PSMTXConcat(base, tmp, tmp);
    func_8005f82c(*(s32*)((w + *(s32*)(w + 0) * 4) + 0x18), tmp, (f32)(*(s32*)(w + 0x34) - 1));
    if (*(s32*)(w + 0x4c) != 0) {
        func_8005fbe4(1);
        func_8005fab0((GXColor){ 0, 0, 0, 0xff });
        func_8005f82c(*(s32*)(w + 0x24), base, (f32)(*(s32*)(w + 0x50) - 1));
        func_8005fbe4(0);
        func_8005fab0((GXColor){ 0xff, 0xff, 0xff, 0xff });
    }
    u8* p = w;
    for (s32 i = 0; i < 3; i++, p += 0x34) {
        if (*(s32*)(p + 0x5c) != 0) {
            PSMTXTrans(tmp, *(f32*)(p + 0x7c), *(f32*)(p + 0x80), 0.0f);
            PSMTXConcat(base, tmp, sub);
            PSMTXRotRad(tmp, 'x', 0.01745329238474369f * *(f32*)(p + 0x64));
            PSMTXConcat(sub, tmp, sub);
            PSMTXRotRad(tmp, 'y', 0.01745329238474369f * *(f32*)(p + 0x6c));
            PSMTXConcat(sub, tmp, sub);
            PSMTXRotRad(tmp, 'z', 0.01745329238474369f * *(f32*)(p + 0x68));
            PSMTXConcat(sub, tmp, sub);
            s32 idx = (*(s32*)(p + 0x58) != 0) ? 1 : 0;
            func_8005f82c(*(s32*)(w + idx * 4 + 0x28), sub, (f32)(*(s32*)(p + 0x60) - 1));
        }
    }
}

}
