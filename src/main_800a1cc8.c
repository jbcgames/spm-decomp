#include <common.h>

extern "C" {

extern void mapGetBlend(u8 *col);
extern s32 func_800631a4(void *w);
extern void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXRotRad(f32 (*m)[4], char axis, f32 rad);
extern void PSMTXScale(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 (*a)[4], f32 (*b)[4], f32 (*ab)[4]);
extern void func_8005f82c(s32 id, f32 (*m)[4], f32 frame);

void func_800a1cc8(s32 camId, u8 *eff);

void func_800a1cc8(s32 camId, u8 *eff)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    u8 col[4];
    (void)camId;
    mapGetBlend(col);
    if (func_800631a4(wp + 0x34) == 1 || col[3] != 0) {
        f32 trans[3][4];
        f32 tmp[3][4];
        PSMTXTrans(trans, *(f32 *)(wp + 0), *(f32 *)(wp + 4), *(f32 *)(wp + 8));
        PSMTXRotRad(tmp, 'z', 0.01745329238474369f * *(f32 *)(wp + 0x1c));
        PSMTXConcat(trans, tmp, trans);
        PSMTXRotRad(tmp, 'y', 0.01745329238474369f * *(f32 *)(wp + 0x18));
        PSMTXConcat(trans, tmp, trans);
        PSMTXScale(tmp, *(f32 *)(wp + 0xc), *(f32 *)(wp + 0x10), *(f32 *)(wp + 0x14));
        PSMTXConcat(trans, tmp, trans);
        func_8005f82c(*(s32 *)(wp + 0x20), trans, (f32)(*(s16 *)(wp + 0x28) - 1));
    }
}

} // extern "C"
