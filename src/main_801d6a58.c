#include <common.h>

extern "C" {

extern void npcSetAnim(u8 *npc, s32 anim, s32 b);

s32 func_801d6a58(u8 *npc, s32 a);

s32 func_801d6a58(u8 *npc, s32 a)
{
    switch (a) {
    case 1:
        npcSetAnim(npc, 9, 1);
        break;
    }
    return 0;
}

} // extern "C"
