#include <common.h>

extern "C" {

extern f32 evtGetFloat(u8 *evt, s32 arg);
extern f64 sin(f64 x);
extern f64 cos(f64 x);

s32 func_8022281c(u8 *evt, s32 isFirst);

s32 func_8022281c(u8 *evt, s32 isFirst) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    *(f32 *)(npc + 0x3b4) = evtGetFloat(evt, args[0]);
    if (isFirst != 0) {
        *(f32 *)(npc + 0x488) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(npc + 0x48c) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(npc + 0x490) = *(f32 *)(npc + 0x2a8);
        switch ((s32)*(f32 *)(npc + 0x3b4)) {
            case 0:
                *(f32 *)(npc + 0x48c) -= 12.0f;
                break;
            case 180:
                *(f32 *)(npc + 0x48c) += 12.0f;
                break;
        }
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(f32 *)(npc + 0x440) = 0.0f;
        *(f32 *)(npc + 0x494) = 0.30000001192092896f;
        *(f32 *)(npc + 0x3b8) = 12.0f / 0.30000001192092896f;
        *(s32 *)(npc + 0x568) = 0;
    }
    if (*(f32 *)(npc + 0x494) <= *(f32 *)(npc + 0x440)) {
        *(f32 *)(npc + 0x2a0) = *(f32 *)(npc + 0x488);
        *(f32 *)(npc + 0x2a4) = *(f32 *)(npc + 0x48c);
        *(f32 *)(npc + 0x2a8) = *(f32 *)(npc + 0x490);
        *(f32 *)(npc + 0x3b8) = 0.0f;
        return 2;
    }
    f32 step = *(f32 *)(npc + 0x3b8) * *(f32 *)(npc + 0x444);
    *(f32 *)(npc + 0x3f0) += step * (f32)sin(0.01745329238474369f * *(f32 *)(npc + 0x3b4));
    *(f32 *)(npc + 0x3f4) += step * (-(f32)cos(0.01745329238474369f * *(f32 *)(npc + 0x3b4)));
    return 0;
}

} // extern "C"
