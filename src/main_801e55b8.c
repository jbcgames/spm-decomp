#include <common.h>

extern "C" {

extern void func_801e5448(u8 *npc);

s32 func_801e55b8(u8 *npc, s32 a);

s32 func_801e55b8(u8 *npc, s32 a)
{
    switch (a) {
    case 1:
    case 2:
        func_801e5448(npc);
        break;
    }
    return 1;
}

} // extern "C"
