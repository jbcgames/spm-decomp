#include <common.h>

extern "C" {

extern void func_801ccce0(u8 *npc);
extern void func_801bcc00(u8 *npc, s32 a);

void func_80206d0c(u8 *npc);

void func_80206d0c(u8 *npc)
{
    func_801ccce0(npc);
    *(f32 *)(npc + 0x3b8) = 0.0f;
    func_801bcc00(npc, 0);
}

} // extern "C"
