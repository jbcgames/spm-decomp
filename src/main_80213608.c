#include <common.h>

extern "C" {

extern void func_801c8d54(u8 *npc);
extern void func_801cbf84(u8 *npc);

s32 func_80213608(u8 *evt, s32 isFirstCall);

s32 func_80213608(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2ec) == 0) {
        *(s32 *)(npc + 0x2f8) = 7;
        *(s32 *)(npc + 0x298) = 7;
    } else {
        *(s32 *)(npc + 0x2f8) = 6;
    }
    func_801c8d54(npc);
    if (*(s32 *)(npc + 0x18) == 0x1d) {
        *(f32 *)(npc + 0x3bc) = 360.0f;
    }
    *(u32 *)(npc + 8) |= 0x0c00000cU;
    func_801cbf84(npc);
    return 2;
}

} // extern "C"
