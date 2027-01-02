#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 npcGetKillXp(u8 *npc);
extern s32 npcHandleHitXp(u8 *m, u8 *npc, s16 xp, s32 d);
extern void pouchAddXp(s32 xp);
extern f32 func_801c38b4(u8 *npc);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z);
extern void func_801aaca4(u8 *npc);

s32 func_801d8c00(u8 *evt, s32 isFirstCall);

s32 func_801d8c00(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *m = marioGetPtr();
    s32 xp;
    f32 h;
    (void)isFirstCall;
    xp = npcHandleHitXp(m, npc, (s16)npcGetKillXp(npc), 0);
    if (xp != 0) {
        pouchAddXp(xp);
    }
    h = func_801c38b4(npc);
    func_800c7944(0, *(f32 *)(npc + 0x2a0), 0.5f * h + *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8) - 2.0f);
    func_801aaca4(npc);
    return 2;
}

} // extern "C"
