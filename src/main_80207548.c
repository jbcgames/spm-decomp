#include <common.h>

extern "C" {

extern u8 * marioGetPtr(void);
extern s32 marioCheck3d(void);
extern f32 PSVECDistance(const f32 * a, const f32 * b);

s32 func_80207548(u8 * evt, s32 isFirstCall);

s32 func_80207548(u8 * evt, s32 isFirstCall)
{
    f32 mpos[3];
    f32 npos[3];
    volatile f32 p0[3];
    volatile f32 p1[3];
    volatile f32 p2[3];
    volatile f32 p3[3];
    volatile f32 p4[3];
    volatile f32 p5[3];
    u8 * npc = *(u8 **)(evt + 0x168);
    u8 * mario = marioGetPtr();
    s32 is3d;
    s32 n3d;

    (void)isFirstCall; (void)p3;
    mpos[0] = *(f32 *)(mario + 0x5c);
    mpos[1] = *(f32 *)(mario + 0x60);
    mpos[2] = *(f32 *)(mario + 0x64);
    npos[0] = *(f32 *)(npc + 0x2a0);
    npos[1] = *(f32 *)(npc + 0x2a4);
    npos[2] = *(f32 *)(npc + 0x2a8);

    p0[0] = (f32)*(s32 *)(npc + 0x518);
    p2[1] = (f32)*(s32 *)(npc + 0x51c);
    p1[1] = (f32)*(s32 *)(npc + 0x520);
    p1[2] = (f32)*(s32 *)(npc + 0x524);
    p5[1] = (f32)*(s32 *)(npc + 0x528);
    p4[2] = (f32)*(s32 *)(npc + 0x52c);

    is3d = marioCheck3d();
    n3d = *(s32 *)(npc + 0x2ec);
    if (is3d == 0 && n3d == 0)
    {
        *(u32 *)(npc + 0x88) &= ~0x80;
    }
    else if (is3d == 1 && n3d == 1)
    {
        *(u32 *)(npc + 0x88) &= ~0x80;
    }
    else
    {
        *(u32 *)(npc + 0x88) |= 0x80;
    }

    if (is3d != *(s32 *)(evt + 0x9c) && ((is3d == 0 && n3d == 0) || (is3d == 1 && n3d == 1)))
    {
        *(s32 *)(evt + 0x9c) = is3d;
        if (is3d == 0)
        {
            mpos[2] = npos[2];
        }
        if (80.0f > PSVECDistance(mpos, npos) && *(s32 *)(npc + 0x38c) == 0)
        {
            *(u32 *)(npc + 0x398) |= 1;
            *(s32 *)(npc + 0x514) = 1;
        }
        return 0;
    }

    *(s32 *)(evt + 0x9c) = is3d;
    return 0;
}

} // extern "C"
