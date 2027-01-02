#include <common.h>

extern "C" {

extern u8 *npcIdToPtr(s32 id);
extern f32 func_801c38b4(u8 *npc);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void func_801aaca4(u8 *npc);

s32 func_801e55f0(u8 *evt, s32 isFirstCall);

s32 func_801e55f0(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 killed = 0;
    s32 i;
    (void)isFirstCall;
    for (i = 11; i <= 13; i++) {
        s32 id = ((s32 *)(npc + 0x510))[i];
        if (id > 0) {
            u8 *sub = npcIdToPtr(id);
            if (sub != NULL) {
                f32 h = func_801c38b4(sub);
                func_800c7944(4, *(f32 *)(sub + 0x2a0), 0.5f * h + *(f32 *)(sub + 0x2a4), *(f32 *)(sub + 0x2a8), 1.0f);
                func_801aaca4(sub);
                killed = 1;
            }
        }
        ((s32 *)(npc + 0x510))[i] = 0;
    }
    if (killed != 0) {
        *(s32 *)(npc + 0x548) = 3;
    }
    return 2;
}

} // extern "C"
