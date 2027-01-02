#include <common.h>

extern "C" {

extern u8 *gp;
extern u8 lbl_805b0da4;
extern u8 lbl_805b0da5;
extern u8 lbl_805b0da6;
extern u8 lbl_805b0da8;
extern u8 lbl_805b0da9;
extern u8 lbl_805b0daa;
extern u8 lbl_805b0dab;
extern void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
extern void func_8005fab0(void *col);
extern void func_8005f82c(s32 id, f32 (*m)[4], f32 frame);

typedef struct { u8 r, g, b, a; } Color4;

void func_800b2f08(s32 camId, u8 *eff);

void func_800b2f08(s32 camId, u8 *eff)
{
    f32 dt = *(f32 *)(gp + 0x1c);
    u8 *wp = *(u8 **)(eff + 0xc);
    u8 *cur = wp;
    s32 i;
    Color4 c3;
    (void)camId;
    for (i = 0; i < 3; i++, cur += 0x14) {
        f32 trans[3][4];
        Color4 c1, c2;
        PSMTXTrans(trans, *(f32 *)(cur + 0x10), *(f32 *)(cur + 0x14), *(f32 *)(cur + 0x18));
        c1.r = lbl_805b0da4;
        c1.g = lbl_805b0da5;
        c1.b = lbl_805b0da6;
        c1.a = (u8)(s32)(255.0f * *(f32 *)(cur + 0x1c));
        c2 = c1;
        func_8005fab0(&c2);
        func_8005f82c(*(s32 *)(wp + 0), trans, *(f32 *)(cur + 0xc) - dt);
    }
    c3.r = lbl_805b0da8;
    c3.g = lbl_805b0da9;
    c3.b = lbl_805b0daa;
    c3.a = lbl_805b0dab;
    func_8005fab0(&c3);
}

} // extern "C"
