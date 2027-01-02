#include <common.h>

extern "C" {

extern s32 func_801ff6f4(u8 *npc);
extern s32 func_801b20dc(u8 *npc);

s32 func_801ff66c(u8 *npc);

s32 func_801ff66c(u8 *npc)
{
    if (func_801ff6f4(npc) == 0) {
        return 0;
    }
    return func_801b20dc(npc);
}

} // extern "C"
