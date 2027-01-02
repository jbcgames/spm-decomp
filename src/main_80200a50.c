#include <common.h>

extern "C" {

extern s32 func_801b285c(u8 *npc);

void func_80200a50(u8 *npc);

void func_80200a50(u8 *npc)
{
    if (func_801b285c(npc) != 0) {
        *(u32 *)(npc + 0x398) &= ~1U;
    }
}

} // extern "C"
