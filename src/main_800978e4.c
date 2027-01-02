#include <common.h>

extern "C" {

extern s32 func_800630b8(u8 *a, s32 b, s32 c, f32 mtx[3][4]);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 out[3][4]);
extern void func_8005f82c(void *a, f32 mtx[3][4], f32 frame);

void func_800978e4(s32 unused, u8 *arg);

void func_800978e4(s32 unused, u8 *arg)
{
    f32 mtx[3][4];
    f32 tmp[3][4];
    u8 *wp = *(u8 **)(arg + 0xc);
    (void)unused;
    if (func_800630b8(wp + 0x34, -1, 0, mtx) != 0) {
        PSMTXTrans(tmp, -20.0f, 80.0f, 0.0f);
        PSMTXConcat(mtx, tmp, mtx);
        PSMTXScale(tmp, 1.5f, 1.5f, 1.0f);
        PSMTXConcat(mtx, tmp, mtx);
        func_8005f82c(*(void **)(wp + 0x30), mtx, (f32)(*(s32 *)(wp + 0x28) - 1));
    }
}

} // extern "C"
