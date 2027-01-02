#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];
typedef struct GXColor { u8 r, g, b, a; } GXColor;

extern GXColor lbl_804093d8[];

s32 func_80060c58(const char *);
void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXScale(Mtx, f32, f32, f32);
void PSMTXRotRad(Mtx, s8, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
void func_8005fc48(s32, f32, f32);
void func_8005f82c(s32, Mtx, f32);
void func_8005fab0(GXColor);

void func_800ac694(s32 camId, u8 *eff);

void func_800ac694(s32 camId, u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    Mtx mTrans, mScale, mTmp, mItem;
    s32 i;
    u8 *p;

    (void)camId;
    if (func_80060c58("effdata_sub_levelup") == 0) {
        return;
    }

    PSMTXTrans(mTrans, *(f32 *)(w + 0x1c), *(f32 *)(w + 0x20), 0.0f);
    PSMTXScale(mScale, 2.0f, 2.0f, 1.0f);
    PSMTXConcat(mTrans, mScale, mTrans);

    func_8005fc48(1, 0.0f, 0.02f * -(f32)*(s32 *)(w + 0));
    func_8005f82c(*(s32 *)(w + 0x10), mTrans, (f32)(*(s32 *)(w + 0) - 1));
    func_8005fc48(0, 0.0f, 0.0f);
    func_8005f82c(*(s32 *)(w + 0xc), mTrans, (f32)(*(s32 *)(w + 0) - 1));

    p = w;
    for (i = 0; i < 3; i++, p += 0x10) {
        if (*(u8 *)(p + 0x30) != 0) {
            PSMTXTrans(mTrans, *(f32 *)(p + 0x38), *(f32 *)(p + 0x3c), 0.0f);
            PSMTXConcat(mTrans, mScale, mTmp);
            func_8005f82c(*(s32 *)(w + 0x24), mTmp, (f32)(*(s32 *)(p + 0x34) - 1));
        }
    }

    p = w;
    for (i = 0; i < 60; i++, p += 0x20) {
        if (*(u8 *)(p + 0x68) != 0) {
            GXColor col;
            PSMTXTrans(mTrans, *(f32 *)(p + 0x6c), *(f32 *)(p + 0x70), 0.0f);
            PSMTXConcat(mTrans, mScale, mItem);
            PSMTXRotRad(mTmp, 'z', 0.01745329238474369f * (f32)*(s16 *)(p + 0x80));
            PSMTXConcat(mItem, mTmp, mItem);
            PSMTXRotRad(mTmp, 'y', 0.01745329238474369f * (f32)*(s16 *)(p + 0x7e));
            PSMTXConcat(mItem, mTmp, mItem);
            PSMTXRotRad(mTmp, 'x', 0.01745329238474369f * (f32)*(s16 *)(p + 0x7c));
            PSMTXConcat(mItem, mTmp, mItem);
            col.r = lbl_804093d8[i & 7].r;
            col.g = lbl_804093d8[i & 7].g;
            col.b = lbl_804093d8[i & 7].b;
            col.a = *(u8 *)(p + 0x69);
            func_8005fab0(col);
            func_8005f82c(*(s32 *)(w + 0x60), mItem, 0.0f);
        }
    }

    func_8005fab0((GXColor){ 255, 255, 255, 255 });
}

}
