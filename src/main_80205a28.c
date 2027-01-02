#include <common.h>

extern "C" {

extern void func_801ca3b8(u8 *p);

s32 func_80205a28(u8 *npc, s32 a);

s32 func_80205a28(u8 *npc, s32 a)
{
    if (a == 0) {
        func_801ca3b8(npc + 0x44);
    }
    return 1;
}

} // extern "C"
