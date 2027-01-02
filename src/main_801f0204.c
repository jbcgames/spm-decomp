#include <common.h>

extern "C" {

typedef struct Vec3Local {
    f32 x;
    f32 y;
    f32 z;
} Vec3Local;

extern const char lbl_8033de80[];
extern s32 evtGetValue(u8 * evt, s32 expr);
extern u8 * marioGetPtr(void);
extern void PSVECSubtract(const Vec3Local * a, const Vec3Local * b, Vec3Local * out);
extern void PSVECNormalize(const Vec3Local * src, Vec3Local * dst);
extern void spsndSFXOn_3D(const char * name, f32 * pos);

s32 func_801f0204(u8 * evt, s32 isFirstCall);

s32 func_801f0204(u8 * evt, s32 isFirstCall)
{
    s32 mode = evtGetValue(evt, **(s32 **)(evt + 0x14));
    u8 * npc = *(u8 **)(evt + 0x168);

    if (isFirstCall != 0)
    {
        Vec3Local npos = *(Vec3Local *)(npc + 0x2a0);
        Vec3Local mpos = *(Vec3Local *)(marioGetPtr() + 0x5c);

        if (mode == 0)
        {
            Vec3Local dir;
            mpos.y += 20.0f;
            PSVECSubtract(&mpos, &npos, &dir);
            PSVECNormalize(&dir, &dir);
            *(f32 *)(npc + 0x520) = 180.0f;
            *(f32 *)(npc + 0x524) = 0.0f;
            *(f32 *)(npc + 0x514) = dir.x;
            *(f32 *)(npc + 0x518) = dir.y;
            *(f32 *)(npc + 0x51c) = dir.z;
        }
        else
        {
            *(f32 *)(npc + 0x520) = 200.0f;
            *(f32 *)(npc + 0x524) = 0.0f;
            *(f32 *)(npc + 0x514) *= -1.0f;
            *(f32 *)(npc + 0x518) *= -1.0f;
            *(f32 *)(npc + 0x51c) *= -1.0f;
        }

        spsndSFXOn_3D(lbl_8033de80 + 0x113, (f32 *)(npc + 0x2a0));
    }

    if (*(s32 *)(npc + 0x40c) != 0 || *(s32 *)(npc + 0x408) != 0 || *(s32 *)(npc + 0x410) != 0)
    {
        return 2;
    }

    {
        f32 t = *(f32 *)(npc + 0x524) + *(f32 *)(npc + 0x444);
        *(f32 *)(npc + 0x524) = t;
        *(f32 *)(npc + 0x3f0) += *(f32 *)(npc + 0x514) * (*(f32 *)(npc + 0x520) * *(f32 *)(npc + 0x444));
        *(f32 *)(npc + 0x3f4) += *(f32 *)(npc + 0x518) * (*(f32 *)(npc + 0x520) * *(f32 *)(npc + 0x444));
        *(f32 *)(npc + 0x3f8) += *(f32 *)(npc + 0x51c) * (*(f32 *)(npc + 0x520) * *(f32 *)(npc + 0x444));
        if (t > 10.0f)
        {
            return 2;
        }
    }

    return 0;
}

} // extern "C"
