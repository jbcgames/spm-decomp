#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

extern void mapGetBlend(GXColor *);
extern void func_8005fab0(GXColor);
extern void PSMTXScale(Mtx, f32, f32, f32);
extern void func_8005fb68(s32);
extern void PSMTXTrans(Mtx, f32, f32, f32);
extern void PSMTXRotRad(Mtx, char, f32);
extern void PSMTXConcat(Mtx, Mtx, Mtx);
extern void func_8005f82c(void *, Mtx, f32);

void func_800b7244(s32 camId, u8 *eff);

void func_800b7244(s32 camId, u8 *eff) {
    u8 *w = *(u8 **)(eff + 0xc);
    GXColor col;
    GXColor white;
    Mtx mBase, m, mS, mR;
    s32 i;

    (void)camId;
    mapGetBlend(&col);
    if (col.a == 0) {
        return;
    }

    func_8005fab0(col);
    PSMTXScale(mBase, *(f32 *)(w + 0x14), *(f32 *)(w + 0x14), 1.0f);
    func_8005fb68(0);

    PSMTXTrans(m, *(f32 *)(w + 0x18), *(f32 *)(w + 0x1c), *(f32 *)(w + 0x20));
    PSMTXScale(mS, *(f32 *)(w + 0x928) * *(f32 *)(w + 0x14), *(f32 *)(w + 0x928) * *(f32 *)(w + 0x14), 1.0f);
    PSMTXConcat(m, mS, m);
    func_8005f82c(*(void **)(w + 0x920), m, (f32)(*(s32 *)(w + 0x924) - 1));

    if (*(f32 *)(w + 0x14) > 0.0f) {
        for (i = 0; i < *(s16 *)(w + 0x492); i++) {
            u8 *p = w + 0x494 + i * 0x14;
            PSMTXTrans(m, *(f32 *)(w + 0x18) + *(f32 *)(p + 0) * *(f32 *)(w + 0x14),
                          *(f32 *)(w + 0x1c) + *(f32 *)(p + 4) * *(f32 *)(w + 0x14),
                          *(f32 *)(w + 0x20) + *(f32 *)(p + 8));
            PSMTXRotRad(mR, 'z', 0.017453292f * (f32)(i * 90));
            PSMTXConcat(m, mR, m);
            PSMTXConcat(m, mBase, m);
            func_8005f82c(*(void **)(p + 0xc), m, (f32)(*(s32 *)(p + 0x10) - 1));
        }

        for (i = 0; i < 2; i++) {
            u8 *p = w + 0x8f8 + i * 0x14;
            PSMTXTrans(m, *(f32 *)(w + 0x18) + *(f32 *)(p + 0) * *(f32 *)(w + 0x14),
                          *(f32 *)(w + 0x1c) + *(f32 *)(p + 4) * *(f32 *)(w + 0x14),
                          *(f32 *)(w + 0x20) + *(f32 *)(p + 8));
            PSMTXConcat(m, mBase, m);
            func_8005f82c(*(void **)(p + 0xc), m, (f32)(*(s32 *)(p + 0x10) - 1));
        }
    }

    if (*(f32 *)(w + 0x14) >= 0.0f) {
        for (i = 0; i < *(s16 *)(w + 0x3a); i++) {
            u8 *p = w + 0x3c + i * 0x14;
            PSMTXTrans(m, *(f32 *)(w + 0x18) + *(f32 *)(p + 0) * *(f32 *)(w + 0x14),
                          *(f32 *)(w + 0x1c) + *(f32 *)(p + 4) * *(f32 *)(w + 0x14),
                          *(f32 *)(w + 0x20) + *(f32 *)(p + 8));
            PSMTXConcat(m, mBase, m);
            func_8005f82c(*(void **)(p + 0xc), m, (f32)(*(s32 *)(p + 0x10) - 1));
        }
    }

    func_8005fb68(-1);
    white.r = 255;
    white.g = 255;
    white.b = 255;
    white.a = 255;
    func_8005fab0(white);
}

}
