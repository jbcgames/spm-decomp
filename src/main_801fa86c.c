#include <common.h>

extern "C" {

extern void func_801ccce0(u8 *npc);
extern void func_801bcc00(u8 *npc, s32 a);

void func_801fa86c(u8 *npc);

void func_801fa86c(u8 *npc)
{
    func_801ccce0(npc);
    func_801bcc00(npc, 0);
}

} // extern "C"
