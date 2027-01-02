#include <common.h>

extern "C" {

extern u8 *itemEntry(s32 a, s32 id, f32 x, f32 y, f32 z, s32 b, s32 c, s32 d);

s32 func_801f7474(u8 *evt, s32 isFirstCall);

s32 func_801f7474(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 id = 0x48;
    u8 *item;
    f32 ang;
    (void)isFirstCall;
    if (*(s32 *)(npc + 0x49c) == 0x150) {
        id = 0x47;
    }
    item = itemEntry(0, id, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8), 0, 0, 0);
    ang = *(f32 *)(npc + 0x618);
    if (0.0f == ang) {
        *(u32 *)(item + 0) |= 0x10000000U;
    } else if (90.0f == ang) {
        *(u32 *)(item + 0) |= 0x80000000U;
    } else if (180.0f == ang) {
        *(u32 *)(item + 0) |= 0x20000000U;
    } else if (270.0f == ang) {
        *(u32 *)(item + 0) |= 0x40000000U;
    }
    return 2;
}

} // extern "C"
