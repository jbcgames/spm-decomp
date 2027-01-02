#include <common.h>

extern "C" {

extern s32 func_8016bba4(void);
extern s32 marioCalcDamageToEnemy(s32 a, s32 b);
extern void func_801c65e8(s32 a, u8 *part, s32 b, s32 dmg, s32 c, s32 d);

void func_80218fb8(u8 *npc, u8 *part);

void func_80218fb8(u8 *npc, u8 *part)
{
    if (func_8016bba4())
    {
        s32 dmg = marioCalcDamageToEnemy(0x12, *(s32 *)(npc + 0x4a0));
        func_801c65e8(0, part, 0x1d, dmg, 0, 0);
    }
    else
    {
        func_801c65e8(0, part, 0x1d, 0, 0, 0);
    }
}

} // extern "C"
