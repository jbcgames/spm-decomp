#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 * evt, s32 expr);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern f64 sqrt(f64 x);

s32 func_801f9f44(u8 * evt, s32 isFirstCall);

s32 func_801f9f44(u8 * evt, s32 isFirstCall)
{
    f32 angle = evtGetFloat(evt, **(s32 **)(evt + 0x14));
    u8 * npc = *(u8 **)(evt + 0x168);
    f32 dist = 180.0f;
    f32 durMs = 3000.0f;

    if (isFirstCall != 0)
    {
        *(s32 *)(npc + 0x568) = 0;
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(f32 *)(npc + 0x440) = 0.0f;
        *(s32 *)(npc + 0x41c) = 0;
        *(s32 *)(npc + 0x418) = 0;
        *(f32 *)(npc + 0x420) = 0.0f;
        *(f32 *)(npc + 0x47c) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x480) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x484) = *(f32 *)(npc + 0x2a8);
        *(f32 *)(npc + 0x488) = *(f32 *)(npc + 0x47c);
        *(f32 *)(npc + 0x490) = *(f32 *)(npc + 0x484);
        *(f32 *)(npc + 0x48c) = *(f32 *)(npc + 0x480) - 15.0f;
        *(f32 *)(npc + 0x494) = durMs / 1000.0f;
        *(f32 *)(npc + 0x3b4) = angle;
    }

    if (*(f32 *)(npc + 0x494) < *(f32 *)(npc + 0x440))
    {
        *(f32 *)(npc + 0x3b8) = 0.0f;
        return 2;
    }

    {
        f32 t1 = 1000.0f * *(f32 *)(npc + 0x440);
        f32 t0 = t1 - 1000.0f * *(f32 *)(npc + 0x444);
        f32 a = (8.0f * -dist) / (durMs * durMs);
        f32 v0 = (4.0f * dist) / durMs;
        f32 dy = (*(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x48c) - *(f32 *)(npc + 0x480))) / *(f32 *)(npc + 0x494);
        f32 ds = v0 * (t1 - t0) + (a * 0.5f) * (t1 * t1 - t0 * t0);

        *(f32 *)(npc + 0x3f0) += ds * (f32)sin(0.017453292f * *(f32 *)(npc + 0x3b4));
        *(f32 *)(npc + 0x3f4) += dy;
        *(f32 *)(npc + 0x3f8) += ds * -(f32)cos(0.017453292f * *(f32 *)(npc + 0x3b4));
        *(f32 *)(npc + 0x3b8) = (f32)sqrt(ds * ds + dy * dy);
    }

    return 0;
}

} // extern "C"
