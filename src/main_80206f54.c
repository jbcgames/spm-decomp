#include <common.h>

extern "C" {

extern void evtSetFloat(u8 *evt, s32 var, f32 val);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);

s32 func_80206f54(u8 *evt, s32 isFirstCall);

s32 func_80206f54(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 var0 = args[0];
    s32 dim = *(s32 *)(npc + 0x2ec);
    f32 a, dx, dy, px, py;
    f32 ang;
    (void)isFirstCall;
    if (dim == 0) {
        a = *(f32 *)(npc + 0xbc);
        dx = *(f32 *)(npc + 0x2a0);
        dy = *(f32 *)(npc + 0x2a4);
        px = *(f32 *)(npc + 0x2bc);
        py = *(f32 *)(npc + 0x2c0);
    } else {
        a = *(f32 *)(npc + 0xb4);
        dx = *(f32 *)(npc + 0x2a8);
        dy = *(f32 *)(npc + 0x2a4);
        px = *(f32 *)(npc + 0x2c4);
        py = *(f32 *)(npc + 0x2c0);
    }
    dx -= px;
    dy -= py;
    if ((dx == 0.0f && dy == 0.0f) || *(s32 *)(npc + 0x40c) != 0) {
        evtSetFloat(evt, args[1], a);
        return 2;
    }
    if (dim == 0) {
        ang = angleABf(dx, dy, 0.0f, 0.0f);
    } else {
        ang = angleABf(-dx, dy, 0.0f, 0.0f);
    }
    evtSetFloat(evt, var0, ang);
    return 2;
}

} // extern "C"
