#include <common.h>

extern "C" {

s32 func_8022e5b0(u8 *evt, s32 isFirst);

s32 func_8022e5b0(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    if (*(s64 *)(npc + 0x430) == 0) {
        return 0;
    }
    if (isFirst) {
        *(s64 *)(npc + 0x428) = 0;
        *(f32 *)(npc + 0x440) = 0.0f;
        *(s64 *)(npc + 0x418) = 0;
        *(f32 *)(npc + 0x494) = 0.4f;
        *(s32 *)(npc + 0x514) = (s32)(1024.0f * (80.0f / 0.4f)) - 240000000;
        f32 t = *(f32 *)(npc + 0x494);
        *(s32 *)(npc + 0x518) = (s32)(1024.0f * (-160.0f / (t * t))) - 240000000;
    }
    f32 cur = *(f32 *)(npc + 0x440);
    if (cur > *(f32 *)(npc + 0x494)) {
        return 2;
    }
    f32 prev = cur - *(f32 *)(npc + 0x444);
    f32 acc = (f32)(*(s32 *)(npc + 0x518) + 240000000) * 0.0009765625f;
    f32 vel = (f32)(*(s32 *)(npc + 0x514) + 240000000) * 0.0009765625f;
    *(f32 *)(npc + 0x3f4) += vel * (cur - prev) + (acc * 0.5f) * (cur * cur - prev * prev);
    return 0;
}

} // extern "C"
