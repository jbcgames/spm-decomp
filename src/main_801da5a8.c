#include <common.h>

extern "C" {

extern u8 *lbl_805ae9f0;
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 out[3][4]);
extern void func_801da3f0(u8 *a, s32 b, f32 mtx[3][4]);

void func_801da5a8(u8 *a, s32 b, f32 mtx[3][4]);

void func_801da5a8(u8 *a, s32 b, f32 mtx[3][4])
{
    if (b == *(s32 *)(a + 0x14)) {
        f32 m[3][4];
        u8 *npc = *(u8 **)(lbl_805ae9f0 + 0x7c);
        PSMTXTrans(m, -11.7f, 20.9f, 0.0f);
        PSMTXConcat(mtx, m, m);
        *(f32 *)(npc + 0x2a0) = m[0][3];
        *(f32 *)(npc + 0x2a4) = m[1][3];
        *(f32 *)(npc + 0x2a8) = m[2][3];
    }
    func_801da3f0(a, b, mtx);
}

} // extern "C"
