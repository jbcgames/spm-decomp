#include <common.h>

extern "C" {

extern s32 func_801d4540(u8 *npc);
extern s32 func_801b2640(u8 *npc);

s32 func_801d46a0(u8 *npc);

s32 func_801d46a0(u8 *npc)
{
    if (func_801d4540(npc) != 0) {
        return func_801b2640(npc);
    }
    return 1;
}

} // extern "C"
