#include <common.h>

extern "C" {

extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 ab[3][4]);
extern void PSMTXRotRad(f32 mtx[3][4], s8 axis, f32 rad);
extern void func_8005fbe4(s32 flag);
extern void func_8005f82c(s32 a, f32 mtx[3][4], f32 frame);

void func_800b3d34(s32 camId, u8 * param);

void func_800b3d34(s32 camId, u8 * param)
{
    f32 mtx[3][4];
    f32 tmp[3][4];
    u8 * work = *(u8 **)(param + 0x0c);

    (void)camId;
    if (*(u8 *)(work + 0x2c) != 0)
    {
        PSMTXTrans(mtx, *(f32 *)(work + 0x00), *(f32 *)(work + 0x04), *(f32 *)(work + 0x08));
        PSMTXScale(tmp, *(f32 *)(work + 0x18), *(f32 *)(work + 0x18), *(f32 *)(work + 0x18));
        PSMTXConcat(mtx, tmp, mtx);
        PSMTXRotRad(tmp, 'y', 0.017453292f * *(f32 *)(work + 0x1c));
        PSMTXConcat(mtx, tmp, mtx);
        func_8005fbe4(1);
        func_8005f82c(*(s32 *)(work + 0x30), mtx, (f32)(*(s32 *)(work + 0x34) - 1));
        func_8005fbe4(0);
    }

    PSMTXTrans(mtx, *(f32 *)(work + 0x0c), *(f32 *)(work + 0x10), *(f32 *)(work + 0x14));
    PSMTXScale(tmp, *(f32 *)(work + 0x18), *(f32 *)(work + 0x18), *(f32 *)(work + 0x18));
    PSMTXConcat(mtx, tmp, mtx);
    PSMTXRotRad(tmp, 'y', 0.017453292f * *(f32 *)(work + 0x1c));
    PSMTXConcat(mtx, tmp, mtx);

    if (*(u8 *)(work + 0x3c) != 0)
    {
        func_8005f82c(*(s32 *)(work + 0x40), mtx, (f32)(*(s32 *)(work + 0x44) - 1));
    }
    if (*(u8 *)(work + 0x4c) != 0)
    {
        func_8005f82c(*(s32 *)(work + 0x50), mtx, (f32)(*(s32 *)(work + 0x54) - 1));
    }
}

} // extern "C"
