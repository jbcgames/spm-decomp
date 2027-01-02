#include <common.h>

extern "C" {

extern s32 func_801d3b04(u8 *npc);
extern s32 func_801b20dc(u8 *npc);

s32 func_801d3bc4(u8 *npc);

s32 func_801d3bc4(u8 *npc)
{
    if (*(s32 *)(npc + 0x510) == 0) {
        return 0;
    }
    if (func_801d3b04(npc) != 0) {
        return func_801b20dc(npc);
    }
    return 0;
}

} // extern "C"
