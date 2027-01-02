#include <common.h>

extern "C" {

extern void PSMTXScale(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 (*a)[4], f32 (*b)[4], f32 (*ab)[4]);
extern void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
extern void GXSetZCompLoc(u8 beforeTex);
extern void GXSetAlphaCompare(s32 comp0, u8 ref0, s32 op, s32 comp1, u8 ref1);
extern void GXSetZMode(u8 enable, s32 func, u8 update);
extern void func_800cc480(f32 (*m)[4], s32 a, s32 b, s32 c, s32 d);

void func_800bcc28(s32 mode, f32 (*mtx)[4], u8 *eff);

void func_800bcc28(s32 mode, f32 (*mtx)[4], u8 *eff)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    f32 scale[3][4];
    f32 concat[3][4];
    if (mode != 1) {
        return;
    }
    PSMTXScale(scale, (*(u8 *)(wp + 0x21) != 0) ? -0.124f : 0.124f, 0.124f, 0.124f);
    PSMTXConcat(mtx, scale, concat);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZMode(0, 7, 0);
    if (*(s16 *)(wp + 0x14) == 0) {
        func_800cc480(concat, 4, *(s32 *)(wp + 0x1c), 0xff, 0);
    } else {
        func_800cc480(concat, 2, *(s32 *)(wp + 0x1c), 0xff, 0);
    }
}

} // extern "C"
