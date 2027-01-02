#include <common.h>

extern "C" {

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern void * camGetPtr(s32 id);
extern void func_801c8d54(u8 * npc);
extern u8 * marioGetPtr(void);
extern s32 marioCheck3d(void);
extern f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);
extern f32 reviseAngle(f32 angle);
extern void func_801cbf84(u8 * npc);

s32 func_801e342c(u8 * evt);

s32 func_801e342c(u8 * evt)
{
    u8 * npc = *(u8 **)(evt + 0x168);

    if (*(s32 *)(npc + 0x2f8) == 7)
    {
        camGetPtr(5);
        *(s32 *)(npc + 0x298) = 7;
    }

    func_801c8d54(npc);
    *(u32 *)(npc + 0x08) |= 0x0c00000c;
    *(f32 *)(npc + 0xdc) = 0.5f * (*(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8));

    if ((*(u32 *)(npc + 0x08) & 0x4000) == 0)
    {
        *(f32 *)(npc + 0x4b8) = 180.0f;
    }

    *(f32 *)(npc + 0x3bc) = 260.0f;

    if (*(s32 *)(npc + 0x18) == 7)
    {
        *(f32 *)(npc + 0x3bc) = 400.0f;
    }

    if (*(s32 *)(npc + 0x18) == 40)
    {
        u8 * mario = marioGetPtr();
        Vec3Local mPos = *(Vec3Local *)(mario + 0x5c);
        Vec3Local nPos = *(Vec3Local *)(npc + 0x2bc);
        if (marioCheck3d() == 0)
        {
            nPos.z = 0.0f;
            mPos.z = 0.0f;
        }
        *(f32 *)(npc + 0x3bc) = 360.0f;
        *(f32 *)(npc + 0x3b8) = 120.0f;
        *(f32 *)(npc + 0x3b4) = reviseAngle(angleABf(mPos.x, mPos.z, nPos.x, nPos.z));
    }

    if (*(s32 *)(npc + 0x18) == 30)
    {
        *(f32 *)(npc + 0x3bc) = 360.0f;
    }

    if (*(s32 *)(npc + 0x18) == 29)
    {
        *(f32 *)(npc + 0x3bc) = 360.0f;
    }

    if (*(s32 *)(npc + 0x18) == 5)
    {
        *(f32 *)(npc + 0x3bc) = 360.0f;
        *(f32 *)(npc + 0x3b8) = 240.0f;
        *(f32 *)(npc + 0xbc) = 0.0f;
    }

    if (*(s32 *)(npc + 0x18) == 6)
    {
        Vec3Local p1 = *(Vec3Local *)(npc + 0x2c8);
        Vec3Local p2 = *(Vec3Local *)(npc + 0x2bc);
        if (marioCheck3d() == 0)
        {
            p2.z = 0.0f;
            p1.z = 0.0f;
        }
        *(f32 *)(npc + 0x3b4) = reviseAngle(angleABf(p1.x, p1.z, p2.x, p2.z));
        *(f32 *)(npc + 0x3bc) = 360.0f;
        *(f32 *)(npc + 0x3b8) = 240.0f;
        *(f32 *)(npc + 0x3bc) = 270.0f;
        *(f32 *)(npc + 0x3b8) *= 0.6f;
        *(u32 *)(npc + 0x10) |= 0x200000;
    }

    if ((*(u32 *)(npc + 0x08) & 0x4000) != 0 && *(s32 *)(npc + 0x18) == 2)
    {
        *(f32 *)(npc + 0x3bc) = 0.0f;
        *(f32 *)(npc + 0x3b8) = 0.0f;
        *(f32 *)(npc + 0xbc) = 0.0f;
    }

    func_801cbf84(npc);
    return 2;
}

} // extern "C"
