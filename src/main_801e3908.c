#include <common.h>

extern "C" {

extern void *camGetPtr(s32 id);
extern void func_801cbf84(u8 *npc);

s32 func_801e3908(u8 *evt, s32 isFirstCall);

s32 func_801e3908(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x2f8) == 7) {
        camGetPtr(5);
        *(s32 *)(npc + 0x298) = 7;
    }
    if (*(s32 *)(npc + 0x2f8) == 7) {
        *(u32 *)(npc + 8) |= 0x0c00000cU;
    } else {
        *(u32 *)(npc + 8) |= 0x0c000008U;
    }
    *(f32 *)(npc + 0xdc) = 0.5f * (*(f32 *)(npc + 0x39c) * *(f32 *)(npc + 0xe8));
    *(f32 *)(npc + 0xbc) = 180.0f;
    *(f32 *)(npc + 0x3bc) = 250.0f;
    func_801cbf84(npc);
    return 2;
}

} // extern "C"
