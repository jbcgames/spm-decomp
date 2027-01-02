#include <common.h>

extern "C" {

extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void func_8005fb68(s32 a);
extern void func_8005f82c(void *a, f32 mtx[3][4], f32 frame);

void func_800ad920(s32 unused, u8 *arg);

void func_800ad920(s32 unused, u8 *arg)
{
    f32 mtx[3][4];
    u8 *wp = *(u8 **)(arg + 0xc);
    (void)unused;
    PSMTXScale(mtx, 2.0f, 2.0f, 1.0f);
    func_8005fb68(0);
    func_8005f82c(*(void **)(wp + 0x278), mtx, (f32)(*(s32 *)(wp + 0x27c) - 1));
    func_8005fb68(-1);
}

} // extern "C"
