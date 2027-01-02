#include <common.h>

extern "C" {

extern s32 func_801d4540(u8 *npc);
extern s32 func_801b20dc(u8 *npc);

s32 func_801d465c(u8 *npc);

s32 func_801d465c(u8 *npc)
{
    if (func_801d4540(npc) != 0) {
        return func_801b20dc(npc);
    }
    return 0;
}

} // extern "C"
