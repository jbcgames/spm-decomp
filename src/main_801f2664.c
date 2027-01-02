#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 marioCheck3d(u8 *m);

s32 func_801f2664(u8 *evt, s32 isFirstCall);

s32 func_801f2664(u8 *evt, s32 isFirstCall)
{
    u8 *m;
    u8 *npc;
    (void)isFirstCall;
    npc = *(u8 **)(evt + 0x168);
    m = marioGetPtr();
    if (marioCheck3d(m) == 0) {
        *(f32 *)(m + 0x64) = *(f32 *)(npc + 0x2a8);
    } else {
        *(f32 *)(m + 0x5c) = *(f32 *)(npc + 0x2a0);
    }
    return 2;
}

} // extern "C"
