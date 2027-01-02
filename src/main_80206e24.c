#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 func_801be14c(u8 *m, u8 *npc);
extern u8 *func_801c2480(u8 *npc, s32 id);
extern void func_801cc150(u8 *npc, u8 *part, u8 *pos, s32 flags, s32 dmg, s32 type);

s32 func_80206e24(u8 *npc, s32 type);

s32 func_80206e24(u8 *npc, s32 type)
{
    s32 dmg;
    u8 *part = func_801c2480(npc, func_801be14c(marioGetPtr(), npc));
    if (part == NULL) {
        return 0;
    }
    dmg = *(s32 *)(part + 0x378);
    if (*(f32 *)(marioGetPtr() + 0x48)) {
        dmg = 0;
    }
    switch (type) {
    case 0:
    case 1:
    case 2:
        func_801cc150(npc, part, part + 8, 0xc, dmg, 0);
        *(u32 *)(npc + 8) |= 8U;
        return 1;
    default:
        return 0;
    }
}

} // extern "C"
