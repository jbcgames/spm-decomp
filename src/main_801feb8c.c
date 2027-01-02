#include <common.h>

extern "C" {

extern s32 func_801fe7a0(u8 *npc);
extern s32 func_801b2640(u8 *npc);

s32 func_801feb8c(u8 *npc);

s32 func_801feb8c(u8 *npc)
{
    if (func_801fe7a0(npc) == 0) {
        return 1;
    }
    return func_801b2640(npc);
}

} // extern "C"
