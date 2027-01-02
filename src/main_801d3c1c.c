#include <common.h>

extern "C" {

extern s32 func_801d3b04(u8 *npc);
extern s32 func_801b2640(u8 *npc);

s32 func_801d3c1c(u8 *npc);

s32 func_801d3c1c(u8 *npc)
{
    if (*(s32 *)(npc + 0x510) == 0) {
        return 1;
    }
    if (func_801d3b04(npc) != 0) {
        return func_801b2640(npc);
    }
    return 1;
}

} // extern "C"
