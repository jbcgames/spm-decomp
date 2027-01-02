#include <common.h>

extern "C" {

typedef struct GXColorLocal {
    u8 r, g, b, a;
} GXColorLocal;

extern u8 * gp;
extern void mapGetBlend(GXColorLocal * out);
extern void PSMTXTrans(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXRotRad(f32 mtx[3][4], s8 axis, f32 rad);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 ab[3][4]);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void func_8005fab0(GXColorLocal color);
extern f32 intplGetValue(s32 mode, f32 min, f32 max, s32 step, s32 steps);
extern void func_8005f82c(s32 a, f32 mtx[3][4], f32 frame);

void func_800b5318(s32 camId, u8 * param);

void func_800b5318(s32 camId, u8 * param)
{
    f32 mtx[3][4];
    f32 tmp[3][4];
    GXColorLocal blend;
    u8 * work = *(u8 **)(param + 0x0c);

    (void)camId;
    mapGetBlend(&blend);
    if (blend.a == 0)
    {
        return;
    }

    PSMTXTrans(mtx, *(f32 *)(work + 0x08), *(f32 *)(work + 0x0c), *(f32 *)(work + 0x10));
    PSMTXRotRad(tmp, 'y', 0.017453292f * *(f32 *)(work + 0x14));
    PSMTXConcat(mtx, tmp, mtx);
    PSMTXTrans(tmp, 0.0f, 0.0f, 0.0f);
    PSMTXConcat(mtx, tmp, mtx);
    PSMTXScale(tmp, *(f32 *)(work + 0x18), *(f32 *)(work + 0x18), *(f32 *)(work + 0x18));
    PSMTXConcat(mtx, tmp, mtx);

    if (*(u8 *)(work + 0x28) == 0)
    {
        func_8005fab0(blend);
    }
    else
    {
        f32 v = intplGetValue(0xb, 0.5f, 1.0f, (s32)(*(u32 *)(gp + 0x14) % 60), 30);
        blend.g = (u8)(blend.g * v);
        blend.b = (u8)(blend.b * v);
        func_8005fab0(blend);
    }

    func_8005f82c(*(s32 *)(work + 0x1c), mtx, (f32)(*(s32 *)(work + 0x00) - 1));
    func_8005fab0((GXColorLocal){ 0xff, 0xff, 0xff, 0xff });
}

} // extern "C"
