#include <common.h>

extern "C" {

extern char lbl_8032b6b0[];
extern void __assert(const char *file, s32 line, const char *expr);
extern void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 (*a)[4], f32 (*b)[4], f32 (*ab)[4]);

f32 func_800c7848(u8 *eff, s32 idx, f32 (*inMtx)[4], f32 (*outMtx)[4]);

f32 func_800c7848(u8 *eff, s32 idx, f32 (*inMtx)[4], f32 (*outMtx)[4])
{
    u8 *wp = *(u8 **)(eff + 0xc);
    f32 trans[3][4];
    f32 scale[3][4];
    u8 *item;
    f32 s;
    if (!(idx > 0 && idx < *(s32 *)(eff + 8))) {
        __assert(lbl_8032b6b0 + 0xe, 0x321, lbl_8032b6b0 + 0x23);
    }
    item = wp + idx * 0x58;
    s = 7.0f * *(f32 *)(item + 0x3c);
    PSMTXTrans(trans, *(f32 *)(item + 4), *(f32 *)(item + 8), *(f32 *)(item + 0xc));
    PSMTXScale(scale, s, s, s);
    PSMTXConcat(trans, scale, trans);
    PSMTXConcat(inMtx, trans, outMtx);
    return s * *(f32 *)(wp + 0x3c);
}

} // extern "C"
