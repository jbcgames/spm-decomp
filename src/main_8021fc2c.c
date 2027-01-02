#include <common.h>

extern "C" {

extern void npcDropFromCatch(s32 a);

s32 func_8021fc2c(u8 *npc, s32 a);

s32 func_8021fc2c(u8 *npc, s32 a)
{
    (void)npc;
    switch (a) {
    case 1:
    case 2:
        npcDropFromCatch(0);
        return 1;
    case 0:
        return 0;
    default:
        return 1;
    }
}

} // extern "C"
