#include <common.h>

extern "C" {

extern f64 sin(f64 x);
extern f64 cos(f64 x);

s32 func_80225380(u8 * evt, s32 isFirstCall);

s32 func_80225380(u8 * evt, s32 isFirstCall)
{
    u8 * npc = *(u8 **)(evt + 0x168);

    (void)isFirstCall;
    if (*(f32 *)(npc + 0x444) <= 0.0f)
    {
        return 2;
    }

    switch (*(s32 *)(npc + 0x524))
    {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            *(f32 *)(npc + 0x3f0) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x51c) * (f32)sin(0.017453292f * *(f32 *)(npc + 0x520)));
            *(f32 *)(npc + 0x3f8) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x51c) * -(f32)cos(0.017453292f * *(f32 *)(npc + 0x520)));
            break;
        case 7:
            *(s32 *)(npc + 0x538) = 0;
        case 8:
            *(f32 *)(npc + 0x3f0) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x51c) * (f32)sin(0.017453292f * *(f32 *)(npc + 0x520)));
            *(f32 *)(npc + 0x3f8) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x51c) * -(f32)cos(0.017453292f * *(f32 *)(npc + 0x520)));
            break;
        case 5:
        case 6:
        case 9:
        case 10:
            *(f32 *)(npc + 0x3f0) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x51c) * (f32)sin(0.017453292f * *(f32 *)(npc + 0x520)));
            *(f32 *)(npc + 0x3f8) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x51c) * -(f32)cos(0.017453292f * *(f32 *)(npc + 0x520)));
            break;
    }

    return 2;
}

} // extern "C"
