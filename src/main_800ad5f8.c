#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];
typedef struct GXColor { u8 r, g, b, a; } GXColor;

void PSMTXTrans(Mtx, f32, f32, f32);
void PSMTXScale(Mtx, f32, f32, f32);
void PSMTXRotRad(Mtx, s8, f32);
void PSMTXConcat(Mtx, Mtx, Mtx);
u32 func_800611e4(s32);
void func_8005fab0(GXColor);
void func_8005f82c(s32, Mtx, f32);
void func_8005fb68(s32);
void func_8005fbe4(s32);
void func_8005fc3c(s32);

void func_800ad5f8(s32 camId, u8 *eff);

void func_800ad5f8(s32 camId, u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    Mtx mBase, mTmp, mItem;
    s32 i;
    u8 *p;

    (void)camId;
    PSMTXTrans(mBase, *(f32 *)(w + 4), *(f32 *)(w + 8), *(f32 *)(w + 0xc));
    PSMTXScale(mTmp, *(f32 *)(w + 0x10), *(f32 *)(w + 0x10), *(f32 *)(w + 0x10));
    PSMTXConcat(mBase, mTmp, mBase);

    if (*(s32 *)(w + 0x1c) <= *(s32 *)(w + 0x18)) {
        p = w;
        for (i = 0; i < *(s32 *)(w + 0x20); i++, p += 0xc) {
            u32 c;
            PSMTXRotRad(mTmp, 'z', 0.01745329238474369f * *(f32 *)(p + 0x2c));
            PSMTXConcat(mBase, mTmp, mItem);
            PSMTXRotRad(mTmp, 'y', 0.01745329238474369f * *(f32 *)(p + 0x28));
            PSMTXConcat(mItem, mTmp, mItem);
            PSMTXRotRad(mTmp, 'x', 0.01745329238474369f * *(f32 *)(p + 0x24));
            PSMTXConcat(mItem, mTmp, mItem);
            c = func_800611e4(i & 7);
            func_8005fab0((GXColor){ (u8)(c >> 24), (u8)(c >> 16), (u8)(c >> 8), (u8)c });
            func_8005f82c(*(s32 *)(w + 0x14), mItem, (f32)(*(s32 *)(w + 0x1c) - 1));
        }
    }

    func_8005fb68(0);

    p = w;
    for (i = 0; i < 30; i++, p += 0x10) {
        if (*(u8 *)(p + 0x8c) != 0) {
            u32 c;
            PSMTXTrans(mTmp, *(f32 *)(p + 0x90), *(f32 *)(p + 0x94), *(f32 *)(p + 0x98));
            PSMTXConcat(mBase, mTmp, mItem);
            c = func_800611e4(*(u8 *)(p + 0x8d) & 7);
            func_8005fab0((GXColor){ (u8)(c >> 24), (u8)(c >> 16), (u8)(c >> 8), (u8)c });
            func_8005f82c(*(s32 *)(w + 0x84), mItem, (f32)(*(s16 *)(p + 0x8e) - 1));
        }
    }

    func_8005fab0((GXColor){ 255, 255, 255, 255 });

    if (*(s32 *)(w + 0x270) <= *(s32 *)(w + 0x274)) {
        func_8005fbe4(1);
        func_8005fab0((GXColor){ 0, 0, 0, 255 });
        func_8005fc3c(1);
        func_8005f82c(*(s32 *)(w + 0x26c), mBase, (f32)(*(s32 *)(w + 0x270) - 1));
        func_8005fbe4(0);
        func_8005fab0((GXColor){ 255, 255, 255, 255 });
    }

    func_8005fb68(-1);
}

}
