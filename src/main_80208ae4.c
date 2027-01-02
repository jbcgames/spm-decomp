#include <common.h>

extern "C" {

extern f64 sin(f64 x);
extern f64 cos(f64 x);

s32 func_80208ae4(u8 *evt);

s32 func_80208ae4(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    if (*(f32 *)(npc + 0x444) <= 0.0f) {
        return 2;
    }
    switch (*(s32 *)(npc + 0x524)) {
        case 0:
        case 1:
            *(f32 *)(npc + 0x3f0) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x51c) * (f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x520)));
            *(f32 *)(npc + 0x3f8) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x51c) * (-(f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x520))));
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            *(f32 *)(npc + 0x3f0) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x51c) * (f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x520)));
            *(f32 *)(npc + 0x3f8) += *(f32 *)(npc + 0x444) * (*(f32 *)(npc + 0x51c) * (-(f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x520))));
            break;
    }
    return 2;
}

} // extern "C"
