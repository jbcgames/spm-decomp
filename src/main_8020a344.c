#include <common.h>

extern "C" {

extern u8 *npcGetWorkPtr(void);
extern f32 func_801c38b4(u8 *npc);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void func_801aaca4(u8 *npc);

s32 func_8020a344(u8 *evt, s32 isFirstCall);

s32 func_8020a344(u8 *evt, s32 isFirstCall)
{
    u8 *wp = npcGetWorkPtr();
    u8 *cur = *(u8 **)(wp + 8);
    s32 i;
    (void)isFirstCall;
    for (i = 0; i < *(s32 *)(wp + 4); i++, cur += 0x748) {
        u32 flags = *(u32 *)(cur + 8);
        if ((flags & 1U) && *(s32 *)(cur + 0x2f8) != 6 && !(flags & 0x80000000U) &&
            cur != *(u8 **)(evt + 0x168) && !(flags & 0x400000U)) {
            f32 h = func_801c38b4(cur);
            func_800c7944(4, *(f32 *)(cur + 0x2a0), 0.5f * h + *(f32 *)(cur + 0x2a4), *(f32 *)(cur + 0x2a8), 1.0f);
            func_801aaca4(cur);
        }
    }
    return 2;
}

} // extern "C"
