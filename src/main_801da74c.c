#include <common.h>

extern "C" {

extern u8 * gp;
extern u8 * animPoseGetAnimBaseDataPtr(s32 id);
extern void PSMTXScale(f32 mtx[3][4], f32 x, f32 y, f32 z);
extern void PSMTXConcat(f32 a[3][4], f32 b[3][4], f32 ab[3][4]);
extern void PSMTXMultVec(f32 mtx[3][4], f32 * src, f32 * dst);
extern u8 * camGetPtr(s32 id);
extern void GXProject(f32 x, f32 y, f32 z, void * mv, void * pm, void * vp, f32 * sx, f32 * sy, f32 * sz);
extern void getScreenPoint(f32 * src, f32 * dst);

void func_801da74c(u8 * a, f32 * out0, f32 * out1);

void func_801da74c(u8 * a, f32 * out0, f32 * out1)
{
    f32 mtx[3][4];
    f32 scale[3][4];
    u8 * p = *(u8 **)(a + 0x08);
    u8 * base = animPoseGetAnimBaseDataPtr(*(s32 *)(p + 0x0c));

    PSMTXScale(scale, 10.0f, 10.0f, 10.0f);
    PSMTXConcat((f32 (*)[4])(p + 0x74), scale, mtx);
    PSMTXMultVec(mtx, (f32 *)(base + 0xd0), out0);
    PSMTXMultVec(mtx, (f32 *)(base + 0xdc), out1);

    if (*(s32 *)(camGetPtr(5) + 0x158) == 1)
    {
        u8 * cam = camGetPtr(10);
        GXProject(out0[0], out0[1], out0[2], cam + 0x54, cam + 0x38, cam + 0x20, &out0[0], &out0[1], &out0[2]);
        out0[0] -= 304.0f;
        out0[1] = 240.0f - out0[1];
        out0[0] *= ((f32)*(u16 *)(gp + 0x1a) * *(f32 *)(cam + 0x18c)) / (f32)*(u16 *)(gp + 0x18);

        GXProject(out1[0], out1[1], out1[2], cam + 0x54, cam + 0x38, cam + 0x20, &out1[0], &out1[1], &out1[2]);
        out1[0] -= 304.0f;
        out1[1] = 240.0f - out1[1];
        out1[0] *= ((f32)*(u16 *)(gp + 0x1a) * *(f32 *)(cam + 0x18c)) / (f32)*(u16 *)(gp + 0x18);
    }
    else
    {
        getScreenPoint(out0, out0);
        getScreenPoint(out1, out1);
    }
}

} // extern "C"
