#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 func_801be14c(u8 *m, u8 *npc);
extern u8 *func_801c2480(u8 *npc, s32 id);
extern void func_801cc150(u8 *npc, u8 *part, u8 *pos, s32 flags, s32 dmg, s32 type);
extern void npcDropFromCatch(s32 a);

s32 func_801e43b8(u8 *npc, s32 type);

s32 func_801e43b8(u8 *npc, s32 type)
{
    u8 *part = func_801c2480(npc, func_801be14c(marioGetPtr(), npc));
    s32 dmg;
    s32 flags;
    if (part == NULL) {
        return 0;
    }
    dmg = *(s32 *)(part + 0x378);
    flags = 0;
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
