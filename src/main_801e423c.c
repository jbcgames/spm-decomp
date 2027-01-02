#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 func_801be14c(u8 *m, u8 *npc);
extern void func_801c7f68(s32, u8 *, s32, s32, s32, s32);

s32 func_801e423c(u8 *evt, s32 isFirstCall);

s32 func_801e423c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    if (isFirstCall != 0) {
        func_801c7f68(func_801be14c(marioGetPtr(), npc), npc, 0x25, 0, 0, 0);
    }
    return 0;
}

} // extern "C"
