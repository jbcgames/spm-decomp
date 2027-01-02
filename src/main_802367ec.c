#include <common.h>

extern "C" {

extern u8 lbl_804e3700[];
extern f32 func_801c38b4(u8 *npc);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801c2558(u8 *part);

void func_802367ec(u8 *npc);

void func_802367ec(u8 *npc)
{
    u8 *part;
    *(void **)(npc + 0x8c) = lbl_804e3700;
    *(f32 *)(npc + 0x2a4) += func_801c38b4(npc);
    *(void **)(npc + 0x360) = lbl_804e3700 + 0x1080;
    *(void **)(npc + 0x378) = lbl_804e3700 + 0x1138;
    *(f32 *)(npc + 0x550) = 200.0f;
    *(f32 *)(npc + 0x554) = 200.0f;
    *(f32 *)(npc + 0x558) = 200.0f;
    *(f32 *)(npc + 0x55c) = 200.0f;
    *(f32 *)(npc + 0x560) = 200.0f;
    *(f32 *)(npc + 0x564) = 200.0f;
    part = npcGetPartById(npc, 1);
    *(void **)(part + 0x384) = (void *)func_801c2558;
}

} // extern "C"
