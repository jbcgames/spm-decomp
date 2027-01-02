#include <common.h>

extern "C" {

extern void *func_800b0288(s32 type, f32 x, f32 y, f32 z);
extern void func_800b040c(void *e, s32 a, u8 *pos);
extern f32 reviseAngle(f32 angle);

s32 func_802127c8(u8 *evt, s32 isFirstCall);

s32 func_802127c8(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 type;
    void *e;
    (void)isFirstCall;
    switch (*(s32 *)(npc + 0x528)) {
    case 0:
        type = 0;
        break;
    case 1:
        type = 2;
        break;
    case 2:
        type = 1;
        break;
    }
    e = func_800b0288(type, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8));
    func_800b040c(e, -1, npc + 0x24);
    *(void **)(npc + 0x538) = e;
    *(s32 *)(npc + 0x54c) = 0xd2;
    *(f32 *)(npc + 0x3b4) = reviseAngle(90.0f * (f32)*(s32 *)(npc + 0x508));
    return 2;
}

} // extern "C"
