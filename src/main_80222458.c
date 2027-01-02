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
    u8 * npc;
} HitCheckLocal;

extern const Vec3Local lbl_80342ab8;
extern const Vec3Local lbl_80342ac4;
extern u8 * marioGetPtr(void);
extern f32 func_801317a0(void);
extern s32 func_801bcc8c(void);
extern s32 hitCheckVecFilter(HitCheckLocal * hc, void * filter);
extern void evtSetValue(u8 * evt, s32 expr, s32 val);

s32 func_80222458(u8 * evt, s32 isFirstCall);

s32 func_80222458(u8 * evt, s32 isFirstCall)
{
    HitCheckLocal hc;
    s32 * args = *(s32 **)(evt + 0x14);
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * mario = marioGetPtr();
    f32 width = func_801317a0();
    f32 dx;
    f32 dz;
    s32 res = 0;

    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) == 0)
    {
        dx = *(f32 *)(npc + 0x2a0) - *(f32 *)(mario + 0x5c);
        dz = 0.0f;
    }
    else
    {
        dz = __fabsf(*(f32 *)(npc + 0x2a0) - *(f32 *)(mario + 0x5c));
        dx = *(f32 *)(npc + 0x2a8) - *(f32 *)(mario + 0x64);
    }

    if (dz < 60.0f)
    {
        f32 lim = 20.0f + width;
        if (dx > -lim && dx < lim)
        {
            res = 1;
        }
    }

    if (res == 0)
    {
        hc.npc = npc;
        hc.dist = 5.0f;
        hc.start.x = *(f32 *)(npc + 0x2a0);
        hc.start.y = *(f32 *)(npc + 0x2a4);
        hc.start.z = *(f32 *)(npc + 0x2a8);
        if (*(s32 *)(npc + 0x514) == 0)
        {
            Vec3Local d = lbl_80342ab8;
            hc.start.y += 14.0f;
            hc.dir = d;
        }
        else
        {
            Vec3Local d = lbl_80342ac4;
            hc.start.y -= 14.0f;
            hc.dir = d;
        }
        if (hitCheckVecFilter(&hc, (void *)func_801bcc8c) == 0)
        {
            res = 1;
        }
    }

    evtSetValue(evt, args[0], res);
    return 2;
}

} // extern "C"
