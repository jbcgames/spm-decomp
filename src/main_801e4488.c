#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void func_801cc150(u8 *npc, u8 *part, u8 *pos, s32 flags, s32 dmg, s32 type);
extern void npcDropFromCatch(s32 a);

s32 func_801e4488(u8 *npc, s32 type, u8 *part, s32 flags);

s32 func_801e4488(u8 *npc, s32 type, u8 *part, s32 flags)
{
    s32 dmg;
    if (part == NULL) {
        return 0;
    }
    dmg = *(s32 *)(part + 0x378);
    if (*(f32 *)(marioGetPtr() + 0x48) != 0.0f) {
        dmg = 0;
        flags |= 0xc;
    }
    switch (type) {
    case 0:
        return 0;
    case 1:
    case 2:
        func_801cc150(npc, part, part + 8, flags, dmg, 7);
        npcDropFromCatch(0);
        return 1;
    default:
        return 1;
    }
}

} // extern "C"
