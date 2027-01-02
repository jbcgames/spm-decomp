#include <common.h>

extern "C" {

typedef f32 Mtx[3][4];

extern void PSMTXTrans(Mtx m, f32 x, f32 y, f32 z);
extern void PSMTXRotRad(Mtx m, char axis, f32 rad);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void func_8005f82c(s32 id, const Mtx m, f32 frame);

void func_800b1c2c(s32 camId, u8 *eff);

void func_800b1c2c(s32 camId, u8 *eff) {
    (void)camId;
    u8 *data = *(u8 **)(eff + 0xc);
    Mtx m1, m2;
    s32 i;
    u8 *p = data;
    for (i = 0; i < 3; i++, p += 0x1c) {
        PSMTXTrans(m1, *(f32 *)(p + 8), *(f32 *)(p + 0xc), *(f32 *)(p + 0x10));
        m1[0][2] = 0.0f;
        m1[1][2] = 0.0f;
        m1[2][2] = 0.0f;
        PSMTXRotRad(m2, 'z', 0.01745329238474369f * (f32)*(s16 *)(p + 0x1e));
        PSMTXConcat(m1, m2, m1);
        PSMTXRotRad(m2, 'y', 0.01745329238474369f * (f32)*(s16 *)(p + 0x1c));
        PSMTXConcat(m1, m2, m1);
        func_8005f82c(*(s32 *)(data + (i & 1) * 4), m1, 0.0f);
    }
}

} // extern "C"
