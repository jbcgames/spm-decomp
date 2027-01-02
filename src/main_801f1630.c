#include <common.h>

extern "C" {

typedef struct Vec3Local {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

typedef struct HitCheckLocal {
    u8 pad0[0x0c];
    Vec3Local start;
    Vec3Local dir;
    u8 pad1[0x18];
    f32 dist;
    u8 pad2[0x0c];
} HitCheckLocal;

extern const u8 lbl_8033dff8[];
extern u8 * marioGetPtr(void);
extern s32 marioCheck3d(void);
extern f32 func_801317a0(void);
extern f32 func_801318bc(void);
extern void PSVECNormalize(Vec3Local * src, Vec3Local * dst);
extern s32 hitCheckVecFilter(HitCheckLocal * hc, void * filter);

s32 func_801f1630(Vec3Local * vel);

s32 func_801f1630(Vec3Local * vel)
{
    HitCheckLocal hc;
    const u8 * base = lbl_8033dff8;
    u8 * mario = marioGetPtr();
    f32 w;

    hc.start.x = *(f32 *)(mario + 0x5c);
    hc.start.y = *(f32 *)(mario + 0x60);
    hc.start.z = *(f32 *)(mario + 0x64);

    if (marioCheck3d() == 0)
    {
        if (vel->x >= 0.0f)
        {
            Vec3Local v = *(const Vec3Local *)(base + 0x3dc);
            w = 0.45f * func_801317a0();
            hc.dir = v;
        }
        else
        {
            Vec3Local v = *(const Vec3Local *)(base + 0x3e8);
            w = 0.8f * func_801317a0();
            hc.dir = v;
        }
    }
    else
    {
        if (vel->z >= 0.0f)
        {
            Vec3Local v = *(const Vec3Local *)(base + 0x3f4);
            w = 0.45f * func_801317a0();
            hc.dir = v;
        }
        else
        {
            Vec3Local v = *(const Vec3Local *)(base + 0x400);
            w = 0.8f * func_801317a0();
            hc.dir = v;
        }
    }

    hc.dist = w + __fabsf(vel->x + vel->z);
    PSVECNormalize(&hc.dir, &hc.dir);
    hc.start.y += 2.0f;
    if (hitCheckVecFilter(&hc, 0) != 0)
    {
        return 1;
    }

    hc.start.y = *(f32 *)(mario + 0x60) + 0.45f * func_801318bc();
    if (hitCheckVecFilter(&hc, 0) != 0)
    {
        return 1;
    }

    hc.start.y = *(f32 *)(mario + 0x60) + 0.8f * func_801318bc();
    return hitCheckVecFilter(&hc, 0) != 0;
}

} // extern "C"
