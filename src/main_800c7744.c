#include <common.h>

extern "C" {

extern void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
extern u8 *camGetPtr(s32 id);
extern void PSMTXRotRad(f32 (*m)[4], char axis, f32 rad);
extern void PSMTXConcat(f32 (*a)[4], f32 (*b)[4], f32 (*ab)[4]);
extern void PSMTXScale(f32 (*m)[4], f32 x, f32 y, f32 z);

void func_800c7744(u8 *eff, f32 (*outMtx)[4]);

void func_800c7744(u8 *eff, f32 (*outMtx)[4])
{
    u8 *wp = *(u8 **)(eff + 0xc);
    f32 trans[3][4];
    f32 rotY[3][4];
    f32 scale[3][4];
    f32 rotZ[3][4];
    PSMTXTrans(trans, *(f32 *)(wp + 4), *(f32 *)(wp + 8), *(f32 *)(wp + 0xc));
    PSMTXRotRad(rotY, 'y', 0.01745329238474369f * (*(f32 *)(wp + 0x44) + -*(f32 *)(camGetPtr(5) + 0x180)));
    PSMTXRotRad(rotZ, 'z', 0.01745329238474369f * *(f32 *)(wp + 0x48));
    PSMTXConcat(rotZ, rotY, rotY);
    if (*(f32 *)(wp + 0x44) > 90.0f && *(f32 *)(wp + 0x44) < 270.0f) {
        f32 s = *(f32 *)(wp + 0x3c);
        PSMTXScale(scale, s, s, -s);
    } else {
        f32 s = *(f32 *)(wp + 0x3c);
        PSMTXScale(scale, s, s, s);
    }
    PSMTXConcat(trans, rotY, trans);
    PSMTXConcat(trans, scale, outMtx);
}

} // extern "C"
