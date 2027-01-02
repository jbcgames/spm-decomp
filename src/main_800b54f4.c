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


void mapGetBlend(GXColor* out);
u8* camGetPtr(s32 id);
void func_8005fab0(GXColor col);
void func_8005f82c(s32 id, Mtx m, f32 frame);

void func_800b54f4(s32 camId, u8* eff);
void func_800b54f4(s32 camId, u8* eff) {
    u8* w = *(u8**)(eff + 0xc);
    GXColor blend;
    mapGetBlend(&blend);
    if (blend.a == 0) {
        return;
    }
    Mtx base, tmp, sub, rot;
    PSMTXRotRad(rot, 'y', 0.01745329238474369f * -*(f32*)(camGetPtr(camId) + 0x180));
    func_8005fab0(blend);
    PSMTXTrans(base, *(f32*)(w + 0x14), *(f32*)(w + 0x18), *(f32*)(w + 0x1c));
    PSMTXConcat(base, rot, base);
    PSMTXTrans(tmp, *(f32*)(w + 0x20), *(f32*)(w + 0x24), 21.200000762939453f);
    PSMTXConcat(base, tmp, base);
    PSMTXRotRad(tmp, 'z', 0.01745329238474369f * *(f32*)(w + 0x2c));
    PSMTXConcat(base, tmp, base);
    func_8005f82c(*(s32*)(w + 0), base, (f32)(*(s32*)(w + 0xc) - 1));

    PSMTXTrans(base, *(f32*)(w + 0x14), 0.0f, *(f32*)(w + 0x1c));
    PSMTXConcat(base, rot, base);
    u8* p = w;
    for (s32 i = 0; i < 6; i++, p += 0x10) {
        if (*(s32*)(p + 0x34) != 0) {
            PSMTXTrans(tmp, *(f32*)(w + 0x20) + *(f32*)(p + 0x38), *(f32*)(p + 0x3c), 21.299999237060547f);
            PSMTXConcat(base, tmp, tmp);
            func_8005f82c(*(s32*)(w + 4), tmp, (f32)(*(s32*)(p + 0x40) - 1));
        }
    }
    p = w;
    for (s32 i = 0; i < 3; i++, p += 0x1c) {
        if (*(s32*)(p + 0x94) != 0) {
            PSMTXTrans(tmp, *(f32*)(w + 0x20) + *(f32*)(p + 0x98), *(f32*)(p + 0x9c), 21.399999618530273f);
            PSMTXConcat(base, tmp, tmp);
            PSMTXRotRad(sub, 'z', 0.01745329238474369f * *(f32*)(p + 0xa0));
            PSMTXConcat(tmp, sub, tmp);
            func_8005f82c(*(s32*)(w + 8), tmp, (f32)(*(s32*)(p + 0xac) - 1));
        }
    }
    func_8005fab0((GXColor){ 0xff, 0xff, 0xff, 0xff });
}

}
