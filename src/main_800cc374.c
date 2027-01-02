#include <common.h>

extern "C" {

extern void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
extern u8 *camGetPtr(s32 id);
extern void PSMTXRotRad(f32 (*m)[4], char axis, f32 rad);
extern void PSMTXScale(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 (*a)[4], f32 (*b)[4], f32 (*ab)[4]);
extern void animPoseDrawMtx(s32 id, f32 (*m)[4], s32 mode, f32 a, f32 b);

void func_800cc374(s32 camId, u8 *eff);

void func_800cc374(s32 camId, u8 *eff)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    f32 trans[3][4];
    f32 rot[3][4];
    f32 scale[3][4];
    f32 mtx[3][4];
    f32 s;
    PSMTXTrans(trans, *(f32 *)(wp + 4), *(f32 *)(wp + 8), *(f32 *)(wp + 0xc));
    PSMTXRotRad(rot, 'y', 0.01745329238474369f * -*(f32 *)(camGetPtr(camId) + 0x180));
    s = *(f32 *)(wp + 0x1c);
    PSMTXScale(scale, s, s, s);
    PSMTXConcat(trans, rot, mtx);
    PSMTXConcat(mtx, scale, mtx);
    PSMTXScale(scale, 8.0f, 8.0f, 8.0f);
    PSMTXConcat(mtx, scale, mtx);
    animPoseDrawMtx(*(s32 *)(wp + 0x30), mtx, 1, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(wp + 0x30), mtx, 2, 0.0f, 1.0f);
    animPoseDrawMtx(*(s32 *)(wp + 0x30), mtx, 3, 0.0f, 1.0f);
}

} // extern "C"
