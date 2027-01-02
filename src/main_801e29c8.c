#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *npcGetWorkPtr(void);
extern f32 func_801c38b4(u8 *npc);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void func_801aaca4(u8 *npc);

s32 func_801e29c8(u8 *evt, s32 isFirstCall);

s32 func_801e29c8(u8 *evt, s32 isFirstCall)
{
    s32 flag = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    u8 *wp = npcGetWorkPtr();
    u8 *cur = *(u8 **)(wp + 8);
    s32 i;
    (void)isFirstCall;
    for (i = 0; i < *(s32 *)(wp + 4); i++, cur += 0x748) {
        u32 f = *(u32 *)(cur + 8);
        if ((f & 1U) && *(s32 *)(cur + 0x49c) != 0x139 && *(s32 *)(cur + 0x49c) != 0x13a && !(f & 0x80000000U)) {
            if (flag != 0) {
                f32 h = func_801c38b4(cur);
                func_800c7944(0, *(f32 *)(cur + 0x2a0), 0.5f * h + *(f32 *)(cur + 0x2a4), *(f32 *)(cur + 0x2a8) - 2.0f, 2.0f);
            }
            func_801aaca4(cur);
        }
    }
    return 2;
}

} // extern "C"
