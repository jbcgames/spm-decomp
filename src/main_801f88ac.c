#include <common.h>

extern "C" {

extern f32 reviseAngle(f32 angle);
extern f64 sin(f64 x);
extern f64 cos(f64 x);
extern s32 marioCheck3d(void);
extern void func_801c2558(u8 *part, u8 *arg1);

void func_801f88ac(u8 *part, u8 *arg1);

void func_801f88ac(u8 *part, u8 *arg1) {
    u8 *npc = *(u8 **)(part + 0x388);
    f32 ang = reviseAngle(180.0f + (-(f32)*(s32 *)(npc + 0x51c)));
    f32 x = 7.0f * (f32)sin(0.01745329238474369f * ang);
    f32 y = 10.0f + 7.0f * (-(f32)cos(0.01745329238474369f * ang));
    *(f32 *)(part + 0x20) = x;
    *(f32 *)(part + 0x24) = y;
    *(f32 *)(npc + 0x98) = 0.0f;
    if (*(s32 *)(npc + 0x2ec) == 0 && marioCheck3d() == 0) {
        *(s32 *)(npc + 0x298) = 7;
    }
    func_801c2558(part, arg1);
}

} // extern "C"
