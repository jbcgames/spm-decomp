#include <common.h>

extern "C" {

extern u8 lbl_805b09cc;
extern u8 lbl_805b09cd;
extern u8 lbl_805b09ce;
extern u8 lbl_805b09d0;
extern u8 lbl_805b09d1;
extern u8 lbl_805b09d2;
extern u8 lbl_805b09d3;
extern u8 *camGetPtr(s32 id);
extern void PSMTXRotRad(f32 (*m)[4], char axis, f32 rad);
extern void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 (*a)[4], f32 (*b)[4], f32 (*ab)[4]);
extern void func_8005fab0(void *col);
extern void func_8005f82c(s32 id, f32 (*m)[4], f32 scale);

typedef struct { u8 r, g, b, a; } Color4;

void func_800a9514(s32 camId, u8 *eff);

void func_800a9514(s32 camId, u8 *eff)
{
    u8 *wp = *(u8 **)(eff + 0xc);
    f32 trans[3][4];
    f32 rot[3][4];
    Color4 c1, c2, c3;
    PSMTXRotRad(rot, 'y', 0.01745329238474369f * -*(f32 *)(camGetPtr(camId) + 0x180));
    PSMTXTrans(trans, *(f32 *)(wp + 4), *(f32 *)(wp + 8), *(f32 *)(wp + 0xc));
    PSMTXConcat(trans, rot, trans);
    c1.r = lbl_805b09cc;
    c1.g = lbl_805b09cd;
    c1.b = lbl_805b09ce;
    c1.a = (u8)(s32)(255.0f * *(f32 *)(wp + 0x48));
    c2 = c1;
    func_8005fab0(&c2);
    func_8005f82c(*(s32 *)(wp + 0x24), trans, 100.0f);
    c3.r = lbl_805b09d0;
    c3.g = lbl_805b09d1;
    c3.b = lbl_805b09d2;
    c3.a = lbl_805b09d3;
    func_8005fab0(&c3);
}

} // extern "C"
