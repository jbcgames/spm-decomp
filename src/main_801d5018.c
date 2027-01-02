#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 marioCheck3d(u8 *m);

s32 func_801d5018(u8 *npc);

s32 func_801d5018(u8 *npc)
{
    s32 a = marioCheck3d(marioGetPtr());
    s32 b = *(s32 *)(npc + 0x2ec);
    return a != b;
}

} // extern "C"
