#include <common.h>

extern "C" {

extern u8 *lbl_805aea10;
extern u8 *npcNameToPtr_NoAssert(const char *name);
extern f32 func_801c38b4(u8 *npc);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void func_801aaca4(u8 *npc);

s32 func_8022d71c(u8 *evt, s32 isFirstCall);

s32 func_8022d71c(u8 *evt, s32 isFirstCall)
{
    u8 *npc;
    (void)evt;
    (void)isFirstCall;
    npc = npcNameToPtr_NoAssert((const char *)(lbl_805aea10 + 0xa4));
    if (npc != NULL) {
        f32 h = func_801c38b4(npc);
        func_800c7944(0, *(f32 *)(npc + 0x2a0), 0.5f * h + *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8) - 2.0f, 2.0f);
        func_801aaca4(npc);
    }
    npc = npcNameToPtr_NoAssert((const char *)(lbl_805aea10 + 0xc4));
    if (npc != NULL) {
        f32 h = func_801c38b4(npc);
        func_800c7944(0, *(f32 *)(npc + 0x2a0), 0.5f * h + *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8) - 2.0f, 2.0f);
        func_801aaca4(npc);
    }
    npc = npcNameToPtr_NoAssert((const char *)(lbl_805aea10 + 0xe4));
    if (npc != NULL) {
        f32 h = func_801c38b4(npc);
        func_800c7944(0, *(f32 *)(npc + 0x2a0), 0.5f * h + *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8) - 2.0f, 2.0f);
        func_801aaca4(npc);
    }
    return 2;
}

} // extern "C"
