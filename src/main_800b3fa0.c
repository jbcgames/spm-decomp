#include <common.h>

extern "C" {

extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXRotRad(f32 mtx[3][4], s8 axis, f32 rad);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 out[3][4]);
extern void func_8005fbe4(s32 a);
extern void func_8005f82c(void *a, f32 mtx[3][4], f32 frame);

void func_800b3fa0(s32 unused, u8 *arg);

void func_800b3fa0(s32 unused, u8 *arg)
{
    f32 mtx[3][4];
    f32 tmp[3][4];
    u8 *wp = *(u8 **)(arg + 0xc);
    (void)unused;
    PSMTXTrans(mtx, *(f32 *)(wp + 0), *(f32 *)(wp + 4), *(f32 *)(wp + 8));
    PSMTXScale(tmp, *(f32 *)(wp + 0xc), *(f32 *)(wp + 0xc), 1.0f);
    PSMTXConcat(mtx, tmp, mtx);
    PSMTXRotRad(tmp, 'y', 0.017453292f * *(f32 *)(wp + 0x10));
    PSMTXConcat(mtx, tmp, mtx);
    func_8005fbe4(1);
    func_8005f82c(*(void **)(wp + 0x14), mtx, (f32)(*(s32 *)(wp + 0x1c) - 1));
    func_8005fbe4(0);
}

} // extern "C"
